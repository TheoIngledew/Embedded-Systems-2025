#include <xc.h>
#include "CompCapture.h"

float tickUs = 32; 

void initCCP1Compare(int periodCode) {

    CCP1CON = 0x0B;                     /*cleares TMR1 when triggered and plses output pin*/
    CCPR1 = periodCode;                 /*sets period of channel*/
    CCP1CON |= 0x80;                    /*enables CCP1 module*/
    
    PIR6 &= ~0x01;                      /*clears PPS1 overflow interrupt flag*/
    IPR6 |= 0x01;                       /*sets PPS1 priority to high*/
    PIE6 |= 0x01;                       /*enables PPS1 interrupt*/    
}

void setCCP1Period(int periodCode) {

    CCPR1 = periodCode;                 /*sets period of channel*/
}

void setCCP1PeriodTime(float timeUs, unsigned char preScalerTmr1) {

    int periodCode = timeUs / tickUs;   /*calculates count for Compare channel*/
    CCPR1 = periodCode;                 /*sets period of channel*/
}