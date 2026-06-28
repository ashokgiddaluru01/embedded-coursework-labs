/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "common.h" 
FILE * fptr ; 
int main()
{
    if ( ( fptr = fopen( "phonebook.csv" , "r+" )) == NULL )
    {	
	if ( ( fptr = fopen( "phonebook.csv" , "w+" )) == NULL )
	{
	    printf("Unable to open the file\n");
	    return 0 ;
	}
    }

    rewind( fptr );
    if( fgetc(fptr) != '#' )
    {
	rewind( fptr );
	char buf[5] = { '#','0','#',10 } ;
	fwrite( buf , 1 , 4 , fptr ); 
    }

    int opt ;
    char flag ;
    do
    {
	printf("1.Add contact\n2.Edit contact\n3.Search contact\n4.Delete contact\n5.List all contact\nEnter the option\n");
	scanf("%d",&opt);

	switch ( opt )
	{
	    case 1:
		add_contact();
		break ;
	    case 2:
		edit_contact();
		break ;
	    case 3:
		search_contact();
		break ;
	    case 4:
		delete_contact();
		break ;
	    case 5:
		display_all();
		break ;
	    default :
		printf("Invalid input");
		break ;
	}
	do
	{
	    printf("Do u want to continue (y/n) :");
	    scanf(" %c",&flag);
	}while(flag != 'y' && flag != 'Y' && flag != 'n' && flag != 'N' );
    }while(flag == 'y' ||  flag == 'Y' );


    fclose( fptr ) ;
    return 0 ;
}

