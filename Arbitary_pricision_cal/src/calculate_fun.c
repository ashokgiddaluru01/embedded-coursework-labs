/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <stdio.h>
#include "header.h"


void calculate_fun( char op ,  Cal_oprds cal1 )
{
    Sum * s1 = NULL ; 
    switch( op )
    {
	case '+' :
	    {
		printf("choosed addition\n");
		// calculation part 
		if( cal1.op_status == fp_sp || cal1.op_status == fm_sm  )
		{
		    if( cal1.op_value == first_big || cal1.op_value == both_equal )
			add( cal1.tail1 , cal1.tail2 , &s1  );
		    else
			add( cal1.tail2 , cal1.tail1 , &s1 );
		}
		else
		{
		    if(  cal1.op_value == first_big || cal1.op_value == both_equal )
			sub( cal1.tail1 , cal1.tail2 , &s1 );
		    else
			sub( cal1.tail2 , cal1.tail1 , &s1 ); 
		}
		// sign assign
		printf("---Addition done----\nResult = ");
		if( cal1.op_status == fm_sm || (cal1.op_status == fm_sp && cal1.op_value == first_big ) || ( cal1.op_status == fp_sm &&  cal1.op_value == second_big ) )
		    putchar( '-' );

		print_res( s1 );
	    }
	    break ;
	case '-' :
	    {
		printf("choosed subtraction\n");
		// calculation part 
		if( cal1.op_status == fp_sp || cal1.op_status == fm_sm )
		{
		    if( cal1.op_value == both_equal )
		    {
			printf("---Subtraction done----\nResult = 0\n");
			return ;
		    }

		    if(  cal1.op_value == first_big )
			sub( cal1.tail1 , cal1.tail2 , &s1 );
		    else
			sub( cal1.tail2 , cal1.tail1 , &s1 ); 
		}
		else
		{
		    if( cal1.op_value == first_big || cal1.op_value == both_equal )
			add( cal1.tail1 , cal1.tail2 , &s1 );
		    else
			add( cal1.tail2 , cal1.tail1 , &s1 ); 
		}

		// tagging sign 

		printf("---Subtraction done----\nResult = ");
		if( ( ( cal1.op_status == fm_sm || cal1.op_status == fp_sp ) && cal1.op_value == first_big ) || cal1.op_status == fm_sp )
		    putchar( '-' );

		print_res( s1 );

	    }
	    break ;
	case 'x' :
	    	    {
		printf("choosed subtraction\n");
		// calculation part 
		}
	    break ;
	case '/' :
	    //	    divi( cal1 );
	    break ;
    }
} 


void print_res( Sum * head )
{
    while( head != NULL )
    {
	printf("%hhd",head->data);
	head = head->link ;
    }
    putchar( '\n');

}

