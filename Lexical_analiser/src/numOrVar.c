/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include "header.h"

void check_num_or_var( char ch )
{
    word[0] = ch ;
    int i = 1 ;
    char alph_count = 0 ;
    char float_point = 0 ;

    while( !feof( fptr ) )
    {
	ch = fgetc( fptr ) ;

	if( check_ch( ch ) == char_ch ) 
	    alph_count++ ;

	if( check_ch( ch ) == special_ch )
	{
	    if( ch != '.' )
	    {
		fseek( fptr , -1 , SEEK_CUR );
		word[i] = '\0' ;
		break ;
	    }
	    else
		float_point++ ;
	}

	if( ch == '\n' || ch == '\t' || ch == ' ' )
	{
	    word[i] = '\0' ;
	    break ;
	}

	word[i++] = ch ;
    }	

    // validating
    if( alph_count == 0 && float_point == 0 )  
    {
	if ( word[0] == '0' )
	{
	    int i = 1 ;
	    while( ( ch = word[i] ) != 0 )
	    {
		if( !( ch >= '0' && ch <= '7' ) )
		{
		    printf("%-20s -> invalid tocken\n------compiler error\n",word);
		    exit ( 0 ) ;
		}
		    i++ ;
	    }
	    if( word[1] != '0' )
		printf("%-20s ->  a octal value\n",word);
	    else
	    {
		    printf("%-20s -> invalid tocken\n------compiler error\n",word);
		exit ( 0 ) ;
	    }
	}
	else if( word[0] == '0' && word[1] == 0 )
	{
		    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	    exit ( 0 ) ;
	}
	else    
	    printf("%-20s ->  a decimal value\n",word);
    }
    else if( alph_count == 0 && float_point == 1 )
	printf("%-20s ->  a real number value\n",word);
    else if( alph_count == 1 && float_point == 1 )
    {
	int i = 0 ;
	char ch1 , ch2 ;
	while( ( ch1 = word[i] ) != 0 )
	{
	    ch2 = ch1 ;
	    i++ ;
	}
	if( ch2 == 'f' )
	    printf("%-20s ->  a float value\n",word);
	else
	{
		    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	    exit ( 0 ) ;
	}
    }
    else if( float_point == 0 && word[0] == '0' )
    {
	int i ;
	if( word[1] == 'b' )
	{
	    i = 2 ;
	    while( ( ch = word[i] ) != 0 ) 
	    {
		if( ! (ch == '0' || ch == '1') ) 
		{
		    printf("%-20s -> invalid tocken\n------compiler error\n",word);
		    exit ( 0 ) ;
		}
		    i++ ;
	    }

	    printf("%-20s ->  a binary value\n",word);
	}
	else if( word[1] == 'x' )
	{
	    i = 2 ;
	    while( ( ch = word[i] ) != 0 )
	    {
		if( !( ( ch >= 'A' && ch <= 'F' ) || ( ch >= 'a' && ch <= 'f' ) || ( ch >= '0' && ch <= '9' ) ) )
		{
		    printf("%-20s -> invalid tocken\n------compiler error\n",word);
		    exit ( 0 ) ;
		}
		    i++ ;
	    }
	    if( word[2] != '0' )
		printf("%-20s ->  a hexadecimal value\n",word);
	    else
	    {
		    printf("%-20s -> invalid tocken\n------compiler error\n",word);
		exit ( 0 ) ;
	    }
	}
    }	
    else
    {
		    printf("%-20s -> invalid tocken\n------compiler error\n",word);
	exit ( 0 ) ;
    }
}




