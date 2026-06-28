/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
*/

#include "header.h"

FILE * fptr = NULL ;
int main( int argc , char ** argv )
{
    if ( validation( argc , argv )  != SUCCESS  ) 
	return 0 ;

	Ch_type var_ch_type ;
	char ch ;
	
    while( !feof( fptr ) )
    {

	ch = fgetc( fptr ) ;
	
	if( ( var_ch_type = check_ch( ch )  ) ==  num_ch ) 
	    check_num_or_var( ch );
	else if( ( var_ch_type = check_ch( ch ) ) == char_ch )
	check_var_or_keyword( ch ) ;
	else if( ( var_ch_type = check_ch( ch ) ) == special_ch )
	    check_special_chars( ch );
	
    }
}

Status validation( int argc , char ** argv )
{
    if( argc != 2 )
    {
	printf("Invalid number of arguents\n");
	return FAILURE ; 
    }

    char * cptr ;

    if( ( cptr =  strchr( argv[1] , '.' ) ) == NULL || strcmp( cptr , ".c" ) != 0 )
    {
	printf("The file is not c file\n");
	return FAILURE  ;
    }

    if( ( fptr = fopen( argv[1] , "r" ) ) == NULL )
    {
	printf("The file is not exsited\n");
	return FAILURE ;
    }
    return SUCCESS ;
 
}

Ch_type check_ch( char ch ) 
{
    if( isalpha( ch ) || ch == '_' )
	return char_ch ;
    else if( isdigit( ch ) ) 
	return num_ch ;
    else if( ( ch >= 33 && ch <= 47 ) || ( ch >= 58 && ch <= 64 ) || ( ch >= 91 && ch <= 96 ) || ( ch >= 123 && ch <= 126 ) )
	return special_ch ;
    else
	return nop_ch ;
}








