/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "header.h"

void search_fun( Main_node * arr[] )
{
    char buf[40] ;
    int key ;
    printf("Enter the word : ");
    scanf("%s",buf); 

    // checking for key
    char  ch  = buf[0] ;
    if( ch >= 'a' && ch <= 'z' )
	key = ch % 'a' ;
    else if ( ch >= 'A' && ch <= 'Z' )
	key = ch % 'A' ;
    else 
	key = 26 ; 

    // check word existed or not
    Main_node * word_temp = arr[key] ; 
    while( word_temp != NULL )
    {
	if( strcmp( word_temp->word , buf ) == 0 )
	    break ;
	word_temp = word_temp->main_link ;
    }
    // if not existed
    if( word_temp == NULL )
    {
	printf("----Word not found in database----\n");
	return ;
    }
    /*
       printf("--------------------------------------------------------\n");
       printf("[%d]\t",key);
       printf("[ %s ] %d file/s: ",word_temp->word,word_temp->file_count);

       File_node * file_temp = word_temp->file_link ;
       while( file_temp != NULL )
       {
       printf("File : %s %d ",file_temp->file_name,file_temp->word_count);
       file_temp = file_temp->file_link ;
       }
       putchar( '\n' );
       printf("--------------------------------------------------------\n");
     */


    // if existed print that word information
    printf("--------------------------------------------------------\n");
    printf("word %s is present in %d file/s\n",word_temp->word,word_temp->file_count);

    File_node * file_temp = word_temp->file_link ;
    while( file_temp != NULL )
    {
	printf("In file : %s %d time/s\n",file_temp->file_name,file_temp->word_count);
	file_temp = file_temp->file_link ;
    }
    printf("--------------------------------------------------------\n");



}








