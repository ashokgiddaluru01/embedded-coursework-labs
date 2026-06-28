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
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    //   next the fptr pointer to 22 position which is height info position
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
#include <stdio.h>
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
	perror("fopen");
	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

	return e_failure;
    }
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
	perror("fopen");
	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
	perror("fopen");
	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
//////////////////////////////////////////////////
Status check_capacity(EncodeInfo *encInfo)
{ 
    encInfo->image_capacity = get_image_size_for_bmp( encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size( encInfo->fptr_secret);
    //check the capacity is capable or not // here it is to value of size of secret file 

// to find the file size we used fptr so again set it to 0 
    fseek(encInfo->fptr_secret,0,SEEK_SET);

    if ( encInfo->image_capacity > ( (strlen(MAGIC_STRING) + encInfo->size_secret_file + sizeof(int) + sizeof(encInfo->extn_secret_file) )* 8 )) 	// checking the capacity that it can store the required encoded data 
    {
	return e_success ;
    }
    else
    {
	return e_failure ;
    }
}
uint get_file_size( FILE *fptr )	// check the secret file size
{
    fseek(fptr,0,SEEK_END);	
    int ret =  ftell(fptr);	
//    printf("%d\n",ret );
    return ret ;	
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)	// coping bmp header
{
    fseek(fptr_src_image,0,SEEK_SET);
    fseek(fptr_dest_image,0,SEEK_SET);
    char ch ;
    int i = 54 ; 	// 54 byte of header to copy to destiny bmp file
    while( i-- )
    {
	ch = fgetc(fptr_src_image) ; 
	fputc(ch,fptr_dest_image); // copying as it is untill 54 bytes which is header data
    }
    if( (ferror( fptr_src_image) || ferror(fptr_dest_image)) )		
	return e_failure ;
    return e_success ;
}
Status encode_magic_string( const char *magic_string, EncodeInfo *encInfo)
{
// encode magic string 
    int ret = encode_data_to_image( (char *)magic_string , strlen(magic_string) , encInfo->fptr_src_image,encInfo->fptr_stego_image );
    return ret ;
}
Status encode_data_to_image( char *data , int size ,FILE * fptr_src_image , FILE *fptr_stego_image )
{
    // collect the data and its size and run the loop untill size time and send one one chararacter each time 
    char buf[8] , ch ;    
    int ret ;
    for( int i = 0 , j ; i < size ; i++ )
    {
	if ( ftell(fptr_src_image) >= ( 118 + strlen( MAGIC_STRING) * 8 )  )
	{	// to check that if .bmp file pointer position after the position then then given data pointer is pointed to secret file data which to encode in the condition
	    ch = fgetc((FILE * )data);	
//	    printf("--%c---\n",ch);  //////////
	}	
	else
	{
	ch = *(data+i) ;
	}

	for( j = 0 ; j < 8 ; j++ )
	{

	    buf[j] = fgetc( fptr_src_image);
	}

	ret = encode_byte_to_lsb( ch , buf ); // to encode each byte to the buffer
	if ( ret == e_success )
	{
	    for ( j = 0 ; j < 8 ; j++ )
	    {
		fputc(buf[j] , fptr_stego_image );	// copy the encoded buffer to output bmp file
	    }
	}
	else 
	    return e_failure ;
    } 
    if ( ferror(fptr_src_image) || ferror( fptr_stego_image) )
	return e_failure ;
    return e_success ;
}
Status encode_byte_to_lsb( char data, char *image_buffer)
{
    int a ;
    for( int i = 8 ; i >= 1 ; i-- )	// to encode given 8bits(one character ) to 8 bytes of bmp file data
    {
	a = (data >> i-1) & 1 ;
	image_buffer[8-i] = image_buffer[8-i] & 0xfe ;
	image_buffer[8-i] = image_buffer[8-i] | a ;       
    }
    return e_success ;
}
Status encode_secret_file_extn( const char *file_extn, EncodeInfo *encInfo) 
{
    // to encode secret file extnention

    /*
    printf("f1 = %ld\n",ftell(encInfo->fptr_src_image));
    printf("f2 = %ld\n",ftell(encInfo->fptr_secret));
    printf("f3 = %ld\n",ftell(encInfo->fptr_stego_image));
    */

    return encode_data_to_image( (char *) file_extn , sizeof(encInfo->extn_secret_file) , encInfo->fptr_src_image, encInfo->fptr_stego_image) ;

}

Status encode_secret_file_size( long file_size, EncodeInfo *encInfo )
{
    // to encode secret file size

    int ret =  encode_data_to_image((char*)(&file_size) , sizeof(int) , encInfo->fptr_src_image, encInfo->fptr_stego_image);
    
    return ret ;
}


Status encode_secret_file_data( EncodeInfo *encInfo )
{
    // to encode secret file data
    return  encode_data_to_image( (char * )encInfo->fptr_secret , encInfo->size_secret_file  , encInfo->fptr_src_image, encInfo->fptr_stego_image);
}

Status copy_remaining_img_data(FILE *fptr_src,FILE *fptr_dest )
{
    char ch ;

     while ( 1 ) 
    {
	ch = fgetc( fptr_src ) ;	// to reading one one char from source bmp file
	if ( feof( fptr_src ) )
    	break ;
	fputc( ch , fptr_dest );	// to destiny bmp file
    }

    if( ferror(fptr_src ) || ferror(fptr_dest) )
	return e_failure ;
    return e_success ;
}









