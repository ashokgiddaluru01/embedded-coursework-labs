#include <xc.h>
#include "digital_keypad.h"

void init_digital_keypad(void)
{
    TRISC = TRISC | INPUT_PINS;
}

unsigned char read_digital_keypad(unsigned char detection_type)
{
    static unsigned char once = 1;
    static unsigned char prev_key ;
    static unsigned char pre_key ;
    static unsigned int long_press	;
    static unsigned char key ;
    static unsigned long int delay ;

    if (detection_type == STATE_CHANGE)
    {
	if (((KEY_PORT & INPUT_PINS) != ALL_RELEASED) && once)
	{
	    once = 0;
	    return (KEY_PORT & INPUT_PINS);
	}
	else if ((KEY_PORT & INPUT_PINS) == ALL_RELEASED)
	{
	    once = 1;
	}
    }
    else if (detection_type == LEVEL)
    {
	key = KEY_PORT & INPUT_PINS ;

	if( prev_key != key || delay++ == 2000000  )
	{
	    delay = 0;
	    return key ;
	}

	prev_key =  key ;
    }
    else if( detection_type == LEVEL_CHANGE )
    {
	key = KEY_PORT & INPUT_PINS ;
	if( key != 0x0f )
	{
	    pre_key = key;
	    if (long_press++ > 800)
	    {
		return key + 10;//long press
	    }
	}
	else if(long_press < 800 && long_press > 0 &&  key == ALL_RELEASED)
	{
	    long_press = 0;
	    return pre_key;//short  press
	}
	else
	{
	    pre_key = ALL_RELEASED;
	    long_press = 0;
	}
    }

    return 0x0F;
}
