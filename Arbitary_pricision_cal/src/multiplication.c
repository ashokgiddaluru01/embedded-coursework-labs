/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
*/

#include <stdio.h>
#include "header.h"

void mul( Node * op1 , Node * op2 , Sum ** s1  )
{
    Node * res1head = NULL  , * res1tail = NULL;
    Node * res2head = NULL , * res2tail = NULL ;
    Node * temp ;
    Node * new ;
    int count = 0 , i ;
    int num , carry ;

    int mul_carry ;

    while( op2 != NULL )
    {
	mul_carry = 0 ;
	i = 0  ;
	while( i < count )
	{
	    new = malloc( sizeof ( Node  ) ) ;
	    new->data = 0 ;

	    new->next = res2head ; 
	    new->prev = NULL ;

	    if( res2tail == NULL )
		res2tail = new ; 	      
	    else 
		res2head->prev = new ;

		res2head = new ;
	    i++ ;
	}
	temp = op1 ;

	while( temp != NULL )
	{
	    new = malloc( sizeof( Node ) ) ;
	    num = op2->data  *  temp->data  + mul_carry ;

	    new->data = num % 10  ;
	    mul_carry = num / 10 ;

	    new->next = res2head ; 
	    new->prev = NULL ;

	    if( res2tail == NULL )
		res2tail = new ; 	      
	    else 
		res2head->prev = new ;

		res2head = new ; 	      

	    temp = temp->prev ;
	}

	if( mul_carry != 0 )
	{
	    new = malloc( sizeof( Node ) ) ;
	    new->data = mul_carry ;

	    new->next = res2head ; 
	    new->prev = NULL ;
	    res2head->prev = new ;
	}  

	count++; 
	res1tail = mul_add( res1tail , res2tail );
	res2tail = res2head = NULL ;
	op2 = op2->prev ;

    } 

    Sum * res = dl_sl( res1tail ); 
}

Node * mul_add( Node * res1 , Node * res2 )
{
    int carry = 0  , num ;
    Node * res_head = NULL , *res_tail = NULL ;
    Node * free_temp , * new ;

    if( res1 == NULL ) 
	return res2 ;

    while( res2 != NULL )
    {
	new = malloc( sizeof( Node ) ) ;
	if( res1 != NULL )
	{
	    num = res1->data + res2->data + carry ;

	    free_temp = res1 ; // freeing nodes 
	    res1 = res1->prev ;
	    free ( free_temp ) ;
	}
	else 
	    num = res1->data + carry ;

	new->data = num % 10  ; 
	carry = num / 10 ; 
	new->prev = NULL ;
	    new->next = res_head ;

	if( res_head == NULL )
	    res_tail = new ;
	else
	    res_head->prev = new ;

	    res_head = new ;

	free_temp = res2 ; // freeing nodes 
	res2 = res2->prev ;
	free ( free_temp ) ;
    }

    if( carry != 0 )
    {
	new = malloc( sizeof( Node ) ) ;
	new->data = carry ;

	new->prev = NULL ;
	new->next = res_head ; 
	res_head->prev = new ;
	res_head = new ;
    }
    return res_tail ;

}

Sum * dl_sl( Node * res1tail )
{
    Sum * res = NULL ,* new ;
    Node * free_temp ;

    while( res1tail != NULL )
    {
	new = malloc( sizeof( Sum ) );
	new->data = res1tail->data ;

	new->link = res ;
	res = new ;

	free_temp = res1tail ;
	res1tail = res1tail->prev ;
	free( free_temp );
    }
    return res ;
}

