/*
Name : Ashok
Date : 4-8-24 
Description : To implement the minishell 
Sample input : echo $?
Sample output : 0
 */

#include <string.h>
#include <stdio.h>
#include "main.h"
#include "sys/types.h"
#include "sys/stat.h"
#include "fcntl.h"

int check_command_type( char * cmd )
{
    //builtin commands
    char *builtins[] = {"echo", "printf", "read", "cd", "pushd", "popd", "dirs", "let", "eval", "pwd" , "fg" , "bg" , "jobs" ,
	"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
	"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};
    int i = 0 ;

    // check id the first word belong to buildin command
    while( builtins[i] != NULL )
    {
	if( strcmp( cmd , builtins[i] ) == 0 )
	{
	    return BUILTIN ;  // if matched with internal command return internal
	}
	i++ ;
    }
    static int fd = 0 ;
    if( fd == 0 )
    {

	fd = open( "/home/issokay/ashok/23034B/Linux_internal/pre_project/Minishell_project1/external_commands.txt" , O_RDONLY );
    }

    char ch ;
    char buf[30] ;
    // to set fd position to starting 
    lseek( fd , 0 , SEEK_SET );
    // check id the first word belong to buildin command
    while( read( fd , &ch , 1 ) )
    {
	if( ch != '\n' )
	    buf[i++] = ch ;
	else
	{
	    buf[i] = 0 ;
	    if( strcmp( cmd , buf ) == 0 )
	    {
		return EXTERNAL ;  // if matched with external command return external
	    }
	    i = 0 ;
	}
    }	
    return NO_COMMAND ; //  if it is not internal and external command
}
