/*
Name : Ashok
Date : 4-8-24 
Description : To implement the minishell 
Sample input : echo $?
Sample output : 0
 */

#include <stdio.h>
#include "main.h" 

Node * run_head = NULL ;
int insert_at_last( void )
{
    Node * new = malloc( sizeof( Node ) );    
    if( new == NULL )
	return -1 ;

    // updating the pid and input string to the node
    new->pid = child_pid ;
    strcpy( new->str , input_string ) ;
    new->link = NULL ; 

    int i = 1 ; 
    // linking/inserting the node
    if( head == NULL )
    {
	head = new ;
    }
    else 
    {
	i = 2 ;
	Node * temp = head;
	while( temp->link != NULL )
	{
	    i++ ;
	    temp = temp->link ;
	}

	temp->link = new ;
    }
	printf("[%d] Stopped		%s\n",i,input_string);
    return 0 ;
}

int delete_at_last( Node * temp_node)
{
    // if no node is present 
    if( head == NULL )
	return -1 ;

    int temp_pid ;
    int i = 1 ;
    // deleting the last node
    if( head->link == NULL )
    {
	temp_node->pid = head->pid ;
	strcpy( temp_node->str , head->str ) ;
	free( head );
	head = NULL ;
    }
    else
    {
	i = 2 ;
	Node * temp = head->link , *prev = head ;
	while( temp->link != NULL )
	{
	    i++ ;
	    prev = temp ;
	    temp = temp->link ;
	}

	temp_node->pid = temp->pid ;
	strcpy( temp_node->str , temp->str ) ;

	free( temp );
	prev->link = NULL ;
    }
	//	printf("[%d] Stopped		",i);

    return 0 ; 
}

void print_list()
{
    Node * temp = head ;
    int i = 1 ;
    while( temp != NULL )
    {
	printf("[%d]	stopped		%s\n",i++,temp->str);
	temp = temp->link ;
    }

    temp = run_head ;

//    printf("print %s\n",run_head->str);
    while( temp != NULL )
    {
	printf("[%d]	running		%s\n",i++,temp->str);
	temp = temp->link ;
    }

}

void insert_to_running( Node run_temp )
{
    Node * new = malloc( sizeof( Node ) );    
    if( new == NULL )
	return ;

    // updating the pid and input string to the node
    new->pid =  run_temp.pid ;
    strcpy( new->str , run_temp.str ) ;
    new->link = NULL ; 


    int i = 1 ; 
    // linking/inserting the node
    if( run_head == NULL )
    {
	run_head = new ;
    }
    else 
    {
	i = 2 ;
	Node * temp = run_head;
	while( temp->link != NULL )
	{
	    i++ ;
	    temp = temp->link ;
	}

	temp->link = new ;
    }
 //   printf("insert = %s\n",run_head->str);
    return ;
}


void delete_run_terminate( int pid )
{

    if( run_head == NULL )
	return ;

    Node * temp = run_head ;
    Node * prev = NULL ;


    while( temp != NULL )
    {

	if( temp->pid == pid )
	    break ;

	prev = temp ;

	temp = temp->link ;
    }

    if( temp == NULL )
	return  ;


    if( prev == NULL )
    {
	run_head = temp->link  ;
	free( temp );
    }
    else
    {
	prev->link = temp->link ;
	free( temp ) ;
    }

}





