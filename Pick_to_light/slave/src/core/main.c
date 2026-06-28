/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <xc.h>
#include "main.h"

unsigned char ssd[MAX_SSD_CNT] ;
unsigned char nid[MAX_SSD_CNT] = { NID_ZERO , NID_ONE , NID_TWO , NID_THREE } ;
unsigned char ust[MAX_SSD_CNT] = { UST_ZERO , UST_ONE , UST_TWO , UST_THREE } ;
unsigned char digit[10] = {ZERO, ONE,TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};
unsigned char count[4] ;
unsigned char mode ;
unsigned char mode2 ;
unsigned char field ;
unsigned char can_flag ;
void init_config()
{
    init_external_interupt();
    init_ssd_control();
    init_digital_keypad();
    init_can();
    GIE = 1 ; 
    PEIE = 1 ;    
    TRISB7 = 0 ;
    RC7 = 0 ;
}
unsigned char key ;
int main()
{
    init_config();
    while( 1 )
    {

	key = read_digital_keypad( LEVEL) ;	
//	key = read_digital_keypad( STATE_CHANGE ) ;	
	if(  can_receive() )
	{
	    mode2 = 0 ; 
	    can_flag = 1 ;
	    RB7 = !RB7 ;
	}

	if( ssd_detected )
	{	
	    if( mode == 0 )
		display_option( ) ;
	    else if( mode == 1 )
		edit_value( );

	    display( ) ;
	}
	else if( can_flag  )
	{
	    display();
	    if( mode2 == 0 ) 
		check_nid() ;
	    else if( mode2 == 1 )
		check_edit_value() ;
	}
	else
	{
	    mode2 = 0 ;
	    mode = 0 ; 
	    catagery = 0 ; 
	    field = 3 ; 
	    SSD_CNT_PORT = SSD_CNT_PORT & 0xF0;
	}
    }
}

