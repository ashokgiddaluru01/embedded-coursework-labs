/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "header.h"

void update_fun( Main_node * arr[] , List_node **argv_head )
{
    // check data base is empty or not
    for( int i = 0 ; i < 27 ; i++ )
    {
	// if not empty print error and return 
	if( arr[i] != NULL )
	{
	    printf("---database is not empty cant update----\n");
	    return  ;
	}
    }

    char file_name[20] ;
    char * str ;
    char buf[150] ;
    FILE * fptr ;
    printf("------\nEnter the backup file name to update data base : ");
    scanf("%s",file_name);

    // check the file open or not and valid backup file or not 
    if( ( fptr = fopen( file_name , "r" )) == NULL )
    {
	printf("----File not existed----\n");
	return ;
    }

    fseek( fptr , 0 , SEEK_SET );
    char ch = fgetc(fptr);
    fseek( fptr , -2 , SEEK_END );

    if( ch != '#' ||  fgetc( fptr ) != '#' )
    {
	printf("----Invalid backup file for update , give a valid filename----\n");
	return ;
    }	

    rewind( fptr );
    char word[40] ;
    int count , key ;
    Main_node * temp_main , * new_main , * prev_main ;
    File_node * temp_file , * new_file , * prev_file ;
    List_node * list_temp , * list_prev ;

    // if valid file then start extracting data from the file 
    while( !feof( fptr ) )
    {
	if( ch == EOF )
	    break ;

	// extract each line from backup 
	fscanf( fptr ,"%s",buf );
	ch = fgetc( fptr );
	ch = fgetc( fptr );

	// from buffer check the key 
	str = strtok( buf , ";#");
	key = atoi( str ); 

	temp_main = arr[key] , prev_main = NULL ;

	// after key extract word and count
	str = strtok( NULL , ";");
	strcpy( word , str );
	count = atoi( strtok( NULL , ";") );

	// create node and update data
	new_main = malloc( sizeof( Main_node ) );
	new_main->word = malloc( strlen( word ) + 1 );

	strcpy( new_main->word , word );
	new_main->file_count = count ;
	new_main->main_link = NULL ;
	new_main->file_link= NULL ;

	// if table index value is null , link  the node to index value , else link to last existed nodee
	if( arr[key] == NULL ) 
	    arr[key] = new_main ;
	else 	
	    temp_main->main_link = new_main ;

	temp_main = new_main ;

	// extract filenames one by one and link 
	while( ( str = strtok( NULL , ";#") ) != NULL )
	{
	    strcpy( file_name , str );
	    count = atoi( strtok( NULL , ";#") );

	    new_file = malloc( sizeof( File_node ) );
	    new_file->file_name = malloc( strlen( file_name ) + 1 );
	    strcpy ( new_file->file_name , file_name ) ;
	    new_file->word_count = count ;
	    new_file->file_link = NULL ;

	    list_temp = *argv_head , list_prev = NULL ;
	    while( list_temp != NULL )
	    {
		if( strcmp( new_file->file_name , list_temp->file_name ) == 0 )
		    break ;
		list_prev = list_temp ;
		list_temp = list_temp->link ;
	    }

	    // if file existed in the linked list where we stored valid file names from commmand line 
	    // then remove that file name from nodes
	    if( list_temp != NULL )
	    {
		if( list_prev == NULL )
		    *argv_head = list_temp->link ;
		else 
		    list_prev = list_temp->link ;
		free( list_temp ) ;						    
	    }
	    
	    // if word node file link is null , connect the file node to word node link 
	    if( temp_main->file_link == NULL )
		temp_main->file_link = new_file ;
	    else // else link new file node to last existed file node link 
		temp_file->file_link  = new_file ; 

	    temp_file = new_file ;
	}
    }
    fclose( fptr );
    printf("----Successfully updated database-----\n");
}
