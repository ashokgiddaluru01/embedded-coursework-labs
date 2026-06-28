/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <xc.h>
#include "main.h"
#include "can.h"

void check_nid()
{
    int i ;

    for( i = 0 ; i < 4 ; i++ )
    {
	if( can_payload[5+i] !=  read_internal_eeprom( i )  )
	    break;
    }

    if( i == 4 )
    {
	for( i = 0 ; i < 4 ; i++ )
	{
	   count[i] = can_payload[9+i] ;
	   ssd[i] = digit[count[i]] ;
	}

	mode2 = 1 ; 
    }
    else
	can_flag = 0 ; 

}


