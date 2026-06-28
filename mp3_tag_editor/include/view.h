#ifndef VIEW_H
#define VIEW_H

//#define OK
class view 
{
    protected :
	char * fname ;
	FILE * fptr ;
	char * title ;
	short title_len ;
	char * artist ;
	short artist_len ;
	char * album ;
	short album_len ;
	char * year ;
	short year_len ;
	char * content ;
	short content_len ;
	char * comment ;
	short comment_len ;

    public :
	//////////
	/*
	   is enum and macron can comes under opps 
	   is file functions comes under oops function
	 */


	//////


	/* to check view mode arguments are valid or not  */
	Status view_read_and_validation( int argc , char * argv2 );

	/*to open mp3 file in read mode */
	Status open_file( );

	/*check for version */
	Status check_tag( );

	/* collect rewuired details to display */
	Status view_info_collect( );

	/* to extract title */
	Status extract_title( );

	/* to extract detailst */
	Status extract_common( const char * code );

	/* to get size in little endian */
	short find_size( );

	/* to extract content characters from file */
	char * copy_cont( short size );

	/* to extract artist */
	Status extract_artist( );

	/* to extract album */
	Status extract_album( );

	/* to extract year */
	Status  extract_year( );

	/* to extract content */
	Status extract_content( );

	/* to extract comment */
	Status extract_comment( );

	/* to dispalay deatail */
	void display() ;

	/*print by character by character */
	void print( char *info , short size) ;

};

Status view::view_read_and_validation( int argc , char * argv2 )
{
    Status flag ; 
    if ( argc != 3 || strcmp(strchr( argv2 , '.' ) , ".mp3" ) )
    {
	cout<<"To view pass like : "<<argv2<<" -v mp3filename\n" ;
	return e_failure ; 
    }

    cout<<"Selected view mode\n" ; 
    fname = argv2  ;
    flag = open_file() ;
    if( flag != e_success )
	return e_failure ;

    flag != check_tag() ;
    if ( flag != e_success )
	return e_failure ;

    //    cout<<fname ;
    return e_success ;
}

Status view::open_file()
{
    if( (fptr =fopen( fname , "r+" )) == NULL )
    {
	cout<<"Unabble to open file\n" ;
	return 	e_failure ; 
    }
    cout<<"File opened successfully\n" ;
    return e_success ;
}

Status view::check_tag()
{
    fseek(fptr, 3 , SEEK_SET );
    short tag_value ;
    fread( &tag_value , 2 , 1 , fptr );
    if( tag_value != 0x3 )
    {
	cout<<"Its not ID3v2.3 enter valid mp3 file with ID3v2.3\n" ;
	return e_failure ; 
    }
    cout<<"The file tag version is ID3v2.3\n" ;
    return e_success ;
}

Status view::view_info_collect()
{

    Status flag = extract_title( );

    if ( flag != e_success )
	return e_failure ;

    flag = extract_artist();
    if ( flag != e_success )
	return e_failure ;

    flag = extract_album();
    if ( flag != e_success )
	return e_failure ;

    flag = extract_year( );
    if ( flag != e_success )
	return e_failure ;

    flag = extract_content( );
    if ( flag != e_success )
	return e_failure ;

    flag = extract_comment( );
    if ( flag != e_success )
	return e_failure ;

    return e_success ;
}

Status view::extract_title()
{
    Status flag ;
    fseek( fptr , 10 , SEEK_SET );
    flag = extract_common("TIT2" );
    if( flag != e_success )
    {
	title_len = 30 ;
	title = new char[30] ;
	strcpy ( title , "<----------Unknown---------->" ) ;
    }
    else
    {
	title_len = find_size(  );

	title = copy_cont( title_len -1  );
    }
#ifdef OK
    print( title , title_len -1 ) ; ///////////
#endif
    return e_success ;
}
Status view::extract_common(const char * code )
{
    fseek( fptr , 0, SEEK_SET );
    int i = 0 ;
    while ( i < 500 ) 
    {
	if(  code[0] == fgetc( fptr ) && code[1] == fgetc( fptr ) && code[2] == fgetc( fptr ) && code[3] == fgetc( fptr ) ) 
	{
	    return e_success ;
	}
	i++ ;
    }




    /*
       char buf[5] = { 0 } ;
       fread(buf,1,4,fptr);
    //    cout<<buf<<"\t\t:\t"  ;	/////////
    if( strcmp( buf , code ) != 0 )
    {
    cout<<"details not found\n" ;
    return e_failure ;
    }
    return e_success ;
     */
    return e_failure ;
}

