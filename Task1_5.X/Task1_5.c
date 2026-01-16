/*
 * File:   Task1_5.c
 * Author: TheoIngledew
 *
 * Created on November 7, 2025, 8:37 AM
 */
#include <xc.h>
#include <pic18f45k40.h>
#include "config.h"
#include "TimerZero.h"
#include "sevenSegDisp.h"
#include "ADC.h"

void main(void) {

    INTCON |= 0x27;                         /*enables interrupt priority and INT0 - INT2 triggers on falling edge*/
    INTCON |= 0xC0;                         /*enables peripheral & global interrupts*/
         
    setupDisplay();                         /*sets up display*/
    initADC();                              /*set up ADC*/
    int temp;

    
    while(1) {    
        
        updateDisplay(getTemp());
 
        __delay_ms(100);
        
    }
}

void __interrupt(high_priority) ISR(void) {
    
    extern unsigned char BinaryCodedDec[8];             /*Binary coded decimal representation of number from sevenSeg.c*/
    extern unsigned char numDigits;                     /*number of digits of number from sevenSeg.c*/
    static unsigned char index = 0;                     /*index variable for managing the digits*/
    
    if(PIR0bits.TMR0IF && PIE0bits.TMR0IE) {    
        
        PIR0 &= ~0x20;                                  /*clears INT0 interrupt flag*/
        PIE0 &= ~0x20;                                  /*disables TMR0 interrupt*/
        displayDigit(BinaryCodedDec[index], index);     /*displays digit*/
        index++;                                        /*increment index*/
        index %= numDigits;                             /*truncate within bounds*/
        PIE0 |= 0x20;                                   /*enables TMR0 interrupt*/
    }
}
