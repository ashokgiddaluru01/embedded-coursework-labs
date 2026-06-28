/*
Name : Ashok
Date : 4-8-24 
Description : To implement the minishell 
Sample input : echo $?
Sample output : 0
 */

#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "main.h"

void echo( )
{
    char * str_dup = strtok( input_string , " \t" ) ;
    str_dup = strtok( NULL , " \t" );

    // have to collect the status of echo funtion 

    if( str_dup == NULL )
	printf("\n"); // if nothing after echo printf newline
    else if( strcmp( str_dup , "$$" ) == 0 )    
	printf("%d\n",getpid());	// print the minishell id
    else if( strcmp( str_dup , "$?" ) == 0 )
	printf("%hhu\n",status);		// print last excuted process id
    else if( strcmp( str_dup , "$SHELL" ) == 0 )
	printf("%s\n",getenv("SHELL"));		// print the shell name
    else 
    {
	if( str_dup[0] != '$' )			// print any plain text given 
	    printf("%s\n",str_dup);
    }
    str_dup = strtok( NULL , " \t" );
    while( str_dup != NULL )
    {
	if( str_dup[0] != '$' )		// print untill end of the string if any plain text given  
	    printf("%s\n",str_dup);	
	str_dup = strtok( NULL , " \t" );
    }
    status = 0 ;
}
