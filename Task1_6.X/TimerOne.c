#include "TmerOne.h"
#include <xc.h>

float tickTime, timerPeriod;

void initTimerOne(unsigned char preScalerBm, unsigned char intEnabled) {
         
    T1CON = 0x01 | preScalerBm;             /*timer is enabled and */
    T1GCON = 0x00;                          /*no gate control on timer*/
    TMR1CLK = 0x01;                         /*source is FOSC / 4*/
             
   
    if(intEnabled) {
    
        PIR4 &= ~0x01;                      /*clears TMR1 overflow interrupt flag*/
        IPR4 |= 0x01;                       /*sets TMR1 priority to high*/
        PIE4 |= 0x01;                       /*enables TMR1 interrupt*/    
    } 
}

void changePreScaler(unsigned char preScalerBm) {

    T1CON &= ~0x03;                         /*clears current prescaler*/
    T1CON |= preScalerBm;                   /*write new prescaler*/
}                                           