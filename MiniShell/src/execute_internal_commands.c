/*
Name : Ashok
Date : 4-8-24 
Description : To implement the minishell 
Sample input : echo $?
Sample output : 0
 */

#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "main.h"


void insert_to_running( Node run_temp );
void execute_internal_commands( )
{
    char * str_main = malloc( strlen( input_string ) + 1 );
    strcpy( str_main , input_string );
    char * str_dup = strtok( str_main , " \t" );
    //  strcpy( str_main , str_dup );

    if( strcmp( str_dup , "exit" ) == 0 )	// if it is exit then exit from the minishell
    {
	exit(0) ;
    }
    else if( strcmp(str_dup , "cd") == 0 )
    {
	str_dup = strtok( NULL , " \t" );
	if( str_dup == NULL )
	{
	 //   printf("NULL\n");
	    status = chdir( "/home/issokay" );	
	}	    // if nothing given after cd , then change directory to home 
	else
	{
	//	printf("%s\n",str_dup);
	    if( strtok( NULL , " \t" ) != NULL )
	    {
		printf("too many arguments\n");			// if any extra arguments error 
	    }	
	    else
	    {
		if( ( status = chdir( str_dup )) == -1 ) // if the chdir fails then the path is invalid , print error
		    printf("No such directory\n");
	    }
	}
    }
    else if( strcmp( str_dup , "pwd" ) == 0 )
    {
	char buf[100] ;
	if( getcwd( buf , sizeof( buf ) ) == NULL )		// get present working directory 
	    status = -1 ;
	else 
	{
	    status = 0 ; 
	    printf("%s\n",buf);	// print present working directory
	}
    }
    else if( strcmp( str_dup , "echo" ) == 0 )	
    {
	strcpy( str_main , input_string ) ;	
	echo( str_main ); 	// if the command is echo then check for what need to print
    }
    else if( strcmp( str_dup , "fg" ) == 0 )		// if any pending process is there , then continue the last child in foreground
    {
	Node temp_node ;

	if( delete_at_last( &temp_node ) == -1 ) 
	    printf("No paused process are there\n");
	else
	{
	    printf("%s\n",temp_node.str);
	    strcpy( input_string , temp_node.str );
	    kill( temp_node.pid , SIGCONT );
	    child_pid = waitpid( temp_node.pid , &status , WUNTRACED ); 	// wait untill that resumed child process finish

	}
    }
    else if( strcmp( str_dup , "bg" ) == 0 )
    {
	Node temp_node ;

	if( delete_at_last( &temp_node ) == -1 ) 
	    printf("No paused process are there\n");
	else
	{
	    printf("%s &\n",temp_node.str);
	    kill( temp_node.pid , SIGCONT );	// if any pending process is there , then continue the last child in background
	    insert_to_running( temp_node ) ;
	}
    }
    else if( strcmp( str_dup , "jobs" ) == 0 )
    {
	print_list() ; 	// jobs in paused state
    }

    free( str_main );
}
