#ifndef EDIT_H

#define EDIT_H
#include <unistd.h>

class Edit: protected  view 
{
  const char * frame_code ;
   char * prev_frame_info ;
   char * new_frame_info ;
   int  prev_frame_size ;
   int  new_frame_size ;
  int frame_pos ;
public :
    Status edit_read_and_validation( int argc , char * argv[]);

    Status extract_edit_content( );

    Status extract_position( );

    Status edit_frame_info();

    void edit_print() ;

    Status resize();

};

Status Edit::edit_read_and_validation( int argc , char * argv[] )
{
    char * cptr ;
	if( argc != 5 || ((cptr = strchr(argv[4] , '.' )) == NULL ) ||  strcmp( cptr , ".mp3" ) != 0  )
	{
	    return e_failure  ;
	}
    fname = argv[4] ;
    new_frame_info = argv[3] ;
    new_frame_size = strlen( argv[3] );

    if ( strcmp( argv[2] , "-t" ) == 0 )
    {
	frame_code = "TIT2" ;
	return e_success ;
    }
    if ( strcmp( argv[2] , "-a" ) == 0 )
    {
	frame_code = "TPE1" ;
	return e_success ;
    }
    if ( strcmp( argv[2] , "-A" ) == 0 )
    {
	frame_code = "TALB" ;
	return e_success ;
    }
    if ( strcmp( argv[2] , "-y" ) == 0 )
    {
	frame_code = "TYER" ;
	return e_success ;
    }
    if ( strcmp( argv[2] , "-c" ) == 0 )
    {
	frame_code = "TCON" ;
	return e_success ;
    }
    if ( strcmp( argv[2] , "-C" ) == 0 )
    {
	frame_code = "COMM" ;
	return e_success ;
    }
    else
	return e_failure ;
}

Status Edit::extract_edit_content()
{

    Status flag ;
    flag = open_file() ;
    if ( flag != e_success )
	return  e_failure ;
     flag = extract_position() ;
     
    if ( flag != e_success )
	return  e_failure ;
    prev_frame_size = find_size() ;
    prev_frame_info = copy_cont ( prev_frame_size -1 ) ;
    /*
    if( (prev_frame_size-1) < new_prev_frame_size )
    {
	cout<<"-Frame info size is not matching , give the frame info less then "<<prev_frame_size<<endl ;
	return e_failure ;
    }
    */
    return e_success ;
}



Status Edit::extract_position(  )
{
    int i  = 0 ;
    const char * str = frame_code ; 
    fseek( fptr ,10,SEEK_SET );
    char flag = 0 ;
    while( i < 500 )
    {
	if( str[0] == fgetc(fptr) &&  str[1] == fgetc(fptr)  &&  str[2] == fgetc(fptr) &&  str[3] == fgetc(fptr) ) 	
	{
	    flag = 1 ;
	    break ;
	}
	i++ ;
    }
    if( flag == 0 )
	return e_failure ;
    
    frame_pos = ( ftell(fptr) - 4 ) ; // to get frame_pos we r not reusing the function from view class .   
    cout<<frame_pos<<endl ;
    return e_success ;
    
}

Status Edit::edit_frame_info()
{

/* resize function */ // after edit the data then insert new data  
    
   Status flag =  resize() ;
       if ( flag = e_success )
	   return e_failure ;
	   
/*
    fseek(fptr , -1 * (prev_frame_size -1) , SEEK_CUR ) ;
    short loop = prev_frame_size -1 ; 
    char buf[prev_frame_size -1 ] = { 0 } ;
    fwrite( buf , prev_frame_size - 1 , 1 , fptr );
    fseek(fptr , -1 * (prev_frame_size -1) , SEEK_CUR ) ;
    while( loop-- )
    {
	fputc( 0 , fptr );
    }
    fseek(fptr , -1 * (prev_frame_size -1) , SEEK_CUR ) ;
    */
    fseek( fptr , frame_pos+11 , SEEK_SET );
    fwrite( new_frame_info , new_frame_size  , 1 , fptr );
    if( ferror( fptr ) )
    return e_failure ;

    return e_success ;

}

void Edit::edit_print()
{
    cout<<"-------------------------------------------------\n" ;
    cout<<"existed frame info\t:\t" ;
    print( prev_frame_info , prev_frame_size -1  ) ;

    cout<<"new frame info\t\t:\t" ;
    print( new_frame_info , new_frame_size );

    cout<<"-------------------------------------------------\n" ;
    cout<<"successfully edited"<<endl ;
}

Status Edit::resize()
{
    cout<<"hello"<<endl ;
    if( new_frame_size == (prev_frame_size -1 ) )
	return e_success ;

    fseek( fptr , 0 , SEEK_END );
    int file_size = ftell( fptr );	// it says index position , so no need size - 1 
    int temp ;
    char buf[10000] ;

    if( new_frame_size < (prev_frame_size-1) )
    { 
	int i = frame_pos + 11 + (prev_frame_size-1) ;
	temp = (prev_frame_size-1) - new_frame_size  ;
	while( i < file_size )
	{
	    if ( i < 10000 )
		fseek( fptr , i , SEEK_SET );
	    else
		fseek( fptr , temp , SEEK_CUR );

	    fread( buf , 1, 10000 , fptr );
	    fseek(fptr , -(temp+10000) , SEEK_CUR );
	    fwrite( buf , 1, 10000 ,fptr );
	    i +=10000 ;
	} 
	
	if ( (i-10000) != file_size )		
	{
	    int    tempOnce = file_size - ( i - 10000 )   ;  
	    fseek( fptr , temp , SEEK_CUR );
	    fread( buf , 1, tempOnce , fptr );
	    fseek( fptr , -(temp+tempOnce) , SEEK_CUR );
	    fwrite( buf , 1, tempOnce ,fptr );
	}
	fseek( fptr , -(temp) , SEEK_END ) ;
	ftruncate( fileno(fptr) , ftell( fptr ) ); 
	
    }
    else
    {
	int i = file_size ;
	temp = new_frame_size - (prev_frame_size-1)  ;
	int least_size = frame_pos+ 11 + (prev_frame_size-1) ;
	    i -=10000 ;
	while( i >= least_size )
	{
	    if ( i == file_size - 10000 )
		fseek( fptr , -10000  , SEEK_END );
	    else
		fseek( fptr , -(20000+temp) , SEEK_CUR );

	    fread( buf , 1, 10000 , fptr );
	    fseek(fptr , -10000+temp , SEEK_CUR );
	    fwrite( buf , 1, 10000 ,fptr );
	    i -=10000 ;
	} 

	if ( i < least_size )
	{
	  int   tempOnce =   i + 10000 -( least_size )   ;  
	    fseek( fptr , least_size , SEEK_SET );
	    fread( buf , 1, tempOnce , fptr );
	    fseek( fptr , -tempOnce+temp , SEEK_CUR );
	    fwrite( buf , 1, tempOnce ,fptr );
	}
    }

    // change the size value too 
    {
	int temp_size = new_frame_size +1 ; 
	char * buf1 = ( char *) ( & temp_size );
	char buf2[4] = { buf1[3] , buf1[2] , buf1[1] , buf1[0] } ; 
	fseek( fptr , frame_pos+4 , SEEK_SET );
	fwrite( buf2 , 1, 4, fptr );
    }
return e_success ;
}



#endif
