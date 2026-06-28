/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */
///////////////////
// sudo minicom -owD /dev/ttyUSB0 
//////////////////
#include <xc.h>
#include "uart.h"
#include "clcd.h"
#include "can.h" 
unsigned char can_payload[13] ;
unsigned char data_recived[9] ;
unsigned char ch;
int index = -1 ;
void init_config()
{
    init_uart() ;
    init_can();
    init_clcd();
    PEIE = 1 ;
    GIE = 1 ;
}


void set_array( int part )
{
    index-- ;
    if( part == 1 )
    {
	int i ;
	for( i = 0 ; i <= index ; i++ )
	    data_recived[3-i] = data_recived[index-i] ;
	for( i = 0 ; i <  3-index ; i++ )
	    data_recived[i] = '0' ; 
    }
    else if( part == 2 )
    {
	int i ;
	for( i = 0 ; i <= index-4 ; i++ )
	    data_recived[7-i] = data_recived[index-i] ;
	for( i = 0 ; i < 7-index ; i++ )
	    data_recived[4+i] = '0' ; 
    }

    index = -1 ;

}

int main()
{
    init_config() ;
    init_clcd();
    int x = 0 ; 

    while(1)
    {
	if( RXB0FUL )
	{
	    can_receive();	
	    int index2 = 5 ;
	    //	clcd_print(" data recieved " , LINE1(0) );

	    puts( "\n\rdata n-id :-" );
	    while( index2 != 13 )
	    {
		putch( can_payload[index2] ) ;
		if( index2 == 8 )
		{
		   //  puts("\n\r");
		    puts( "_u-st:-" ) ;
		} 
		//	puts("\n\r");
		//	    clcd_putch( can_payload[i] , LINE2(i) );
		index2++ ;
	    }
	    puts("\n\r");

	    //	for( unsigned long int wait = 5000000 ; wait-- ; );
	    //	clcd_print( "                 " , LINE1(0));
	    //  clcd_print( "                 " , LINE2(0));
	    index = -1	;
	    x = 0 ; 
	}	
	else
	{
	    //	    puts("Enter the n_id( max 4 characters ) :- ");	
	    if( x == 0 )
	    {
		if( index == -1 )
		{
		    puts("Enter the n_id( max 4 characters ) :- ");	
		    index++ ;
		}

		if (ch != '\0')
		{
		   putch( ch );
		    if( ch == 13 )
		    {
			set_array( 1 ) ;	
			puts( "\n\r");
			x = 1 ;
		    }
		    else if( index < 4 )			
		    {
			data_recived[index++] = ch ;
		    }

		    ch = '\0';
		}
	    }
	    else if( x == 1 )
	    {
		if( index == -1 )
		{
		    puts("Enter the u_st( max 4 characters ) :- ");	
		    index = 4 ;
		}

		if (ch != '\0')
		{
		    putch( ch );
		    if( ch == 13 )
		    {
			set_array( 2 ) ;	
		//	index = -1 ;
			clcd_print( data_recived , LINE1(0));
			can_transmit() ;
			puts( "\n\r");
			clcd_print( data_recived , LINE2(0));
			x = 0 ;
		    }
		    else if( index < 8 )
			data_recived[index++] = ch ;

		    ch = '\0';
		}
	    }
	}
    }
}
