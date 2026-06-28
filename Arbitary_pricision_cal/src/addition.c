/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
*/

#include <stdio.h>
#include "header.h"

void add( Node * op1 , Node * op2 , Sum ** s1  )
{

    char carry = 0  ;
    Sum * sum_head  = NULL ;
    int num ;

    while( op1 != NULL )
    {

	Sum * new = malloc( sizeof( Sum ) ) ;

	if( op2 != NULL )
	{
	num = op1->data + op2->data + carry;
	op2 = op2->prev ;
	}
	else 
	num = op1->data + carry;

	new->data = num % 10 ;
	carry = num / 10  ;

	new->link = sum_head ;
	sum_head = new ;

	op1 = op1->prev ;
    }

    if( carry != 0 )
    {
	Sum * new = malloc( sizeof( Sum ) ) ;
	new->data = carry ;
	new->link = sum_head ;
	sum_head = new ;
	printf("okok\n");   //
    }

    *s1 = sum_head ;

}

