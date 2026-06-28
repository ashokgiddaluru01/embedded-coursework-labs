/*
Name : Ashok
Date : 10-5-24 
Description : Inverted search
Sample input :
Sample output :
 */

#include <stdio.h>
#include "header.h" 

int main(int argc , char * argv[] )
{
    Main_node * arr[27] = { NULL };
    int opt ;

    List_node * argv_head = NULL ;	// Initialising head pointer to store valid file names
    create_argv_list( &argv_head , argv ); // to validate give file names

    printf("1.create\n2.display\n3.search\n4.update\n5.save\n6.exit\n");
    while( 1 )
    {
	printf("-->Enter the choice -->\n");
	scanf("%d",&opt);
	switch( opt )
	{
	    case 1:
		create_fun( arr  , &argv_head );
		break ;
	    case 2 :
		display_fun( arr );
		break ;
	    case 3 :
		search_fun( arr );
		break ;
	    case 4 :
		update_fun( arr , &argv_head );
		break;
	    case 5 :
		save_fun( arr );
		break ;
	    case 6 :
		return 0 ;
	    default :
		printf("Ivalid option\n");
		break  ;
	}
    }
}

void create_argv_list( List_node **argv_head , char * argv[] )
{
    int i = 0 ;
    char * str ;
    List_node * temp , * prev ;
    FILE * fptr ;

    printf("---------------\n");
    while( argv[++i] != NULL )
    {
	//checking for txt extention 
	if( ( str =  strchr ( argv[i] , '.' )) != NULL && strcmp( str , ".txt" ) == 0 )
	{
	    temp = *argv_head , prev = NULL ;
	    while( temp != NULL )
	    {
		// validating duplicate or not
		if( strcmp( temp->file_name , argv[i] ) == 0 )
		    break ;

		prev = temp ;
		temp = temp->link ;
	    }
	    if ( temp == NULL ) 
	    {
		// checking file existe or not 
		fptr = fopen( argv[i] , "r" ) ;
		if( fptr != NULL )
		{
		    fseek( fptr , 0 , SEEK_END );
		    // checking file empty or not 
		    if( ftell( fptr ) != 0 )
		    {
			List_node * new = malloc( sizeof( List_node ) ) ;
			new->file_name = argv[i] ;
			new->link = NULL ;

			if( *argv_head == NULL )
			    *argv_head = new;
			else
			    prev->link = new ;
		    } 
		    else
			printf("File %s is empty\n",argv[i]);
		}
		else
		    printf("File %s is not existed\n",argv[i]);
	    }
	    else
		printf("File %s is already existed\n",argv[i]);
	}
	else
	    printf("File %s is invalid file formate\n",argv[i]);
    }

    // printing the valid filename 
    printf("successful: inserting file name : \n");
    temp = *argv_head ;
    while( temp != NULL )
    {
	printf("%s\n",temp->file_name);
	temp = temp ->link ;
    }
    printf("---------------\n");
}







