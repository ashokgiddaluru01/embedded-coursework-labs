/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "header.h"

#if 1 
void display_fun( Main_node * arr[] )
{
    printf("%-10s %-30s %-10s %-20s %-10s\n","[index]","word","file_count","File_name","word_count");
    printf("---------------------------------------------------------------------------------\n");
    File_node * file_temp ;
    Main_node * word_temp ;
    for( int i = 0 ; i < 27 ; i++ )
    {
	if( arr[i] == NULL )
	    continue ;

	word_temp = arr[i] ;
	while( word_temp != NULL )
	{
	    printf("%-10d ",i);
	    printf("%-30s %-10d ",word_temp->word,word_temp->file_count);

	    file_temp = word_temp->file_link ;
	    // if word is present in multiple files, print all files under one by by one in a formate
	    while( file_temp != NULL )
	    {
		printf("%-20s %-10d\n",file_temp->file_name,file_temp->word_count);
		file_temp = file_temp->file_link ;

		if( file_temp != NULL )
		    printf("%-53c",' ');		
	    }
	    word_temp = word_temp->main_link ;
	    putchar( '\n' );
	}
    }
    printf("---------------------------------------------------------------------------------\n");
}
#else
void display_fun( Main_node * arr[] )
{
    printf("[index] \t\t[word]\tfile_count files/s File: File_name word_count\n");
    printf("---------------------------------------------------------------------------------\n");
    File_node * file_temp ;
    Main_node * word_temp ;
    for( int i = 0 ; i < 27 ; i++ )
    {
	if( arr[i] == NULL )
	    continue ;

	word_temp = arr[i] ;
	while( word_temp != NULL )
	{
	    printf("[%d]\t",i);
	    printf("[ %20s ] %d file/s: ",word_temp->word,word_temp->file_count);

	    file_temp = word_temp->file_link ;
	    while( file_temp != NULL )
	    {
		printf("File : %s %d ",file_temp->file_name,file_temp->word_count);
		file_temp = file_temp->file_link ;
	    }
	    putchar( '\n' );
	    word_temp = word_temp->main_link ;
	}
    }
    printf("---------------------------------------------------------------------------------\n");
}
#endif
