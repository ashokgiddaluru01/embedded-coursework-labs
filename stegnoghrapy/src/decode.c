/*
Name : Ashok
Date : 21-3-24 
Description : digital stegnography encoding to lsb
Sample input :
Sample output :
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "types.h"
#include "common.h"
#include "decode.h"

/* part for pre-decoding  */
Status read_and_validate_decode_args( char * argv[] , decodeInfo * deInfo )
{
    char * ptr1 ;

    if (  (( ptr1 = strchr( argv[2] , '.' ) ) == NULL ) || (strcmp( ptr1 , ".bmp" ) != 0 ) )
    {
	printf("%s: Decoding: %s -d <.bmp file> [output file]\n",argv[0],argv[0]);
	return e_failure ;
    }	 
    // check the give filename are valid or not , if the give source image file is bmp then procesed

    deInfo->fptr_steg_img = fopen( argv[2] , "r" );
    int ret = check_for_magicstring( argv[2] ,deInfo ) ; // check that given bmp file contain magic string or not

    return ret ;

}
Status check_for_magicstring(char * argv2 ,decodeInfo *deInfo )
{
    if( deInfo->fptr_steg_img == NULL )	// check the output file mentioned or not
    {
	perror("fopen");
	printf("Unable to open file %s\n",argv2 );
	return e_failure ;
    }

    int len = strlen( MAGIC_STRING );	// size to extract how many bytes of data to extract to check magic string signature valid or not 
    char buf[len +1  ] ;	// store the extreacted magic string to check its matched or not 
    memset( buf , 0 , len+1 ); 
    fseek(deInfo->fptr_steg_img , 54 , SEEK_SET );
    int ret = decode_image_to_data( buf , len , deInfo->fptr_steg_img );
    //	printf("buf = %s\n",buf);
    if ( strcmp( buf , MAGIC_STRING ) != 0 )	// if the extracted data of length of magicsting is matched to magic string then its encoded bmp file
    {
	printf("given bmp file( %s ) is not encoded bmp give valid bmp\n",argv2);
	return e_failure ;
    }
    return e_success ;

}
Status decode_image_to_data( char * data , int size , FILE *fptr_steg_img )
{
    char ch ;
    int ret ;
    int len = strlen( MAGIC_STRING );
    FILE * fptr ;
    int flag = 0 ;
    if ( ftell( fptr_steg_img) >= ( 118  + len * 8 ) )
    {
    flag = 1 ;
	fptr = (FILE * )data ;
    }

//       printf("fptr ---- %ld\n",ftell( fptr_steg_img ));// 
    for( int i = 0 , j ; i < size ; i++ )	// it loop untill data size times 
    {
	ret = decode_lsb_to_byte( &ch , fptr_steg_img );	// to decode one byte of encoded data
	if ( ret == e_success )
	{
//	    printf("%d   --  \n",ch);///////
	    if ( flag == 0 )
	    data[i] = ch ;	// copy decoded character to data buff
	    else 
		fputc( ch ,(FILE * ) fptr  );
  //  printf("okoko\n");
	}
	else 
	    return e_failure ;
    }
    return e_success ;
}
Status decode_lsb_to_byte( char *ch , FILE *fptr_steg_img )
{
    char temp ;
    * ch =  0 ; 
    for( int i = 8 ; i >= 1 ; i-- )	
    {
	temp = fgetc( fptr_steg_img ) ;		// extracts one one bit from one one byte
	temp = temp & 1 ;
	* ch =  * ch | ( temp << (i-1) ) ;
    }	
    //    printf("%d   --  \n",*ch);///////	
    if ( ferror( fptr_steg_img ) !=  0 )	
    {
	return e_failure ;
    }
    return e_success ;
}
Status decode_fname_extn( char * argv3 , decodeInfo * deInfo  )
{
    char buf[ MAX_FILE_SUFFIX + 1 ] = { 0 } ;  
    // to extract extention of secret file
    int ret = decode_image_to_data( buf , MAX_FILE_SUFFIX , deInfo->fptr_steg_img );

    if( argv3 == NULL )	// if the output file not mentioned  create defult file 
    {
	deInfo->dest_fname = malloc( 20 );  
	strcpy (deInfo->dest_fname , "decoded_srct" );
	strcat (deInfo->dest_fname , buf );
	printf("%s\n",deInfo->dest_fname);	
    }
    else
    {		// check if the mentioned output file is in proper formate or not 
	char * temp ;

	if ( (temp = strchr ( argv3 , '.' )) != NULL )
	{
	    *temp = 0 ;
	}

	int len = strlen( argv3 );	
	if ( len == 0 )
	{
	    printf("Wrong file name given , give valid file name\n");
	    return e_failure ;
	}

	deInfo->dest_fname = malloc( len + 5  );
	strcpy (deInfo->dest_fname , argv3 );
	strcat (deInfo->dest_fname , buf );
	printf("%s\n",deInfo->dest_fname);

    }
    deInfo->fptr_dest = fopen(deInfo->dest_fname , "w" );	// if file name valid then open file in "w" mode
    if( deInfo->fptr_dest == NULL )
    {
	perror("fopen");
	printf("secret data destiny file open failed\n");
	return e_failure ;
    }
    return e_success ;

} 
Status decode_data_size( decodeInfo * deInfo ) 
{
    char buf[sizeof(int) ] ; //decode the size of the secret data
    int ret = decode_image_to_data( buf , sizeof(int) , deInfo->fptr_steg_img );

    deInfo->size_of_data = *((int *)buf) ;//
					  //    printf("%d\n",deInfo->size_of_data);
    return e_success ;
}
Status decode_secret_data( decodeInfo * deInfo )
{
    // decode the actual secret data
    int ret = decode_image_to_data( (char*)deInfo->fptr_dest , deInfo->size_of_data , deInfo->fptr_steg_img );
 //   if ( ferror( deInfo->fptr_dest ) || ferror( deInfo->fptr_steg_img ))
//	return e_failure ;
    return e_success ;
}




