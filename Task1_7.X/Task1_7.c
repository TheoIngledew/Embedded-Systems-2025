#include <xc.h>
#include <pic18f45k40.h>
#include "config.h"
#include "LCD16x2.h"

#define L293D_EN_bm     0x01
#define PWM_PIN_bm      0x02
#define FBACK_PIN_bm    0x01
#define POT_PIN_bm      0x04
#define TEMP_PIN_bm     0x01

#define RISING1 0 
#define RISING2 1

#define TEMP 1
#define SPEED 2

#define ADC_MAX 0x03FF                                          /*max ten bit value for ADC*/
#define ADC_REF 0x0005                                          /*ADC reference*/

volatile unsigned char CCPFlag = 0;             /*flag for CCP channel reading*/
volatile unsigned int risingEdge, fallingEdge, period, Temp, Speed; 

void main(void) {
       
    /*PWM timer configuration*/
    T2PR = 0x80;                                /*set PWM period*/
    T2CLKCON = 0x01;                            /*set timer 2 clock source to OSC / 4*/
    T2CON = 0x80;                               /*timer 2 is turned on*/    
    
    /*CCP1 timer configuration*/
    T1CON = 0x02;                               /*timer one is 16 bit operation*/
    T1CLK = 0x01;                               /*timer clock source is FOSC/4*/
    
    /*GPIO configuration*/
    TRISD &= ~(L293D_EN_bm | PWM_PIN_bm);       /*sets PD0 and PD1 to output*/
    TRISC &= ~0xFF;                             /*port C as output for debug*/
    TRISB |= FBACK_PIN_bm;                      /*sets PB0 as input*/
    TRISA |= (POT_PIN_bm | TEMP_PIN_bm);        /*sets PA1 & PA2 as input*/
    ANSELB &= ~FBACK_PIN_bm;                    /*sets RB0 to a digital input*/
    ANSELA |= (POT_PIN_bm | TEMP_PIN_bm);       /*sets PA1 & PA2 to a analogue input*/
    WPUB |= FBACK_PIN_bm;                       /*enables RB0 weak pull up*/
    LATD  &= ~(L293D_EN_bm | PWM_PIN_bm);       /*sets PD0 and PD1 to low*/ 
    LATC &= ~0xFF;                              /*port C all low*/
            
    /*CCP1 configuration*/
    IPR6 &= ~0x01;                              /*clear CCP1 interrupt priority bit*/
    PIR6 &= ~0x01;                              /*Clear CCP1 interrupt flag*/
    CCP1PPS = 0x08;                             /*sets CCP1 pin to PB0 using PPS*/ 
    CCP1CON = 0x05;                             /*CCP1 in Capture mode and triggers on rising edge of CCP1 input*/
    CCP1CAP = 0x00;                             /*capture source set to PB0*/
    IPR6 |= 0x01;                               /*sets CCP1 interrupt to high priority*/
    PIE6 |= 0x01;                               /*enables CCP1 interrupt*/    
    
    /*PWM configuration*/
    RD1PPS =  0x07;                             /*Sets port PD1 to PWM output */
    PWM3DCL = 0x00;                             /*set PWM DC to 0%*/
    PWM3DCH = 0x00;                             /*set PWM DC to 0%*/  
    
    /*ADC configuration*/
    IPR1 &= ~0x01;                              /*clear ADC interrupt priority bit*/
    PIR1 &= ~0x01;                              /*Clear ADC interrupt flag*/
    ADCON0 = 0xC0;                              /*ADC reading is left justified and ADC is continuously sampling*/
    ADCLK = 0x0C;                               /*slows ADC Clock*/
    ADPCH = 0x02;                               /*PA2 set to analogue channel pin*/
    IPR1 |= 0x01;                               /*sets ADC interrupt to high priority*/
    PIE1 |= 0x01;                               /*enables ADC interrupt*/
    
    /*enables peripherals*/
    T2CON |= 0x80;                              /*timer 2 is turned on*/  
    PWM3CON |= 0x80;                            /*enables PWM output*/  
    T1CON |= 0x01;                              /*timer 1 is turned on*/
    CCP1CON |= 0x80;                            /*enables CCP1 module*/
    ADCON0 |= 0x01;                             /*enables ADC*/
    LATD |= L293D_EN_bm;                        /*sets L293D enable pin*/
    
    /*enables interrupts*/
    INTCON |= 0x20;                             /*enables interrupt priority*/
    INTCON |= 0xC0;                             /*enables peripheral & global interrupts*/
    
    float rpm;
    float periodMs; 
    float voltage;
    float degrees;
    
    setupLCD();
    printLCD("turn pot to change speed");
    __delay_ms(1000);
    
    PWM3DCH = 0xFF;                             /*set PWM DC MSB*/
    PWM3DCL = 0xFF;

    while(1) {
                
       if(CCPFlag == 64) {
           periodMs = ((float)period * 4) / 1000;
           rpm = 30000 / periodMs;
           voltage = ((float)Temp * ADC_REF) / ADC_MAX;  /*voltage calculated*/
           degrees = voltage * 100;
           printLCD("\rTemp %.2f\nRPM  %.2f", degrees, rpm);
           CCPFlag = 0;                         /*clear software interrupt flag*/ 
       }
    }
}


