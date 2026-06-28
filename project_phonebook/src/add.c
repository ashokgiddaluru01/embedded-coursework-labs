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

void add_contact() 
{
    /*
       char name[15] ;
       char phone[10] ;
       char gmail[20] ;
       char location[10] ;
     */
    Contact c1 = { 0 };
    int opt ;
    printf("add contact : ---------------------------------------->\n");
    printf("1.Name\t2.Mobile_number\t3.Email\t4.Location\n5.save\t6.Exit\nEnter option : ");
    scanf("%d",&opt);
    do 
    {  

	switch (opt)
	{
	    case 1:
		printf("Enter the name : ");
		__fpurge( stdin );
		scanf("%14[^\n]",c1.name);
		break ;
	    case 2 :
		printf("Enter the Mobile_number : ");
		__fpurge( stdin );
		scanf("%10[0-9]",c1.phone);
		break ;
	    case 3 :
		printf("Enter the Email : ");
		__fpurge( stdin );
		scanf("%19s",c1.email);
		break ;
	    case 4 :
		printf("Enter the Location : ");
		__fpurge( stdin );
		scanf("%9s",c1.location);
		break ;
	}
	do
	{
	    printf("Enter the option : ");
	    __fpurge( stdin );
	    scanf("%d",&opt);
	} while( opt < 1 ||  opt > 6 );
    }while( opt >= 1 && opt <= 4 );

    if ( opt == 6 ) 
	return ;
    Status flag ;

    flag = insert_validation (&c1 );

    if ( flag != e_success )
	return  ;

    int len = strlen(c1.name);
    len = len + strlen(c1.phone);
    len = len + strlen(c1.email);
    len = len + strlen(c1.location);
    int contact_length = len+4 ;

    char buf[contact_length] ;

    sprintf( buf ,"%s,%s,%s,%s\n",c1.name,c1.phone,c1.email,c1.location);

    int position =  insert_position( c1.name) ;

    fseek( fptr , 0 , SEEK_END );
    if( ftell( fptr ) != position ) 
	rearrange( position ,  contact_length , "inc" ) ;

    insert_contact( position , contact_length , buf ) ;

      contact_count_inc();	// to increment count at top

    printf("Successfully added contact\n");

    return ;
} 

Status insert_validation( Contact * c1 )
{

    if( strlen( c1->phone ) != 10 )
    {
	printf("Enter valid 10 digits number\n");
	return e_failure ;
    }
    char *cptr2 , * cptr1 = strchr( c1->email , '@' ) ;
    if(   cptr1 == NULL || ( cptr2 = strstr( cptr1 , ".com" ) ) == NULL || strcmp( cptr2 , ".com" ) )
    {
	printf("Enter valid email ID\n");
	return e_failure ;	
    }

    Status flag = exact_search( c1 ) ;
    return flag ;
 //   return e_success ;
}

Status exact_search( Contact *c1 )
{
    int len = strlen(c1->name);
    len = len + strlen(c1->phone);
    len = len + strlen(c1->email);

    char buf[len+1+2] ;
    sprintf( buf ,"%s,%s,%s,",c1->name,c1->phone,c1->email);

    char flag ;  
    char ch ;
    int count ;
    char *  cptr = buf ;

    rewind( fptr ) ;
    while( fgetc(fptr) != '\n');
    while( 1 )
    {
	if( fgetc(fptr) == EOF  )
	    break ;
	flag = 0 ;
	count = 0 ;
	cptr = buf ;
	while(  count < 3 )
	{
	    ch = fgetc( fptr );
	    if( ch == ',' )
	    {
		count++ ;
		continue ;
	    }
	    if( ch != *cptr++ ) 
	    {
		while( fgetc( fptr ) != ',') ;

		while( *cptr++ != ',' );
		count++ ;
	    }
	    else 
	    {
		flag = 1 ;
		while( ch = fgetc( fptr )  != ',' )
		{ 
		    if( ch != *cptr++) 
		    {
			while(  ch = fgetc( fptr ) != ',') ;
			while( *cptr++ != ',' );
			flag = 0 ;
			count++ ;
			break ;
		    } 
		}
	    }
	    if( flag == 1 ) break ;
	}	
	if( flag == 1 ) 
	    break ; 
	while(  ch = fgetc(fptr) != '\n')	;
    }
    if ( flag == 1 )
    {
	switch ( count )
	{
	    case 0 :
		printf("Name already existed in contacts\n");
		break ;
	    case 1 :
		printf("Number already existed in contacts\n");
		break ;
	    case 2 :
		printf("email already existed in contacts\n");
		break ;
	}
	return e_failure ;
    }
    return e_success ;
}

int insert_position( char * name ) 
{
    fseek( fptr , 0 , SEEK_SET  ) ;
    char ch = 1 ;
    int count = 0 ;
    rewind( fptr ) ;
    // sort_insert 
    while( !feof( fptr ) )
    {
	if ( ( ch = fgetc( fptr )) == '\n' )
	{
	    count++ ;
	}
    }	
    if(count == 1 )
	return ftell(fptr);	

    rewind( fptr ) ;
    while( ( ch = fgetc( fptr )) != '\n' ); 

    int size = count - 1 ; 
    char str[size][15] ;
    memset( str , 0 , size * 15 ) ; 
    int arr[size] ;

    int i = 0, j ;

    while ( i < size ) 
    {
	j = 0 ; 
	arr[i] = ftell(fptr);

	while( ( ch = str[i][j++] = fgetc(fptr)) != ',') ; 
	str[i][j--] = 0 ;

	while( ( ch = fgetc( fptr )) != '\n' );

	i++ ;
    }
    i = -1 ;
    char flag = 0 ;
    while( ++i < size  )
    {
	if ( str[i][0] > name[0] ) 
	    return arr[i] ;
	if ( str[i][0] < name[0] )
	    continue ;

	if( str[i][0] == name[0] ) ;  
	{
	    flag = 0 ; 
	    j = 1 ;
	    while( str[i][j] != 0 )
	    {
		if ( str[i][j] > name[j] )
		{
		    return arr[i] ;
		}
		else if ( str[i][j] < name[j] ) 
		{
		    flag = 1 ;
		    break  ;
		}	
		j++ ;
	    }
	}
    }
    return ftell( fptr ) ;
}


void insert_contact( int position ,int length  , char * buf )
{
    fseek( fptr , position , SEEK_SET ) ;
    fwrite( buf , length , 1 , fptr );  

    return ;
}



void contact_count_inc()
{
    char str[4] = { 0 };
    int ch_count = 0 ; 
    int num ;
    char ch ;

    fseek( fptr , 1 , SEEK_SET ) ;
    while( ( ch = fgetc( fptr ) ) != '#'  )
    {
	printf("ch -- %c\n",ch);
	str[ch_count] = ch ;
	ch_count++ ;
    } 
    num = atoi( str ) ;

    if( num == 9 || num == 99 || num == 999 )
    {
	rearrange( ftell( fptr) - 1 , 1 , "inc" );
	int i = 1 ;
	str[0] = '1' ;
	while( i < ch_count+1 )
	{
	    str[i] = '0' ;
	    i++ ;
	}
	fseek( fptr , 1 , SEEK_SET );
	fwrite( str , i , 1 , fptr );
    }
    else
    {
	num++;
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


