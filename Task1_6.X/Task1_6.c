/*
 * File:   Task1_6.c
 * Author: TheoIngledew
 *
 * Created on November 7, 2025, 9:52 AM
 */

#include <xc.h>
#include <pic18f45k40.h>
#include "config.h"
#include "TmerOne.h"
#include "CompCapture.h"

#define LED0_bm 0x01                        /*led 0 bit mask*/
#define LED1_bm 0x02                        /*led 1 bit */
#define LED2_bm 0x04

void main(void) {

    INTCON |= 0x27;                         /*enables interrupt priority and INT0 - INT2 triggers on falling edge*/
    INTCON |= 0xC0;                         /*enables peripheral & global interrupts*/
         
    initTimerOne(PRESC8_BM, 1);             /*setup TMR1*/
    initCCP1Compare(0xFFFF);                /*setup CCP1 in compare mode*/
    TRISC &= ~0xFF;                         /*port C set as all outputs*/
    

    while(1) {    
        
        setCCP1PeriodTime(100000, 7);       /*timer period set to 100ms*/

    }
}

void __interrupt(high_priority) ISR(void) {
    
    static unsigned char count; 
    static unsigned char led0 = 1;
    static unsigned char led1= 1;
    static unsigned char led2 = 1;
    
    if(PIR6bits.CCP1IF && PIE6bits.CCP1IE) {    
        
        
        PIR6 &= ~0x01;                                  /*clears INT0 interrupt flag*/
        PIE6 &= ~0x01;                                  /*disables TMR0 interrupt*/
        
        
        if(!(count % 1)) {       
            if(led0) {
                LATC |= LED0_bm;
                led0 = 0;
            }
            else {
                LATC &= ~LED0_bm;
                led0 = 1;
            }
        }
       if(!(count % 3)) {       
            if(led1) {
                LATC |= LED1_bm;
                led1 = 0;
            }
            else {
                LATC &= ~LED1_bm;
                led1 = 1;
            }
        }
        
        if(!(count % 10)) {       
            if(led2) {
                LATC |= LED2_bm;
                led2 = 0;
            }
            else {
                LATC &= ~LED2_bm;
                led2 = 1;
            }
        }
        
        count++; 
        count %= 30;            
        PIE6 |= 0x01;                                   /*enables TMR0 interrupt*/
    }
}

