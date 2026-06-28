/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "header.h"

void create_fun( Main_node * arr[] , List_node ** head  )
{
    if( *head == NULL )
    {
	printf("-----Alrady created with given valid files----\n");
	return ;
    }

    FILE * fptr ;
    char buf[50] , ch ;
    int key ;
    List_node * temp = *head , * free_temp ;
    *head = NULL ;
    Main_node * main_temp , * main_prev , * new_main ;
    File_node * file_temp , * file_prev , * new_file ;

    while( temp != NULL )
    {
	// open one one file to create database
	fptr = fopen( temp->file_name , "r" );

	while( !feof( fptr)  )
	{
	    // if file last characters are spaces then returns EOF and goes to while condition and get terminate 
	    if( fscanf( fptr  , "%s" ,buf ) == EOF )
		continue ;

	   // checking for key 
	    ch  = buf[0] ;
	    if( ch >= 'a' && ch <= 'z' )
		key = ch % 'a' ;
	    else if ( ch >= 'A' && ch <= 'Z' )
		key = ch % 'A' ;
	    else 
		key = 26 ; 

	    // cheking for word existence
	    main_temp = arr[key] , main_prev = NULL ;
	    while( main_temp != NULL )
	    {
		main_prev = main_temp ;
		if( strcmp( main_temp->word , buf ) == 0 )
		    break ;
		main_temp = main_temp->main_link ;
	    }

	    // if word not exsited  
	    if( main_temp == NULL )
	    {
		new_main = malloc( sizeof( Main_node ) );
		new_main->word = malloc( strlen( buf ) + 1 );
		strcpy( new_main->word , buf );
		new_main->file_count = 1 ;
		new_main->main_link = NULL ; 
		new_main->file_link = NULL ;

		new_file = malloc( sizeof( File_node ) );
		new_file->file_name =  temp->file_name ;
		new_file->word_count = 1 ;
		new_file->file_link = NULL ;
		new_main->file_link = new_file ;

		if( main_prev == NULL ) arr[key] = new_main ;
		else main_prev->main_link = new_main ;
	    }// if word existed
	    else 
	    {
		// check filename existed or not 
		file_temp = main_temp->file_link , file_prev = NULL ;
		while( file_temp != NULL )
		{
		    file_prev = file_temp ;
		    if( strcmp( file_temp->file_name , temp->file_name ) == 0 )
			break ;
		    file_temp = file_temp->file_link ;
		}

		// if filename not exited
		if( file_temp == NULL )
		{
		    new_file = malloc( sizeof( File_node ) );
		    new_file->file_name = temp->file_name ;
		    new_file->word_count = 1 ;
		    new_file->file_link = NULL ;
		    file_prev->file_link = new_file ;    

		    main_temp->file_count++ ;
		} // if filename existed
		else
		    file_temp->word_count++ ;
	    }
	}
	free_temp = temp ;
	temp  = temp->link ;
	free( free_temp );

    }
    fclose( fptr );
    printf("----Database Successfully created------\n");
} 







