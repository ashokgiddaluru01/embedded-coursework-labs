/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
*/

#include "header.h"

void check_var_or_keyword( char ch ) 
{
    word[0] = ch ;
    int i = 1 ;

    while( !feof( fptr ) )
    {

	ch = fgetc ( fptr ) ;

	if( check_ch( ch ) == special_ch )
	{
	    fseek( fptr , -1 , SEEK_CUR );
	    word[i] = '\0' ;
	    break ;
	} 

	if( ch == '\n' || ch == '\t' || ch == ' ' )
	{
	    word[i] = '\0' ;
	    break ; 
	}
	word[i++] = ch ;
    }

    i = 0 ; 
    while( res_keyword_data[i] != NULL )
    {
	if( strcmp( word , res_keyword_data[i] ) == 0 )
	{
	    printf("%-20s -> datatype keyword\n",word);
	    return ;
	}
	i++ ;
    }

    i = 0 ; 

    while( res_keyword_non_data[i] != NULL )
    {
	if( strcmp( word , res_keyword_non_data[i] ) == 0 )
	{
	    printf("%-20s -> keyword\n",word);
	    return ;
	}
	i++ ;
    }

    printf("%-20s -> Identifier\n",word);
}





