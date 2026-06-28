/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <iostream>
#include <cstring>
using namespace std ;
#include "type.h"	// enum types 
#include "view.h"
#include "edit.h"

//////////////
/*

   can we use enum , macrons in oops 
   can we use string predefine functions and file functions
 */
/////////////




int main( int argc , char * argv[] )
{
    if ( argc < 2 || argc > 5 )
    {
	goto print_error;

    }

    Operation op_type ;
    if( strcmp(argv[1] , "-v" ) == 0 )
	op_type =  e_view ;
    else if( strcmp( argv[1] , "-e" ) == 0 )
	op_type =  e_edit ;
    else if( strcmp( argv[1] , "--help" ) == 0 )
	op_type =  e_help ;
    else
	op_type =  e_unsupport ;

    if ( op_type == e_view )
    {

	Status flag ;
	view v1 ;

	flag = v1.view_read_and_validation( argc ,argv[2]   ) ;
	if( flag != e_success )
	    return 0 ;

	flag = v1.view_info_collect( );
	if ( flag != e_success )
	{
	    cout<<"Failed to collect metadata\n";
	}
	//	printf("hello------------\n");////
	v1.display();

	return 0 ;
    }
    else if( op_type == e_edit )
    {
	Edit e1 ;
	Status flag = e1.edit_read_and_validation( argc , argv ) ;

	if( flag != e_success )
	{
	    cout<<"To edit please pass like : ./a.out -e -t/-a/-A/-y/-c/-C  changing_text mp3filename\n" ;
	    return 0 ;
	}

	flag = e1.extract_edit_content();
	if( flag != e_success )
	{
	    cout<<"-Unable to fetch selected frame in file header\n";   
	    return 0 ;
	}
	flag = e1.edit_frame_info() ;
	if( flag != e_success )
	{
	    cout<<"frame editing failed\n" ;
	    return 0 ;
	}
	e1.edit_print() ;
	return 0 ; 

    }
    else if( op_type == e_help )
    {
	cout<<"-------------------------------------------------------------------------\n" ;
	cout<<"1. -v -> to view mp3 file contents\n" ;
       cout<<"2. -e -> to edit mp3 file contents\n" ;
	cout<<"2.1. -t -> to edit song title\n" ;	    
	cout<<"2.2. -a -> to edit song artist\n" ;	    
	cout<<"2.1. -A -> to edit song album name\n" ;	    
	cout<<"2.1. -y -> to edit year\n" ;	    
	cout<<"2.1. -c -> to edit song content frame\n" ;	    
	cout<<"2.1. -C -> to edit song comment frame\n" ;	   
       cout<<"----------------------------------------\n" ;	
	cout<<"To vies please pass like : ./a.out -v mp3filename\n" ;
	cout<<"To edit please pass like : ./a.out -e -t/-a/-A/-y/-c/-C  changing_text mp3filename\n" ;
	cout<<"-------------------------------------------------------------------------\n" ;
    }
    else
    {

print_error:
	cout<<"#*------------------------------------------*#\n" ;
	cout<<"Error: ./a.out : Invalid arguments\n" ;
	cout<<"To vies please pass like : ./a.out -v mp3filename\n" ;
	cout<<"To edit please pass like : ./a.out -e -t/-a/-A/-y/-c/-C  changing_text mp3filename\n" ;
	cout<<"To get help pass like : ./a.out --help\n" ;
	cout<<"#*------------------------------------------*#\n" ;
    }
    return 0 ;
}
