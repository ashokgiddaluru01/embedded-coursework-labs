/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <xc.h>
#include "main.h"

void check_edit_value()
{
    if( key == SWITCH1 ) 
    {
	if( count[3]-- == 0 )
	{
	    count[3] = 9 ;
	    if( count[2]-- == 0 )
	    {
		count[2] = 9 ;
		if( count[1]-- == 0 )
		{
		    count[1] = 9 ;
		    if( count[0]-- == 0 )
		    {
			count[0] = 9 ;
		    }
		}
	    }
	}
	for( int i = 0 ; i < 4 ; i++ )
	    ssd[i] = digit[count[i]] ;
    }
    else if( key == SWITCH2 )
    {
	if( count[3]++ == 9 )
	{
	    count[3] = 0 ;
	    if( count[2]++ == 9 )
	    {
		count[2] = 0 ;
		if( count[1]++ == 9 )
		{
		    count[1] = 0 ;
		    if( count[0]++ == 9 )
		    {
			count[0] = 0 ;
		    }
		}
	    }
	}
	for( int i = 0 ; i < 4 ; i++ )
	    ssd[i] = digit[count[i]] ;
    }
    else if( key == SWITCH3 )
    {
	for( int i = 0 ; i < 4 ; i++ )
	{
	    write_internal_eeprom( 4 + i  , count[i] ) ;
	}
	can_transmit();
	can_flag = 0 ; 
    }


    display() ;

}
