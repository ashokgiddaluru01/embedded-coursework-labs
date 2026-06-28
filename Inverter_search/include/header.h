#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _file_node
{
    char * file_name ;
    int word_count ;
    struct _file_node * file_link ; 
}File_node ;

typedef struct _main_node
{
    char * word ;
    int file_count ;
    struct _main_node * main_link ;
    File_node * file_link ;
}Main_node ;

typedef struct _argv_list
{
    char * file_name ;
    struct _argv_list * link ;
}List_node ;

void create_argv_list( List_node ** argv_head , char * argv[] );
void create_fun( Main_node * arr[] , List_node ** head );
void display_fun( Main_node * arr[] );
void search_fun( Main_node * arr[] );
void update_fun( Main_node * arr[] , List_node **argv_head );
void save_fun( Main_node * arr[] );



#endif
