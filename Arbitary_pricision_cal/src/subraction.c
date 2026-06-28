/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
*/

#include <stdio.h>
#include "header.h"
void sub( Node * op1 , Node * op2 , Sum ** s1  )
{
    Sum * head = NULL ;
    Sum * new ;

    Node * temp ;

    while( op1 != NULL )
    {      
	if( op2 == NULL )
	{
	    while( op1 != NULL )
	    {
		new = malloc( sizeof( Sum ) );
		new->data = op1->data ;
		new->link = head ;
		head = new ;
		op1 = op1->prev ;	
	    }
	    break ;
	}

	new = malloc( sizeof( Sum ) );

	// instead of carry flag , changing the next digit values as per borrowing work 
	if( op1->data < op2->data ) 
	{
	    temp = op1->prev ;
	    while( temp != NULL )
	    {
		if( temp->data == 0 )
		{
		    temp->data = 9 ;
		} 
		else 
		{
		    temp->data-- ;
		    break ;
		}

		temp = temp->prev ;
	    }
	    new->data = op1->data +10 - op2->data  ; 
	}
	else 
	{
	    new->data = op1->data - op2->data  ;
	}

	new->link = head ;
	head = new ;

	op1 = op1->prev ;
	op2 = op2->prev ;
    } 

    // reusing new 
    while( head->data == 0 )
    {
	new = head ;
	head = head->link ;
	free( new );
    } 
     *s1 = head ;


}
