/*
Name : Ashok
Date : 4-8-24 
Description : To implement the minishell 
Sample input : echo $?
Sample output : 0
 */

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "main.h"

char * get_command( )
{
    char * str_main = malloc(strlen(input_string) + 1);		// to get address from heap
    strcpy( str_main , input_string );				// copy the used inputstring to the buffer
// extract the first word and keep first word address to another pointer , if we use the same head address stored pointer 
   // if the first word is not started from zero index postion then str_main will loss its base address , so using another pointer
    char * str_dup = strtok( str_main , " \t" );		

    if( str_dup == NULL )
    {
	free( str_main ); // if no words in sting free the created memory
	return NULL ;
    }
    else 
    {
	// when we passing the first word address it may not be the bass adrres 
    // so we copy the first word to base address location  
	strcpy( str_main , str_dup );
    }

    return str_main ; // we returning the first word and base address , and we deallocate this memory there
} 
