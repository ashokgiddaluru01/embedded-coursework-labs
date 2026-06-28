/*
Name : Ashok
Date : 21-3-24 
Description : digital stegnography encoding to lsb
Sample input :
Sample output :
 */

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"
int main(int argc , char * argv[] )
{
    if ( !(argc >= 3  && argc <= 5) )
    {
	printf("%s: Encoding: %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
	printf("%s: Decoding: %s -d <.bmp file> [output file]\n",argv[0],argv[0]);
	return 0 ;

    }

    //   EncodeInfo encInfo ;
    // decodeInfo deInfo ;
    int ret = check_operation_type( argv );

    if ( ret == e_encode ) 	// if user selected encode 
    {
	if ( !(argc >= 4 && argc <= 5) )	
	{
	    printf("%s: Encoding: %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
	    return 0 ; 
	}
    	EncodeInfo encInfo ;
	ret = read_and_validate_encode_args( argv , &encInfo );	// to check the arguments are valid to encode or not

	if( ret == e_success )
	{
	    printf("Selected encoding\n");
	    printf("read and validate successful\n");
	    ret = do_encoding(&encInfo);	// if validation success , proceed with encoding process 
	    if ( ret == e_success ) 
		printf("encoding successfully done to %s\n",encInfo.stego_image_fname);
	    else
	    {
		printf("encoding vailed\n");
		return 0 ;
	    }
	}
	else 
	    printf("Encding validation failed\n");
	return 0 ; 
    }
    else if ( ret == e_decode )			// if decode selected 
    {
	if ( !(argc >= 3 && argc <= 4 ) )
	{
	    printf("%s: Encoding: %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
	}
	decodeInfo deInfo ;
	ret = read_and_validate_decode_args( argv , &deInfo );		// check the arguments valid to do decoding

	if ( ret == e_success ) 
	{
	    printf("Selected dencoding\n");
	    printf("read and validate successful\n");

	    ret = do_decoding( argv ,&deInfo);		// if the argumrnts valid , then procced with decoding
	    if( ret == e_success )
	    {
		printf("decoding successfully done to %s\n",deInfo.dest_fname);
	    }
	    else 
		printf("Decoding failed\n");
	}
	else
	    return 0 ; 
    }
    else
    {
	printf("selected option is unsupport\n");

	printf("%s: Encoding: %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
	printf("%s: Decoding: %s -d <.bmp file> [output file]\n",argv[0],argv[0]);
    }

}
/* Check operation type */
OperationType check_operation_type (  char *argv[])
{
    if ( strcmp( argv[1] , "-e" ) == 0 )	// check the option with -e
    {			
	return e_encode ;		
	return 0 ; 
    }   
    else if( strcmp( argv[1] , "-d" ) == 0 )	// check the option with -d
    {
	return e_decode ;
    }
    else 
    {
	return e_unsupported ;
    }
}
/* Read and validate Encode args from argv */
Status read_and_validate_encode_args( char * argv[] , EncodeInfo *encInfo )
{

    char *ptr ,* ptr1 , * ptr2 ;	

    if ( ( (ptr1 = strchr(argv[2] , '.' )) == NULL ) ||  (strcmp( ptr1 , ".bmp" ) != 0 ) || ( ( ptr2 = strchr(argv[3], '.' )) == NULL ) )
    {
	printf("%s: Encoding: %s -e <.bmp file> <.txt file> [output file]\n",argv[0],argv[0]);
	return e_failure ;// if the given source file is .bmp or not  
    }


    // checking have valid extention length or not 
    if ( strlen(ptr2) > MAX_FILE_SUFFIX )	
    {
	printf("Enter %s file extention is above then 4 characters,give valid extention to secret file\n",argv[3]);
	return e_failure ;	// check the secret file have extention or not , 
    }

    // set null to array values not to get conflict with G.V 
    memset( encInfo->extn_secret_file , 0 , MAX_FILE_SUFFIX );

    //copying the secret file extention to the struct 
    strcpy( encInfo->extn_secret_file , ptr2 );

    if ( argv[4] != NULL )
    { 
	// check user gave output filename or not , if gave check its bmp or not 
	if ( ((ptr = strchr(argv[4] , '.' )) != NULL ) && strcmp(ptr,".bmp") == 0 )
	{
	    encInfo->stego_image_fname = argv[4] ; 
	}
	else
	{
	    printf("Enter the required file name extention as .bmp\n");	
	    return e_failure ;
	}
    }
    else
    {
	encInfo->stego_image_fname = "encoded.bmp" ;
    }
// store file names into structure
    encInfo->src_image_fname = argv[2] ;	
    encInfo->secret_fname = argv[3] ;
    return e_success ;
}

/* Perform the encoding */
Status do_encoding(EncodeInfo *encInfo)
{
    int ret ;
    ret = open_files( encInfo ) ;
    if ( ret == e_success )
    {
	printf("opened files successfully\n");
	ret = check_capacity( encInfo ); // to check that source image file data is capable of storing the secret data 
    }
    else
    {
	printf("open files failed\n");
	return e_failure ;
    }

    if ( ret == e_success )
    {
	printf("source capacity verified\n");
	ret = copy_bmp_header( encInfo->fptr_src_image , encInfo->fptr_stego_image );  // to copy bmp header data to output bmp file
    }
    else
    {
	printf("source capacity not matched\n");
	return e_failure ;
    }

    if ( ret == e_success )
    {
	printf("bmp header copied successfully\n");
	ret =  encode_magic_string( MAGIC_STRING , encInfo);	// to encode magic string  
    }
    else
    {
	printf("bmp header copy failed\n");
	return e_failure ;
    }
    if ( ret == e_success )
    {
	printf("encoded magic string successfully\n");
	ret =  encode_secret_file_extn( encInfo->extn_secret_file , encInfo);		// to encode secret file extion 
    }
    else
    {
	printf("encoding magic string failed\n");
	return e_failure ;
    }

    if ( ret == e_success )
    {
	printf("encoded secret file extention successfully\n");
	ret = encode_secret_file_size( encInfo->size_secret_file , encInfo );		// to enccode secret file size 
    }
    else
    {
	printf("encoding secret file extention failed \n");
	return e_failure ;
    }

    if ( ret == e_success )
    {
	printf("encoded secret file size successfully\n");
	//	printf("%ld\n",ftell(encInfo->fptr_secret));
	ret = encode_secret_file_data( encInfo );		// to encode secret file data 
    }
    else
    {
	printf("encoding secret file size failed\n");
	return e_failure ;
    }

    if ( ret == e_success )
    {
	printf("secret file data encoded successfully\n");
	ret = copy_remaining_img_data( encInfo->fptr_src_image , encInfo->fptr_stego_image );	// to encode remaining data to output bmp file
    }
    else
    {
	printf("secret file data encoding failed\n");
	return e_failure ;
    }
    return e_success ;		// if everything success then encoding done successfully
}

Status do_decoding( char * argv[] , decodeInfo * deInfo )
{
    int ret = decode_fname_extn( argv[3] , deInfo) ;	// decode secret file name extenion 

    if ( ret == e_success )
    {
	printf("Extracted secret file extention successfully\n");

	if( argv[3] == NULL )
	    printf("destiny file name not mentioned, file with default name ( %s ) created\n",deInfo->dest_fname);
	else
	    printf("destiny file created ( %s ) \n",deInfo->dest_fname);	


	ret = decode_data_size( deInfo );	// decode data size to refer how much data to decode
    }
    else 
    {
	printf("Extracting secret file extention failed\n");
	return e_failure ;
    }


    if ( ret == e_success )
    {
	//	deInfo->size_of_data  = 25 + 2  ;////////
	printf("Extracted secret data size successfully\n");
	ret = decode_secret_data( deInfo ) ; // decode secret data
    }
    else 
    {
	printf("Extracting secret data size failed\n");
	return e_failure ;
    }

    if ( ret == e_failure )
	return e_failure ;

    return e_success ;	// if everything run sucess then decoded successfully

}















