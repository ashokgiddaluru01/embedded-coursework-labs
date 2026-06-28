/*
Name : Ashok
Date : 
Description :
Sample input :
Sample output :
*/

#include <xc.h>
unsigned char ssd_detected ;
void interrupt isr(void)
{
	if (INT0F == 1)
	{
		ssd_detected = !ssd_detected ;
		INT0F = 0;
	}
}
