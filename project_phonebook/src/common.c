/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include <unistd.h>
#include "common.h"


void rearrange( int position , int dif , const char * work )
{
    fseek(fptr , 0 , SEEK_END ); 
    int  file_size = ftell( fptr );

    char buf[60] ;
    if( strcmp( work , "inc") == 0 )
    {
	
	if( dif > file_size - position ) 
	{
	    int size = file_size - position ; 
	    fseek( fptr , position , SEEK_SET ) ;
	    char buf1[ size] ;
	    fread( buf1 , size , 1 , fptr ) ;
	    fseek( fptr , -size , SEEK_CUR );
	    char buf2[dif] ;
	    fwrite( buf2 , dif , 1 , fptr ) ;
	    fwrite( buf1 , size , 1 , fptr ) ;
	    return ;
	}

	int i = file_size ;
	i -= 60 ;
	while( i >= position )
	{
	    if( i == file_size - 60 )  fseek(  fptr , -60  , SEEK_END );
	    else fseek( fptr , -(120+dif) , SEEK_CUR );

	    fread( buf , 60 , 1 ,  fptr ) ;
	    fseek( fptr , -60+dif , SEEK_CUR );
	    fwrite( buf , 60 , 1 ,  fptr ) ;
	    i -= 60 ;
	}

	if( i+60 > position )
	{
	    int tempOnce = ( i + 60 ) - position ;
	    fseek( fptr , position , SEEK_SET ); 
	    fread( buf , 1, tempOnce , fptr );
	    fseek( fptr , -tempOnce+dif , SEEK_CUR );
	    fwrite( buf , 1, tempOnce ,fptr );
	}
    }
    else if ( strcmp ( work , "dec" ) == 0 )
    {
	int i = position+dif  ;

	while( i <= file_size - 60  )
	{
	    if ( i == position+dif )
		fseek( fptr , i , SEEK_SET );
	    else
		fseek( fptr , dif , SEEK_CUR );

	    fread( buf , 1, 60 , fptr );
	    fseek(fptr , -(dif+60) , SEEK_CUR );
	    fwrite( buf , 1, 60 ,fptr );
	    i += 60 ;
	} 

	if ( i < file_size  )		
	{
	    int    tempOnce = file_size - i    ;  
	    fseek( fptr , -tempOnce , SEEK_END );
	    fread( buf , 1, tempOnce , fptr );
	    fseek( fptr , -(dif+tempOnce) , SEEK_CUR );
	    fwrite( buf , 1, tempOnce ,fptr );
	}
	fseek( fptr , -(dif) , SEEK_END ) ;
	ftruncate( fileno(fptr) , ftell( fptr ) ); 	
    }
    return ;
}



