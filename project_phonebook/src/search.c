/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "common.h"

void search_contact()
{
    int opt ;
    printf("Search by-->\n1.name\n2.number\n3.email\n4.location\n5.Exit\n");
	scanf("%d",&opt);
    switch ( opt )
    {
	case 1 :
	    search_name();
	    break;
	case 2 :
	    search_number();
	    break;
	case 3 :
	    search_email();
	    break;
	case 4 :
	    search_location();
	    break;
	case 5 :
	    return ;
	default :
	    printf("Invalid input\n");
	    break;
    }

}

void search_name()
{
    char name[15]  ;
    char ch ;
    int count = 0  ;
    Status flag ;
    Contact c3 ;
    printf("Enter the name\n");
    scanf("%14s",name);
    rewind( fptr ) ;
    while( ( ch = getc( fptr )) != '\n');

    while( 1 )
    {
	if( ch == EOF )
	    break ;

	if( ( flag = extract( &c3 ) ) != e_success ) 
	    break;
	if( strstr( c3.name , name ) )
	{
	    count++ ;
	    print_contact( &c3 ) ;
	}
    }
    if( count == 0 ) 
	printf("-------No match found--------");
}


void search_number()
{
    char number[11]   ;
    char ch ;
    int count = 0  ;
    Status flag ;
    Contact c3 ;
    printf("Enter the numner\n");
    scanf("%10s",number);
    rewind( fptr ) ;
    while( ( ch = getc( fptr )) != '\n');

    while( 1 )
    {
	if( ch == EOF )
	    break ;

	if( ( flag = extract( &c3 ) ) != e_success ) 
	    break;
	if( strstr( c3.phone , number ) )
	{
	    count++ ;
	    print_contact( &c3 ) ;
	}
    }
    if( count == 0 ) 
	printf("-------No match found--------");
}


void search_email()
{
    char email[20]   ;
    char ch ;
    int count = 0  ;
    Status flag ;
    Contact c3 ;
    printf("Enter the email\n");
    scanf("%19s",email);
    rewind( fptr ) ;
    while( ( ch = getc( fptr )) != '\n');

    while( 1 )
    {
	if( ch == EOF )
	    break ;

	if( ( flag = extract( &c3 ) ) != e_success ) 
	    break;
	if( strstr( c3.email , email ) )
	{
	    count++ ;
	    print_contact( &c3 ) ;
	}
    }
    if( count == 0 ) 
	printf("-------No match found--------");
}


void search_location()
{
    char location[20]   ;
    char ch ;
    int count = 0  ;
    Status flag ;
    Contact c3 ;
    printf("Enter the location\n");
    scanf("%19s",location);
    rewind( fptr ) ;
    while( ( ch = getc( fptr )) != '\n');

    while( 1 )
    {
	if( ch == EOF )
	    break ;

	if( ( flag = extract( &c3 ) ) != e_success ) 
	    break;
	if( strstr( c3.location , location ) )
	{
	    count++ ;
	    print_contact( &c3 ) ;
	}
    }
    if( count == 0 ) 
	printf("-------No match found--------");
}




