/* 
 * File:   LCD16x2.h
 * Author: TheoIngledew
 * Description: library for Hitachi 16 x 02 character display 
 *              uses GPIO for parallel communication in 4-bit mode
 *              a timer TRM0 is used to reduce program dead time
 *              variadic function used as printf wrapper for LCD
 * 
 * Pinout: RS   PE0 (register select)
 *         EN   PE2 (Enable)
 *         DB4  PD4 (Data bit 4)
 *         DB5  PD5 (Data bit 5)
 *         DB6  PD6 (Data bit 6)
 *         DB7  PD7 (Data bit 7)
 * 
 * Created on 01 November 2025, 23:01
 */

#include <stdio.h>
#include <stdarg.h>

#ifndef LCD16X2_H
#define	LCD16X2_H

#define NEW_LINE    0xC0                                /*sets DDRAM Address to 0x40 which is start of second line*/
#define CLR         0x01                                /*Sets DDRAM address to 0x00 & clears content on screen*/
#define HOME        0x02                                /*Sets DDRAM address to 0x00*/


/* @breif   Structure for packets sent to the LCD
 *          contains data for D4 -> D7 pins
 *          contains bit for RS pin
 *  
 * @member  nibble: 4 bits of data 
 * 
 */
typedef struct transmissionPacket
{
    unsigned char nibble;                               /*4 bits of data for LCD*/
    unsigned char cmdDat: 1;                            /*bit which resembles if packet is command or data*/
}packet_t;

/* @breif   configures GPIO data, enable & register select by setting as digital outputs
 *          Clears all outputs to zero once configured
 *          configures TMR0 for use with the ISR 
 *          Sends stream of commands to initialise the display 
 *          CPU blocking delay for LCD to start up display
 * 
 * @note    enable pulse width is determined by the timer pre scalar / post scalar
 *          when CPU frequency is increased above 1Mhz then the scalar may need to be increased 
 *          so that timer period > 140ns
 */
void setupLCD(void);

/* @breif   puts packet onto data lines 
 *          clears enable bit using port output register
 *          sets or clears register select bit using port output register
 *           
 * @param   p: packet to be put onto parallel pins
 */
void putPacketNoEn(packet_t p);

/* @breif   splits command into two packets 
 *          writes these two packets into the transmission buffer
 *          flushes the transmission buffer to send command to display
 * 
 * @param   cmdCode: code for command to be sent
 */
void sendCommand(unsigned char cmdCode);

/* @breif   splits data into two packets 
 *          writes these two packets into the transmission buffer
 *          flushes the transmission buffer to send data to display
 * 
 * @param   dataCode: code for data to be sent
 */
void sendData(char dataCode);

/* @breif   Writes word (2 packets) to transmission buffer
 *          transmission buffer is implemented as a FIFO structure
 *          before write the interrupt is disabled to avoid a memory collision 
 *          interrupt is not reactivated
 * 
 * @note    will not write to buffer if buffer is full 
 * 
 * @param   fmt: format of data to be written to display
 * @param   byte: data to be sent to buffer  
 * @returns true if write was successful, false if buffer is full 
 */
unsigned char writeCharTxBuffer(unsigned char fmt, unsigned char nibble);

/* @breif   Writes multiple words (2 packets) to transmission buffer
 *          increments through string writing each character one by one 
 *          transmission buffer is implemented as a FIFO structure
 *          before write the interrupt is disabled to avoid a memory collision 
 *          interrupt is not reactivated
 * 
 * @note    if string is too long will right until buffer is full and then return false
 * 
 * @param   str: pointer to character string to copy to buffer
 * @param   leng: length of character string
 * @returns true if write was successful, false if buffer is full or string to long 
 */
unsigned char writeStrTxBuffer(char* str, unsigned char leng);

/* @breif   variadic function similar to 'printf()' 
 *          data is formatted using 'sprintf()' and stored in a temporary local buffer
 *          local buffer is copied to transmission buffer using 'writeTxBuffer()'
 *          transmission buffer is then flushed and all data is sent out to LCD
 * 
 * @param   fmt: format of the data which is to be sent
 * @param   ...: variables corresponding to identifiers in 'fmt'
 * @returns length of transmission
 */
int printLCD(const char *fmt, ...);

/* @breif   Clears the transmission buffer by beginning a transmission
 *          transmission is began by enabling the TMR0 overflow interrupt 
 *          Interrupt disabled when buffer is empty         
 * 
 * @returns: length of transmission
 */
void flushBuffer(void);

/* @breif   Interrupt service routine for LCD
 *          ISR is triggered by overflow of timer one, data is sent to LCD using two ISR calls
 *          Each time the ISR is called it flips between two states
 *          First state is where data is put onto parallel pins
 *          Second state is where enable pin is pulsed L->H to latch data.
 *          ISR tracks the current position of the most recent character and 
 *          will automatically clear the data when the display is full and
 *          will return to second line when first line is full
 *        
 * @note    when the display is cleared it will persist data for an extended period
 * @note    writing to transmission buffer will disable the ISR to avoid memory corruption
 */
void interruptServiceRoutineLCD(void);

#endif	/* LCD16X2_H */

