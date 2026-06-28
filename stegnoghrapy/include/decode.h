#ifndef DECODE_H
#define DECODE_H

#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
   /*  decode sorce image  */
    char *steg_img_fname ;
    FILE *fptr_steg_img ;

    /* data info */
    int size_of_data ;
    char extn_dest[4] ;  

    /* decode dest file info */
    char * dest_fname ;
    FILE *fptr_dest ;

}decodeInfo ;

/* reading and validating args for decoding */
Status read_and_validate_decode_args( char * argv[] , decodeInfo * deInfo );
 
/* check for string so that .bmp is  with secret data or not */
Status check_for_magicstring( char * argv2 , decodeInfo * deInfo  );

/* Encode function, which does the real encoding */
Status decode_image_to_data(char *data, int size, FILE *fptr_steg_img);

  
  /* decoding lsb encoded data to bytes */
Status decode_lsb_to_byte( char * ch , FILE *fptr_steg_img );
 
/* Perform the decoding */
Status do_decoding( char * argv[] , decodeInfo * deInfo );

/* find the extention of secret file */
Status decode_fname_extn( char * argv3 , decodeInfo * deInfo ) ;

/*find the length of the secret data */
Status decode_data_size( decodeInfo * deInfo );

/*ectract secret data and save it to destiny file */
Status decode_secret_data( decodeInfo * deInfo );

#endif












