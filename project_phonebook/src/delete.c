/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
*/

#include <stdio.h>
#include <stdlib.h>
#include "common.h"
void delete_contact()
{
    char name[15] , ch ; 
    int count = 0 ; 
    int pos , first_pos ;
    Contact c4 ;
    printf("Enter the name : ");
    scanf("%s",name);

    rewind( fptr );

    while( ( ch = fgetc( fptr ) ) != '\n' );

   while( 1 )
   {
       if( ch == EOF )
	   break ;

      pos = ftell( fptr );
      if ( extract( &c4 ) != e_success ) 
	  break ;
            
      if( count == 0 )
	  first_pos = pos ;

      if( strstr( c4.name , name ) != NULL )
      {
      count++ ;
	  printf("pos -- > %d\n",pos);
	  print_contact( &c4 );
      }
   }
    if( count == 0 )
    {
	printf("------No match found-------");
	return ;
    }
    printf("--->which postion data need to delete as above list : ");
    int opt_pos ;
    scanf("%d",&opt_pos);
    if( !(opt_pos >= first_pos && opt_pos <= pos) )
    {
	printf("----Invalid postion-----\n");
	return ;
    }

    fseek( fptr , opt_pos , SEEK_SET );
    char temp_name[15] ;
    int i = 0;

    while( ( ch = fgetc( fptr ) ) != ',')
       temp_name[i++] = ch ;	
    temp_name[i] = 0 ;

    if( strstr( temp_name , name ) == NULL || strstr( temp_name , ".com" ) != NULL )
    {
	printf("----Invalid postion----\n");
	return ;
    }


    fseek( fptr , opt_pos , SEEK_SET );
    extract( &c4 ) ;
	  print_contact( &c4 );
    
   int len = strlen( c4.name ) + strlen( c4.phone ) + strlen( c4.email ) + strlen( c4.location ) + 4 ;


rearrange( opt_pos , len , "dec" );


contact_count_dec() ;		// to decrease count of contacts at top of the file 

printf("-----Successfully deleted------\n");

}

void contact_count_dec()
{
    char str[4] = { 0 };
    int ch_count = 0 ; 
    int num ;
    char ch ;

    fseek( fptr , 1 , SEEK_SET ) ;
    while( ( ch = fgetc( fptr ) ) != '#' )
    {
	str[ch_count] = ch ;
	ch_count++ ;
    } 
    num = atoi( str ) ;
    if( num == 10 || num == 100 || num == 1000 )
    {
	rearrange( ftell( fptr) - 1 , 1 , "dec" );
	int i = 0 ;
	while( i < ch_count-1 )
	{
	    str[i] = '9' ;
	    i++ ;
	}
	fseek( fptr , 1 , SEEK_SET );
	fwrite( str , i , 1 , fptr );
    }
    else
    {
	num--;
	int i = ch_count -1 ;    
	while( num != 0 )
	{
	    str[i] = (num % 10)+48 ;
	    num /=  10  ;
	    i-- ;
	}
	fseek( fptr , 1 , SEEK_SET );
	fwrite( str , ch_count , 1 , fptr );

    }


    return ;
}
