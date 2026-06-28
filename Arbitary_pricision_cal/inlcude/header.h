#ifndef HEADER_H
#define HEADER_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define success 0 
#define failure 1
typedef enum _Status
{
    e_success = 0 ,
    e_failure = 1 ,
    fp_sp = 11 ,
    fp_sm = 12 ,
    fm_sp = 13 ,
    fm_sm = 14 ,
    first_big = 21,
    second_big = 22,
    both_equal = 23 
}Status;

typedef struct _node
{
    char data ;
    struct _node * prev ; 
    struct _node * next ; 
}Node;


typedef struct _sum
{
    char data ;
    struct _sum * link ;
}Sum ;

typedef struct calculate
{
    Node * head1 ;
    Node * tail1 ;
    Node * head2 ;
    Node * tail2 ;
    Status op_status ;
    int len1 ;
    int len2 ;
    Status op_value ;
}Cal_oprds ;

// to check operands or valid or not 
Status check_operands( char * op );

// to create operand values as a linked list 
void create_op_list( char * op , Node ** head , Node ** tail , int * len  );

// to update opertaror flags 
void op_flags_update( char ** argv , Cal_oprds * cal1 );

// to call calculation 
void calculate_fun( char op ,  Cal_oprds cal1 );  

// to add
void add( Node * op1 , Node * op2 , Sum **s1 );

// to sub
void sub( Node * op1 , Node * op2 , Sum **s1 );

// to mul
void mul( Node * op1 , Node * op2 , Sum **s1  );

Node * mul_add( Node * res1tail , Node * res2tail );

Sum * dl_sl( Node * res1tail );

// to div
void divi( Cal_oprds cal1 );

// to print
void print_res( Sum * head );


#endif


