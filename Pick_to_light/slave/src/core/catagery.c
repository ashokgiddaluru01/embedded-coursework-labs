/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <xc.h>
#include "main.h"
unsigned char catagery ;
void display_option()
{
    if( key == SWITCH3 )
    {
	catagery = !catagery ;
    }
    if( key == SWITCH2 )
    {
	mode = 1 ;
	for( int i = 0 ; i < 4 ; i++ )
	{
	    count[i] = read_internal_eeprom( catagery * 4 + i )  % 10 ;
	    ssd[i] = digit[count[i]] ;
	}
	ssd[3] = ssd[3] | 0x10 ;
	return ;
    }

    if( catagery == 0 )
    {
	ssd[0] = nid[0] ; 
	ssd[1] = nid[1] ; 
	ssd[2] = nid[2] ; 
	ssd[3] = nid[3] ; 
    }
    else
    {
	ssd[0] = ust[0] ; 
	ssd[1] = ust[1] ; 
	ssd[2] = ust[2] ; 
	ssd[3] = ust[3] ; 
    }
}