short view::find_size()
{
    char buf[4] ;
    fread( buf , 4 , 1 , fptr );
    char i = 2 , temp  ;
    while( i-- )
    {
	temp = buf[i] ;
	buf[i] = buf[3-i] ;
	buf[3-i] = temp ;
    }
    int size = *((int *)buf) ;
    return size ;
}

char * view::copy_cont( short size )
{
    fseek( fptr , 3 , SEEK_CUR ); 
    //char * info = (char *)calloc( size+1 , 1 );
    char * info = new char[size+1] ;
    fread( info , size , 1 , fptr );
    info[size] = 0 ;
        return info  ;
}


Status view::extract_artist()
{
    Status flag ;
    flag = extract_common("TPE1" );

    if( flag != e_success )
    {
	artist_len = 30 ;
	artist = new char[30] ;
	strcpy ( artist , "<----------Unknown---------->" ) ;
    }
    else
    {
	artist_len = find_size(  );

	artist = copy_cont( artist_len -1  );
    }

#ifdef OK
    print( artist , artist_len -1 ) ; ///////////
#endif
    return e_success ;
}


Status view::extract_album()
{
    Status flag ;
    flag = extract_common("TALB" );

    if( flag != e_success )
    {
	album_len = 30 ;
	album = new char[30] ;
	strcpy ( album , "<----------Unknown---------->" ) ;
    }
    else
    {
	album_len = find_size(  );

	album  = copy_cont( album_len - 1 );
    }

#ifdef OK
    print( album , album_len -1 ) ; ///////////
#endif
    return e_success ;
}


Status view::extract_year()
{
    Status flag ;
    flag = extract_common("TYER" );

    if( flag != e_success )
    {
	year_len = 30 ;
	year = new char[30] ;
	strcpy ( year , "<----------Unknown---------->" ) ;
    }
    else
    {
	year_len = find_size(  );

	year = copy_cont( year_len - 1 );
    }

#ifdef OK
    print( year , year_len -1 ) ; ///////////
#endif
    return e_success ;
}


Status view::extract_content()
{
    Status flag ;
    flag = extract_common("TCON" );

    if( flag != e_success )
    {
	content_len = 30 ;
	content = new char[30] ;
	strcpy ( content , "<----------Unknown---------->" ) ;
    }
    else
    {
	content_len = find_size(  );

	content = copy_cont( content_len -1 );
    }
#ifdef OK
    print( content , content_len -1 ) ; ///////////
#endif
    return e_success ;
}

Status view::extract_comment()
{
    Status flag ;
    flag = extract_common("COMM" );

    if( flag != e_success )
    {
	comment_len = 30 ;
	comment = new char[30] ;
	strcpy ( comment , "<----------Unknown---------->" ) ;


    }
    else
    {
	comment_len = find_size(  );

	comment = copy_cont( comment_len - 1 );
    }
#ifdef OK
    print( comment , comment_len -1 ) ; ///////////
#endif
    return e_success ;
}

void view::display()
{

    cout<<"----------------------------------------------------------------------\n" ;

    cout<<"Title\t\t:\t" ;
    print(title , title_len - 1) ;
    cout<<"artist\t\t:\t" ;
    print(artist, artist_len -1 ) ;
    cout<<"album\t\t:\t" ;
    print(album , album_len -1 )  ;
    cout<<"year\t\t:\t" ;
    print(year , year_len -1 ) ;
    cout<<"content\t\t:\t" ;
    print(content , content_len -1 ) ;
    cout<<"comment\t\t:\t" ;
    print(comment , comment_len -1 ) ;
    cout<<"----------------------------------------------------------------------\n" ;

}

void view::print( char * info , short size ) 
{
    short i = 0 ;
    while( i < size )
    {
	cout<<*(info+i) ;
	i++ ;
    }
    cout<<'\n' ;
    return ;
}

#endif








