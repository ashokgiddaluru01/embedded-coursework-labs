/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
 */

#include <xc.h>

void init_external_interupt(void)
{
    INTEDG0 = 1 ;
    INT0F = 0 ;
    INT0E = 1 ;
}


