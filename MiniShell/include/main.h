/*
Name : Ashok
Date : 4-8-24 
Description : To implement the minishell 
Sample input : echo $?
Sample output : 0
 */

#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
 

#define BUILTIN		1
#define EXTERNAL	2
#define NO_COMMAND  3

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

// structure for linked list for string paused process
typedef struct _Node
{
    int pid ;
    char str[100] ;
    struct _Node * link ;
}Node ;

extern Node * head ;  // head for linked list using to store paused process details
extern char input_string[100] ; //  to store the user input

extern int status ;	// to hold exit status of the child
extern int child_pid ; // to hold the child pid 

int insert_at_last( void );   // to insert the paused process
int delete_at_last( Node * temp_node ); // to delete the resumed process
void print_list( void ); 	// to list the paused process
void scan_input(char *prompt ); // to get input/commands from user
char *get_command( );  // to get first command 

//void copy_change(char *prompt ); 

int check_command_type(char *command); 	// to check the command type 
void echo( );   // if the command is echo , check what to echo 
void execute_internal_commands( ); 	// to execute internal commands 
void execute_external_commands( char * input_cmd); 	// to execute external commands
void signal_handler(int sig_num);	// to handle signal
//void extract_external_commands(char **external_commands);

#endif
