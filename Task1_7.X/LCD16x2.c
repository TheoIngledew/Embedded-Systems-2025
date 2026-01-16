#include <xc.h>
#include <stdarg.h>
#include <stdio.h>
#include "config.h"
#include <string.h>
#include "LCD16x2.h"

#define ENbm    0x04
#define RSbm    0x01
#define CMD     0
#define DAT     1
#define LOAD_DATA 0 
#define ENABLE_PULSE 1

volatile packet_t packetBuffer[128];                    /*buffer to hold character before transmission begins of type packet_t*/
volatile unsigned char bufferIndex = 0;                 /*index for the buffer FIFO data structure initilised to zero*/
//volatile unsigned char position = 0;                    /*variable which keeps track of position of the most recent character on the screen*/                                                    
    
void setupLCD(void) {

    LATD &= ~0xF0;                                      /*Sets PD4 - PD7 outputs to zero*/
    LATE &= ~0x05;                                      /*Sets PE0, PE2 outputs to zero*/ 
    TRISD &= ~0xF0;                                     /*PD4 - PD7 set to outputs*/
    TRISE &= ~0x05;                                     /*PE0, PE2 set to outputs*/
    ANSELD &= ~0xF0;                                    /*PD4 - PD7 set to digital I/O*/
    ANSELE &= ~0x05;                                    /*PE0, PE2 set to digital I/O*/ 
    
    T0CON0 = 0x00;                                      /*clears TMR0 configuration register zero*/
    T0CON1 = 0x00;                                      /*clears TMR0 configuration register one*/
    T0CON0 |= 0x10;                                     /*sets 16 bit operation*/
    T0CON1 |= 0x41;                                     /*sets clock source to FOSC / 4, sync operation, prescalar 1:4 (0.26 sec period)*/ 
    PIR0 &= ~0x20;                                      /*clears interrupt flag*/
    IPR0 &= ~0x20;                                      /*sets interrupt priority or overflow interrupt to low*/
    PIE0 |= 0x20;                                       /*enables overflow interrupt*/   
    T0CON0 |= 0x90;                                     /*enables TMR0*/
                
    sendCommand(0x02);
    sendCommand(0x28);
    sendCommand(0x0C);
    sendCommand(0x06);
    sendCommand(0x01);
    sendCommand(0x80);    
    
    __delay_ms(40);                                     /*delay for initialisation*/
}

void putPacketNoEn(packet_t p) {
    
    LATE &= ~(RSbm | ENbm);                             /*clears port E pulling EN & RS low*/
    LATD &= ~0xF0;                                      /*clears port D*/        
    LATE |= (RSbm & p.cmdDat);                          /*command / data put onto RS pin*/
    LATD |= p.nibble;                                   /*sends nibble*/    
}

void sendCommand(unsigned char cmdCode) {
  
    writeCharTxBuffer(CMD, cmdCode);                    /*writes two packets into the buffer*/
    flushBuffer();                                      /*flushes buffer*/
}

void sendData(char dataCode) {

    writeCharTxBuffer(DAT, dataCode);                   /*writes two packets into the buffer*/
    flushBuffer();                                      /*flushes buffer*/
}

unsigned char writeCharTxBuffer(unsigned char fmt, unsigned char code) {

    packet_t upperPacket, lowerPacket;                  /*variables for upper and lower packets*/
    unsigned char newIndex = bufferIndex + 2;           /*gets theoretical new index of buffer*/        
    PIE0 &= ~0x20;                                      /*disables TMR0 interrupt*/    
    
    upperPacket.cmdDat = fmt;
    lowerPacket.cmdDat = fmt;    
    upperPacket.nibble = (code & 0xF0);
    lowerPacket.nibble = (code << 4);
        
    if(newIndex < 128) {
        
        packetBuffer[bufferIndex] = upperPacket;        /*writes upper packet to packet buffer*/
        packetBuffer[bufferIndex+1] = lowerPacket;      /*writes lower packet to packet buffer*/
        bufferIndex = newIndex;                         /*increment buffer index*/       
        return 1;                                       /*return true*/
    } 
    return 0;                                           /*returns false*/
}

