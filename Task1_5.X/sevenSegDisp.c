#include <xc.h>
#include "sevenSegDisp.h"
#include "config.h"
#include "TimerZero.h"

#define TRUE 1
#define FALSE 0
const unsigned char CHAR_CODES[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
volatile unsigned char BinaryCodedDec[8];                 /*variables for use in the interrupt service routine*/
volatile unsigned char numDigits;               /*variable for use in the ISR*/

void setupDisplay(void) {

    TRISD &= ~0xFF;                             /*port D set as all outputs*/
    TRISE &= ~0x03;                             /*port D set as all outputs*/
    initTimer(0x08);                            /*sets up timer with a post scaler*/
}

void updateDisplay(int num) {

    PIE0 &= ~0x20;                              /*disables TMR0 interrupt*/
    numDigits = decToBcd(num, BinaryCodedDec);  /*stores results in the global variables*/
    PIE0 |= 0x20;                               /*enables TMR0 interrupt*/
}

void displayDigit(unsigned char digit, unsigned char position) {

    if(digit < 10 && position < 8) {
         
        LATE = 1 << (position);                 /*toggles cathode for position*/
        LATD = CHAR_CODES[digit];               /*outputs digit on port*/ 
    }
}

unsigned char displayInteger(int num) {
    
    
    unsigned char binCodeDec[8];                /*variable to hold binary coded decimal representation*/
    unsigned char leng;                         /*variable to hold length*/
    
    leng = decToBcd(num, binCodeDec);           /*converts integer to binary coded decimal representation*/
        
    for(int dig = 0; dig < leng; dig++) {
                
        displayDigit(binCodeDec[dig], dig);     /*display digit*/
        __delay_ms(10);                         /*delay*/
    }
        
    return TRUE;                                /*returns true once function is executed*/
}

unsigned char decToBcd(int dec, unsigned char* bcdPointer) {

    unsigned char leng = 0;                     /*declare variable to hold length */
    unsigned char digit;                        /*declare variable to hold the current digit*/
    
    while(dec > 0) {
    
        digit = (unsigned char)dec % 10;        /*gets last digit of number*/
        dec /= 10;                              /*divides digit down to remove last digit*/
        bcdPointer[leng] = digit;               /*stores digit in array*/
        leng++;                                 /*increments length*/
    }
    
    return leng;                                /*returns length*/
}