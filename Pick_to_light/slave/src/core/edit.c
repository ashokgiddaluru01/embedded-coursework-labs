/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <xc.h>
#include "main.h"

void edit_value( )
{
    if( key == SWITCH2 || key == SWITCH2 + 10 )
    {
	ssd[field] = ssd[field] & 0xef ;
	field = (field+3) % 4 ;
	ssd[field] = ssd[field] | 0x10 ;
    }
    else if( key == SWITCH1 || key == SWITCH1 + 10) 
    {
	count[field] = ++count[field] % 10 ;
	ssd[field] = digit[count[field]] ;
	ssd[field] = ssd[field] | 0x10 ;
    }
    else if( key == SWITCH3 )
    {
	for( int i = 0 ; i < 4 ; i++ )
	{
	    write_internal_eeprom( catagery*4 + i  , count[i] ) ;
	}

	if( catagery == 1 )
	{
	    can_transmit();
	}

	mode = 0 ; 
	catagery = 0 ; 
	field = 0 ; 

	ssd_detected = 0 ;
    }

}



