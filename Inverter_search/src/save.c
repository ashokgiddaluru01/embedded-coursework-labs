/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "header.h"
void save_fun( Main_node * arr[] ) 
{
    char file_name[30] ;
    FILE * fptr ;
    printf("Enter the file_name for backup : ");
    scanf("%s",file_name);

    char * str ;
    // check the given file name is txt or not
    if( ( str = strchr( file_name , '.' ) ) == NULL || strcmp( str , ".txt" ) != 0 )
    {
	printf("---Enter the the valid filename with .txt----\n");
	return ;
    }

    if( ( fptr = fopen( file_name , "w" )) == NULL  )
    {
	printf("---File unable to open---\n");
	return ;
    }

    File_node * file_temp ;
    Main_node * word_temp ;

    // run all the table index
    for( int i = 0 ; i < 27 ; i++ )
    {
	// if index is empty then skip
	if( arr[i] == NULL )
	    continue ;

	// if index not empty save and travers untill last node
	word_temp = arr[i] ;
	while( word_temp != NULL )
	{
	    fprintf(fptr,"#%d;",i);
	    fprintf(fptr,"%s;%d;",word_temp->word,word_temp->file_count);

	    file_temp = word_temp->file_link ;
	    // save and travers all filename nodes 
	    while( file_temp != NULL )
	    {
		fprintf(fptr,"%s;%d;",file_temp->file_name,file_temp->word_count);
		file_temp = file_temp->file_link ;
	    }
	    fprintf(fptr,"#\n");
	    word_temp = word_temp->main_link ;
	}
    }
    fclose( fptr );
    printf("----Successfully backped the database\n"); 
}



