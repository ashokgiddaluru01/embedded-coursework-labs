/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "common.h"

void display_all()
{
    Contact c2 ;
    char ch ;
    Status flag ;
    int count = 0 ;

    rewind( fptr ) ;
    while( (ch = fgetc(fptr)) != '\n' ) ;
    while( 1)
    {
	if(  ch == EOF )
	    break ;

	if( ( flag =  extract( &c2 ) ) != e_success )
	    break ;

	count++ ;
	print_contact( &c2 ) ;
    }
    if( count == 0 )
	printf("No conntacts found\n");
}


Status extract( Contact * c )
{
    char ch ;
    int i  ;

    i = 0 ;
    while( ( ch = fgetc( fptr ) ) != ',' )
    {
	if( ch == EOF )
	{
	    return e_failure ;
	}

	c->name[i++] = ch ;
    }
    c->name[i] = 0 ; 

    i = 0 ;
    while( ( ch = fgetc( fptr ) ) != ',' )
	c->phone[i++] = ch ;
    c->phone[i] = 0 ; 

    i = 0 ;
    while( ( ch = fgetc( fptr ) ) != ',' )
	c->email[i++] = ch ;
    c->email[i] = 0 ; 

    i = 0 ;
    while( ( ch = fgetc( fptr ) ) != '\n' )
	c->location[i++] = ch ;
    c->location[i] = 0 ; 

	    return e_success ;
}

void print_contact( Contact * c )
{
    printf("----------------------------------------------\n");
    printf("Name\t\t--->\t%s\n",c->name);  
    printf("Phone\t\t--->\t%s\n",c->phone);  
    printf("Email\t\t--->\t%s\n",c->email);  
    printf("Location\t--->\t%s\n",c->location);  
}