void __interrupt(high_priority) ISRHigh(void) {
        
    static unsigned char stateCCP = RISING1;
    static unsigned char stateADC = TEMP;
    if(PIR6bits.CCP1IF && PIE6bits.CCP1IE) {    
               
        PIR6 &= ~0x01;                          /*Clear CCP1 interrupt flag*/
        CCP1CON &= ~0x80;                       /*disables CCP1 module*/
        switch(stateCCP) {
            
            case RISING1:
                risingEdge =  ((CCPR1H << 8) | CCPR1L);
                stateCCP = RISING2;                /*change state to falling*/
                CCP1CON &= ~0x0F;               /*CCP1 lower nibble cleared*/
                CCP1CON |= 0x05;                /*CCP1 triggers on rising edge of CCP1 input*/
                break;
                
            case RISING2:
                fallingEdge =  ((CCPR1H << 8) | CCPR1L);
                period = fallingEdge - risingEdge;
                stateCCP = RISING1;                 /*change state to rising*/
                CCPFlag++;                      /*set software interrupt flag*/
                CCP1CON &= ~0x0F;               /*CCP1 lower nibble cleared*/
                CCP1CON |= 0x05;                /*CCP1 triggers on rising edge of CCP1 input*/            
                break;
            
            default:
                break;                        
        }            
        CCP1CON |= 0x80;                        /*enables CCP1 module*/
    }  

    if(PIR1bits.ADIF && PIE1bits.ADIE) {
        
        PIR1 &= ~0x01;                          /*Clear ADC interrupt flag*/
                
        switch(stateADC) {
        
            case TEMP:
                Temp = ((ADRESH << 8) | ADRESL);/*reads ADC*/
                ADCON0 &= ~0x01;                /*disables ADC*/
                ADCON0 &= ~0x04;                /*sets ADC to be left adjusted*/
                ADPCH = 0x02;                   /*PA2 set to analogue channel pin*/
                stateADC = SPEED;
                break;
               
            case SPEED:
                PWM3DCH = ADRESH;               /*set PWM DC MSB*/
                PWM3DCL = ADRESL & 0xC0;        /*sets PWM DC 2LSB*/
                ADCON0 &= ~0x01;                /*disables ADC*/
                ADCON0 |= 0x04;                 /*sets ADC to be right adjusted*/    
                ADPCH = 0x01;                   /*PA1 set to analogue channel pin*/
                stateADC = TEMP;
                break;
                
            default:
                break;        
        }
        ADCON0 |= 0x01;                          /*enables ADC*/
    }
}

void __interrupt(low_priority) ISRLow(void) {
        
    if(PIR0bits.TMR0IF && PIE0bits.TMR0IE) {    
                
        interruptServiceRoutineLCD();
    }    
}