unsigned char writeStrTxBuffer(char* str, unsigned char leng) {
     
    static unsigned char position = 0;
    unsigned char byte;                                 /*variable to hold current byte from str array*/                       
    int strIndex = 0;                                   /*variable for index of string to copy to buffer*/                                   
    
    while((bufferIndex < 128) && (strIndex < leng)) {
        
        byte = *(str + strIndex);                       /*gets byte from str array*/            
        strIndex++;                                     /*increments index of string*/
        
        if ((byte == '\n' && position > 15) || (byte == '\r')) {
            writeCharTxBuffer(CMD, CLR);                /*writes clear command to the buffer when "\n" is in stream*/
            position = 0;                               /*clears position as display reset */
        }
        
        else if (byte == '\n' && position <= 15) {
            writeCharTxBuffer(CMD, NEW_LINE);           /*writes new line command to the buffer when "\n" is in stream*/
            position = 16;                              /*position set to start of next line*/
        }
        
        

        else {
        
            writeCharTxBuffer(DAT, byte);               /*writes byte to the buffer*/                    
            switch (position) {
                case 15:

                    writeCharTxBuffer(CMD, NEW_LINE);   /*writes new line command to the buffer*/
                    break;
                    
                case 31:
                    writeCharTxBuffer(CMD, CLR);        /*writes clear command to the buffer*/
                    break;
                                        
                default:                                
                    break;
            }                      
            position++;                                 /*increments position*/        
            position %= 32;                             /*contains position within bounds*/
        } 
    }
    
    if(strIndex == leng) { 
    
        return 1;                                       /*returns true if whole string wrote to buffer*/
    }                  
    return 0;                                           /*returns false*/
}

int printLCD(const char *fmt, ...)  {
    
    char txBuff[128];                                   /*create transmission buffer*/
    int leng;                                           /*create length of transmission variable*/
    va_list args;                                       /*creates variable list for arguments*/
    
    va_start(args, fmt);                                /*start variable argument list*/    
    leng = vsprintf(txBuff, fmt, args);                 /*writes character representation into transmission buffer*/
    va_end(args);                                       /*ends variable argument list*/    
      
    writeStrTxBuffer(txBuff, leng);                     /*writes to packet buffer*/
    flushBuffer();                                      /*begins transmission by enabling interrupt*/
    return leng;                                        /*returns length of transmission*/
}

void flushBuffer(void) {
    
    PIE0 |= 0x20;                                       /*enables TRM0 overflow interrupt*/               
}

void interruptServiceRoutineLCD(void) {

    static unsigned char i = 0;                         /*variable to track characters transmitted out of queue (FIFO)*/  
    static unsigned char state = LOAD_DATA;             /*sets default state to load data*/
    packet_t packet = packetBuffer[i];                  /*gets packet to be transmitted*/
    PIR0 &= ~0x20;                                      /*clears TRM0 interrupt flag*/
    PIE0 &= ~0x20;                                      /*disables TMR0 interrupt*/
    T0CON0 &= ~0x0F;                                    /*clears the lower nibble of TMR0 config register to set postscalar to zero*/
    //T0CON0 |= 0x00;                                     /*sets prescalar to 1:16*/
    
    switch(state) {
    
        case LOAD_DATA:
            
            if(i < bufferIndex) {
            
                putPacketNoEn(packet);                  /*writes packet from buffer*/                                             
                i++;                                    /*increases position of front of queue*/
                state = ENABLE_PULSE;                   /*sets next state to pulse the enable pin*/
                PIE0 |= 0x20;                           /*enables TMR0 interrupt*/
            }
            else {
                LATE &= ~(RSbm | ENbm);                 /*clears port E pulling EN & RS low*/
                i = 0;                                  /*resets index*/
                bufferIndex = 0;                        /*resets buffer index as all data is transmitted*/
                PIE0 &= ~0x20;                          /*disables TMR0 interrupt*/
            }
            break;
          
        case ENABLE_PULSE:
            
            LATE |= ENbm;                               /*enable high*/
            state = LOAD_DATA;                          /*sets the state to load the next data*/
            if ((packet.cmdDat == CMD) && (packet.nibble == (CLR & 0xF0))) {
            
                T0CON0 |= 0x0F;                      /*postscalar is set to 1:4*/
            }
            PIE0 |= 0x20;                               /*enables TMR0 interrupt*/
            break;            
    }
}