/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include "header.h" 
void printf_operand_f( Node * head );
void printf_operand_r( Node * tail );

int main( int argc , char * argv[] )
{
    if( argc != 4 )
    {
	printf("Enter the valid number of arguments\n");
	return 0 ;
    }

    //  check_valid_operator

    if( strlen( argv[2] ) != 1  || !( argv[2][0] == '+' || argv[2][0] == '-' || argv[2][0] == 'x' || argv[2][0] == '/' ) )
    {
	printf("Invalid operator\n") ;
	return 0 ; 
    }

    // check the operands are valid or not

    if( check_operands( argv[1] ) == e_failure || check_operands( argv[3] ) == e_failure )
    {
	printf("invalid operands for calculation\n");	
	return 0 ;
    }	


    // create a structure variable to store operands values
    Cal_oprds cal1 ;

    // create first operand linked list 
    create_op_list( argv[1] , &cal1.head1 , &cal1.tail1 , &cal1.len1) ;
    printf("created list1\n");

    //     printf_operand( cal1.head1 );
    printf_operand_f( cal1.head1 ) ;
  //  	printf_operand_r( cal1.tail1 ) ;

    // create second operand linked list 
    create_op_list( argv[3] , &cal1.head2 , &cal1.tail2 , &cal1.len2 ) ;
    printf("created list2\n");

    //   printf_operand( cal1.head2 );
    printf_operand_f( cal1.head2 ) ;
    //	printf_operand_r( cal1.tail2 ) ;


    op_flags_update( argv , &cal1 );


    //calculator function
    calculate_fun( argv[2][0] , cal1 );

    return 0 ; 
}

Status check_operands( char * op ) 
{
    int i = 0 ;
    char ch ;

    while( ( ch = op[i++]) != 0 )
    {
	if( i == 1 && ( ch == '+' || ch == '-' ) )
	    continue ;

	if( ch < 48 || ch > 57 )
	    break ;
    }

    if( ch == 0 ) 
	return e_success ;
    else 
	return e_failure ;
}

void create_op_list( char * op  , Node ** head , Node ** tail , int * len )
{
    int i = 0 ;
    int count = 0 ;
    char ch ;
    *head = *tail = NULL ;

    if( ( ch = op[i] ) == '+' || ch == '-' )
	i++ ; 

    while( ( ch = op[i++] ) == '0' );
    if( ch == 0 ) 
    {
	*head = *tail = malloc( sizeof( Node ) );
	(*head)->data = 0 ; 	
	*len = 1 ;
	return ; 
    }


    Node * new , * temp ;  
    new = malloc( sizeof( Node ) );
    new->data = ch - 48 ;
    new->prev = new->next = NULL ;
    temp = *head = new ;
    count++ ;

    while( ( ch = op[i++] ) != 0 )
    {
	new = malloc( sizeof( Node ) );
	new->data = ch - 48 ;	
	temp->next = new ;  
	new->prev = temp ;
	new->next = NULL ;
	temp = new ;
	count++ ;
    }

    *len = count ;

    *tail = new ;
}

void op_flags_update( char **argv , Cal_oprds * cal1 )
{
    if( argv[1][0] != '-' && argv[3][0] != '-' )
    {
	cal1->op_status = fp_sp ;
    }
    else if( argv[1][0] != '-' && argv[3][0] == '-' )
    {
	cal1->op_status = fp_sm ;
    }
    else if( argv[1][0] == '-' && argv[3][0] != '-' )
    {
	cal1->op_status = fm_sp ;
    }
    else if( argv[1][0] == '-' && argv[3][0] == '-' )
    {
	cal1->op_status = fm_sm ;
    }


    if( cal1->len1 > cal1->len2 )
	cal1->op_value = first_big ;
    else if( cal1->len1 < cal1->len2 )
	cal1->op_value = second_big ;
    else 
    {
	Node * op1 = cal1->head1 , * op2 = cal1->head2 ; 
	int temp_flag = 0 ;

	while( op1 != NULL )
	{
	    if( op1->data > op2->data )
	    {
		temp_flag = 1  ;
		break ;
	    }
	    else if ( op1->data < op2->data )
	    {
		temp_flag = 2 ;
		break ;
	    }

	    op1 = op1->next ;
	    op2 = op2->next ;
	}

	if( temp_flag == 1 )
	    cal1->op_value = first_big ;
	else if ( temp_flag == 2 )
	    cal1->op_value = second_big ;
	else 
	    cal1->op_value = both_equal ;
    }
}

//

void printf_operand_f( Node * head )
{
    printf("op list -> ");
    while( head != NULL )
    {
	printf("%hhd",head->data);
	head = head->next ;
    }
    printf("--\n");
}

void printf_operand_r( Node * tail )
{
    printf("op list -> ");
    while( tail != NULL )
    {
	printf("%hhd",tail->data);
	tail = tail->prev ;
    }
    printf("--\n");
}




