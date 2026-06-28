/*
Name : Ashok
Date : 4-8-24 
Description : To implement the minishell 
Sample input : echo $?
Sample output : 0
 */

//#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <wait.h> 
#include <string.h>
#include <stdio.h>
#include "main.h"

void execute_external_commands( char * input_string )
{

    child_pid = 1 ; 
    char * argv[20] = { NULL } ;
    argv[0] = strtok( input_string , " \t" ) ;
    int i = 0 , pipes = 0 , fd[2] , pos = 0 ;
    //convert the sting into sting array
    while( argv[i] != NULL )	// untill the token come as null
    {
	if( strcmp( argv[i] , "|" ) == 0 )
	{
	    argv[i] = NULL ;
	    pipes++ ; 
	}
	argv[++i] = strtok( NULL , " \t" ); //taking token
    }	
    //  printf("pipes = %d\n",pipes);

    if( pipes == 0 ) 
    {
	    execvp( argv[pos] , argv+pos );
	    printf("Invalid command\n");
	    exit( 255 ); 
    }


    while( pipes >= 0 )
    {
	if(  pipe( fd ) == -1 ) 
	{
	    perror("pipe");
	    exit ( 255 ) ;
	}
	child_pid = fork() ;

	if( child_pid > 0 )
	{
	    waitpid( child_pid , &status , WUNTRACED );
	    close( fd[1] );
	    dup2( fd[0] , 0 ) ;
	    close( fd[0] );

	}
	else if( child_pid == 0 )
	{

	    close( fd[0] );
	    if( pipes > 0 ) 
		dup2( fd[1] , 1 );
	    execvp( argv[pos] , argv+pos );
	    printf("Invalid command\n");
	    exit( 255 ); 
	}
	else 
	{
	    perror("fork");
	    exit ( 255 ) ;
	}

	if( status > 0 ) 
	    exit( status );
	while( argv[pos++] != NULL );

	pipes-- ;
    }   
    exit ( status ) ;


#if 0 
    // if single command 
    if( pipes == 0 )
    {
	child_pid = fork() ;
	if( child_pid > 0 )
	{
	    // wait untill child finish termination or stop and collect return status
	    waitpid( child_pid , &status , WUNTRACED );
	}
	else if( child_pid == 0 )
	{
	    execvp( argv[0] , argv ) ;
	}
	else
	{
	    perror("fork");
	    return ;
	}
    }
    else
    {
	// if one or multi pipes present 
	pipes++ ;
	int fd[pipes][2] , i = 0 , pos = 0 ;
	/*
	   if( pipe( fd[i++] ) == -1 )
	   {
	   perror( "pipe" );
	   return ;
	   }
	 */
	i++ ;
	// create a dummpy fd value to fd[0] to continue the logic in loop
	fd[0][0] = dup( 0 ) ;
	fd[0][1] = dup( 1 ) ;
	//printf("1\n");
	while( pipes > i )
	{
	    // create pipe for every time a child create for this child to next child data communication
	    if( pipe( fd[i] ) == -1 )
	    {
		perror( "pipe" );
		return ;
	    }

	    child_pid = fork() ;

	    if( child_pid > 0 )
	    {
		// close the pipe which created for past child to present child
		close( fd[i-1][0] );
		close( fd[i-1][1] );
		// wait untill child finish termination or stop and collect return status
		waitpid( child_pid , &status , WUNTRACED );
	    }
	    else if( child_pid == 0 )
	    {
		//close previous child pipe write open
		close( fd[i-1][1] ) ; 
		//close present child pipe read open
		close( fd[i][0] ) ;
		//change read end of the previously created pipe read end to stdin fd 
		dup2( fd[i-1][0] , 0 );
		//change write end of the previously created pipe write end to stdout fd 
		dup2( fd[i][1] , 1 );
		execvp( argv[pos] , argv+pos) ;
		printf("Invalid commands\n");
	    } 
	    else
	    {
		perror("fork");
		return ;
	    }
	    if( status != 0 )
	    {
		close( fd[i][0] );
		close( fd[i][1] );
		return ;
	    }
	    while( argv[pos++] != NULL ); 	//incrementing to untill the next comman arguments start , so that can pass to execvp
	    i++;
	    //printf("2\n");
	}
	child_pid = fork() ;

	if( child_pid > 0 )
	{
	    // close the pipe which created for past child to present child
	    close( fd[i-1][0] );
	    close( fd[i-1][1] );
	    // wait untill child finish termination or stop and collect return status
	    waitpid( child_pid , &status , WUNTRACED );
	}
	else if( child_pid == 0 )
	{
	    //close previous child pipe write open
	    close( fd[i-1][1] ) ;
	    //change read end of the previously created pipe read end to stdin fd 
	    dup2( fd[i-1][0] , 0 );
	    execvp( argv[pos] , argv+pos) ;
	    printf("Invalid commands\n");
	    exit( 255 );
	} 
	else
	{
	    perror("fork");
	    return ;
	}
	if( status != 0 )
	{
	    close( fd[i-1][0] );
	    close( fd[i-1][1] );
	    return ;
	}

	//	printf("3\n");
    }
#endif
}







