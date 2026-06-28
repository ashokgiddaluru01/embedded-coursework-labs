/*
Name : Ashok
Date : 4-8-24 
Description : To implement the minishell 
Sample input : echo $?
Sample output : 0
 */



#include <stdlib.h>
#include <string.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include "main.h"

//head for linked list which we holding the paused process
Node * head ;

int child_pid = 1;   // to hold the child pid 
int status ;    // to hold exit status of the child

char input_string[100] ;	// to store input from user 
char prompt[100] = "minishell$" ; // to store prompt to user 


void delete_run_terminate( int pid );

void signal_handler( int signum )
{
    if( signum == SIGINT )	// if it is sigint signal
    {
	if( kill( child_pid , SIGINT ) == -1 )   // if there is no child process in active
	{
	    printf("\n%s",prompt);
	    //	    printf("\n");
	    fflush( stdout );
	    __fpurge( stdin );
	    //  memset( input_string , 0 , sizeof( input_string ));
	}
    }
    else if( signum = SIGTSTP )	// if it is sigtstp signal 
    {
	if( kill( child_pid , SIGTSTP ) == 0 )	// if there is child process in active
	{
	    insert_at_last( ); 
	    child_pid = 1 ; 
	}
	else
	{
	    printf("\n%s",prompt);
	    fflush( stdout );
	    __fpurge( stdin );
	}
	//memset( input_string , 0 , sizeof( input_string ));
    }
}

void signal_handler2( int signum, siginfo_t * info , void * arg  )
{
    if( signum == SIGCHLD )
    {
	 delete_run_terminate( info->si_pid );
    }	


}


int main()
{
    /*
       child_pid = fork() ;		//          ????? why it not working when i give signal at first time when program start //
       if( child_pid <= 0 )
       {
       return -1 ;
       }
     */
    ////////// 		add gneome terminal open  

    system("clear");	// to clear the process before it start ;
    scan_input( prompt ); 
}

void scan_input( char * prompt )
{
    char * str ;
    char * cmd ;
    int cmd_type ;
    signal( SIGINT , signal_handler ) ;	// set sigint signal work to signal handler defined work
    signal( SIGTSTP , signal_handler ) ; // set sigtstp signal work to signal handler defined work


    struct sigaction new_act ;
    memset( &new_act , 0 , sizeof( new_act ) );

    new_act.sa_sigaction = signal_handler2 ;
    new_act.sa_flags = SA_RESTART | SA_SIGINFO | SA_NOCLDWAIT ;  
    sigaction( SIGCHLD , &new_act , NULL );
    int scan_ret = 1 ;
 //   signal( SIGCHLD  , SIG_IGN );


    while(1) 
    {
	if( scan_ret != -1 )
	printf("%s",prompt);

	scan_ret = scanf("%[^\n]",input_string);	
	__fpurge(stdin);

	// if it is PS1 command or not
	if( input_string[3] == '=' && input_string[4] != ' ' )
	{
	    input_string[3] = 0 ;
	    if( strcmp(input_string , "PS1" ) == 0 )
	    {
		str = strtok( input_string+4 , " \n\t" ) ;
		strcpy( prompt , str ); 
		memset( input_string , 0 , 100 );
		continue ;
	    }	
	    else
		input_string[3] = '=' ;
	}

	/*
	   else if( strcmp( input_string , "exit" ) == 0 )
	   {
	   exit(0) ;
	   }
	 */

	// get first word from the user input
	cmd =  get_command( ) ;
	//	printf("cmd = %s\n",cmd);
	if( cmd != NULL )
	{
	    // check the command type
	    cmd_type = check_command_type( cmd ) ;
	    //	    printf("cmd_type = %d\n",cmd_type);
	    if (  cmd_type == BUILTIN ) 	
	    {
		execute_internal_commands( ) ; 
	    }
	    else if( cmd_type == EXTERNAL )
	    {

		//    signal( SIGCONT , SIG_DFL );

		strcpy( cmd , input_string );
		//child		printf("before\n");
		child_pid = fork() ;
		if( child_pid > 0 )
		{
		    waitpid( child_pid , &status , WUNTRACED );
		    //    printf("okok\n");
		}
		else if ( child_pid == 0 )
		{
		    signal( SIGINT , SIG_DFL );
		    signal( SIGTSTP , SIG_DFL );
		    execute_external_commands( cmd ) ;
		    exit( status ) ; 
		}
		else
		{
		    perror("fork");
		    return ; 
		}
		//parent	printf("after\n");
	    }
	    else
	    {
		printf("command not found\n");
	    }
	    free( cmd );  // free the memory which created to extract the first word from user input
	    memset( input_string , 0 , 100 );
	} 


	/*
	   else if( strcmp( input_string , "./a.out" ) == 0 )
	   {
	   printf("ok\n");
	   char * argv[] = { "--" , "~/ashok/23034B/Linux_internal/Project/Minishell_project1/a.out" , (char*)NULL  };
	   execv( "gnome-terminal" , argv );
	   }
	 */
    }
} 




