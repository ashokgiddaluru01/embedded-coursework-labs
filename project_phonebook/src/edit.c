/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "common.h"

void edit_contact()
{
    /////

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
    printf("--->which postion data need to edit as above list : ");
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

    int prev_len = strlen( c4.name ) + strlen( c4.phone ) + strlen( c4.email ) + strlen( c4.location ) + 4 ;

    Contact c5 = c4 ;
    print_contact( &c5 ) ;
    if( read_edit_info( &c4 , &c5 ) != e_success )
	return ;

    Status flag =  insert_validation( &c5 ) ;
    if( flag != e_success )
	return ;

    rearrange( opt_pos , prev_len , "dec" );

    int new_len = strlen( c5.name ) + strlen( c5.phone ) + strlen( c5.email ) + strlen( c5.location ) + 4 ;

    int contact_length = new_len ;

    char buf[contact_length] ;

    sprintf( buf ,"%s,%s,%s,%s\n",c5.name,c5.phone,c5.email,c5.location);

    int position =  insert_position_edit( c5.name) ;

    fseek( fptr , 0 , SEEK_END );
    // to check the given position is end position , then no need to rearrange bcz anyyway we are adding at end
    if( ftell( fptr ) != position )
	rearrange( position ,  contact_length , "inc" ) ;

    insert_contact( position , contact_length , buf ) ;


    printf("Successfully edited contact\n");

}


Status read_edit_info( Contact *c1 , Contact *c2 )
{
    int opt = 0  ;
    while( opt != 5  )
    {
	printf("Edit -->\n1.name\t2.phone\t3.email\t4.location\t5.save\t6.exit\n");
	printf("Enter option : ");
	scanf("%d",&opt);

	switch ( opt )
	{
	    case 1 :
		printf("Enter new name : ");
		scanf("%14s",c2->name); 
		break ;
	    case 2 :
		printf("Enter new number : ");
		scanf("%10s",c2->phone); 
		break ;
	    case 3 :
		printf("Enter new email : ");
		scanf("%19s",c2->email); 
		break ;
	    case 4 :
		printf("Enter new location : ");
		scanf("%9s",c2->location); 
		break ;
	    case 5 :
		break ;
	    case 6 :
		return e_failure ;
	    default :
		printf("Invalid option\n");
	}
    }

    if(  strcmp( c1->name , c2->name ) == 0 && strcmp( c1->phone , c2->phone ) == 0 &&  strcmp( c1->email , c2->email ) == 0 && strcmp( c1->location , c2->location ) == 0  )
    {
	printf("edit with same details cant be done\n");
	return e_failure ;
    }

    return e_success ;
}

int insert_position_edit( char * name ) 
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

    int size = count - 2 ; 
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


