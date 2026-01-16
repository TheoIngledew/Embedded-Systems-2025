#include <pic18f45k40.h>
#include "TimerZero.h"

void initTimer(unsigned char postScaler) {

    T0CON1 = 0x40;                          /*timer source is OSC / 4, prescaler is 1:*/
    T0CON0 = (0x90 | postScaler);           /*timer enabled in 16 mode, configuarbale postscaler*/
         
    PIR0 &= ~0x20;                          /*clears TMR0 overflow interrupt flag*/
    IPR0 |= 0x20;                           /*sets TMR0 priority to high*/
    PIE0 |= 0x20;                           /*enables TMR0 interrupt*/
    
}

