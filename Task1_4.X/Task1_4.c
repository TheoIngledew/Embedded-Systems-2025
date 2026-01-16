/*
 * File:   Task1_4.c
 * Author: TheoIngledew
 *
 * Created on October 23, 2025, 16:14 PM
 */
#include <xc.h>
#include <pic18f45k40.h>
#include "config.h"
#include "TimerZero.h"
#include "sevenSegDisp.h"
#include "lightMeter.h"

volatile unsigned char mode = 1;

void main(void) {
    
    TRISB= 0x07;                            /*Pin RB0 - RB2 (INT0 - INT2) set to input*/
    ANSELB &= ~0x07;                        /*sets RB0 - RB2 to a digital input*/
    TRISC &= ~0xFF;                         /*sets port C as output*/
    
    INTCON |= 0x27;                         /*enables interrupt priority and INT0 - INT2 triggers on falling edge*/
    INTCON |= 0xC0;                         /*enables peripheral & global interrupts*/
 
    PIR0 &= ~0x07;                          /*clears INT0 - INT2 interrupt flag*/
    IPR0 &= ~0x07;                          /*sets INT0 - INT2 priority to low*/
    PIE0 |= 0x07;                           /*enables INT0 - INT2 interrupt*/
    
    LATC = 0x00;                            /*port C default to all low*/
        
    setupDisplay();                         /*sets up display*/
    setupLightMeter();                      /*sets up light meter*/
    
    unsigned char i = 0;
    int count = 0;
    
    while(1) {
        switch(mode) {
        
            case 1:
                lightMeterInc(i);
                break;
            
            case 2:
                lightMeterDot(i);
                break;
                
            case 3:
                count++;
                count %= 99;
                updateDisplay(count);
                break;
        }
        
        __delay_ms(200);
        i++;
        i %= 9;      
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
    
    if(PIR0bits.INT0IF && PIE0bits.INT0IE) {
    
        PIR0 &= ~0x01;                                  /*clears INT0 interrupt flag*/
        mode = 1;                                       /*sets mode to 1*/
    }

    if(PIR0bits.INT1IF && PIE0bits.INT1IE) {
    
        PIR0 &= ~0x02;                                  /*clears INT1 interrupt flag*/
        mode = 2;                                       /*sets mode to 2*/
    }
    
    if(PIR0bits.INT2IF && PIE0bits.INT2IE) {
    
        PIR0 &= ~0x04;                                  /*clears INT2 interrupt flag*/
        mode = 3;                                       /*sets mode to 3*/
    }  
}