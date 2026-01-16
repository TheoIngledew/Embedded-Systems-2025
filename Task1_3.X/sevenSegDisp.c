#include "sevenSegDisp.h"
#include <xc.h>
#include <pic18f45k40.h>
#include "config.h"
#define TRUE 1
#define FALSE 0
const unsigned char CHAR_CODES[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

void setupDisplay() {

    TRISD &= ~0xFF;                         /*port D set as all outputs*/
    TRISE &= ~0x03;                         /*port D set as all outputs*/
}

unsigned char display2digitNum(int num) {
    
    unsigned char ones, tens;               /*creates variables to hold numbers digits*/
    if(num < 100) {
                
        ones = num % 10;                    /*gets first digit*/
        tens = num / 10;                    /*gets second digit*/
        
        LATE = 0x01;                        /*toggles cathode of first digit*/
        LATD = CHAR_CODES[ones];            /*outputs digit 1 on port*/
        __delay_ms(10);                     /*delay*/
        LATE = 0x02;                        /*toggles cathode of second digit*/
        LATD = CHAR_CODES[tens];            /*outputs digit 2 on port*/
        __delay_ms(5);                     /*delay*/
        return TRUE;                        /*returns true once function is executed*/
    }
    else {
    
        return FALSE;                       /*returns false (0) du to invalid input*/
    }    
}

unsigned char decToBcd(int dec, unsigned char* bcdPointer) {

    unsigned char leng = 0;                 /*declare variable to hold length */
    unsigned char digit;                    /*declare variable to hold the current digit*/
    
    while(dec > 0) {
    
        digit = (unsigned char)dec % 10;    /*gets last digit of number*/
        digit /= 10;                        /*divides digit down to remove last digit*/
        bcdPointer[leng] = digit;           /*stores digit in array*/
        leng++;                             /*increments length*/
    }
    
    return leng;                            /*returns length*/
}