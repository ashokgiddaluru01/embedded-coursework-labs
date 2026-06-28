#ifndef MAIN_H
#define MAIN_H
//static unsigned char nid[MAX_SSD_CNT] = { NID_ZERO , NID_ONE , NID_TWO , NID_THREE } ;
//static unsigned char ust[MAX_SSD_CNT] = { UST_ZERO , UST_ONE , UST_TWO , UST_THREE } ;

#define NID_ZERO 0xa8 
#define NID_ONE 0x08
#define NID_TWO 0x20
#define NID_THREE 0xe9

#define UST_ZERO 0xe0
#define UST_ONE 0x08
#define UST_TWO 0x6e
#define UST_THREE 0xcc

#define MAX_SSD_CNT 4  
#define TRUE 1 
#define FALSE 0 

extern unsigned char nid[MAX_SSD_CNT] ;
extern unsigned char ust[MAX_SSD_CNT] ;
extern unsigned char ssd[MAX_SSD_CNT] ;
extern unsigned char digit[10] ;
extern unsigned char count[4] ;
extern unsigned char ssd_detected ;
extern unsigned char mode ;
extern unsigned char mode2 ;
extern unsigned char field ;
extern unsigned char catagery ;
extern unsigned char key ;
extern unsigned char can_flag ;

#include "external_interrupt.h"
#include "ssd_display.h"
#include "digital_keypad.h"
#include "eeprom.h"
#include "can.h"
#include "clcd.h"

void display_option( );
void edit_value( );
void check_nid() ;
void check_edit_value() ;
#endif
