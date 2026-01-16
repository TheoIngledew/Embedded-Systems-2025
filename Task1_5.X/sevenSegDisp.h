/* 
 * File:   sevenSegDisp.h
 * Author: TheoIngledew
 * Description: Driver for a common cathode 7 segment display
 *              Uses trimer TMR0 and high level interrupt to multiplex display
 *              For use with a two digit display 
 *     
 * Created on October 31, 2025, 10:23 AM
 */

#ifndef SEVENSEGDISP_H
#define	SEVENSEGDISP_H

/* sets all pins of port D as outputs 
 * sets pins on port E as outputs 
 * enables enables timer and corresponding interrupt
 */
void setupDisplay(void);

/* updates digits on the display
 * wrapper for decToBcd() 
 * writes to global volatile bcd array
 * @param num: integer to write to display (up to 8 digits)
 */
void updateDisplay(int num);

/* displays a digit on a multiplexed common cathode 7 segment display
 * switches cathode on port E and drives digits on port D
 * @param digit: digit to be displayed 0 - 9 (inclusive) 
 * @param position: position of the digit to be displayed 0 (LSB)- 7 (MSB) (inclusive)
 */
void displayDigit(unsigned char digit, unsigned char position);

/* displays integer on a 1 -> 8 digit display (inclusive)
 * @param num: number to print on display
 */
unsigned char displayInteger(int num);

/* converts a decimal number into binary coded decimal
 * @param dec: decimal number to b converted
 * @param bcdPointer: pointer to unsigned char array holding all bcd values
 * @returns: length of bcd array
 */
unsigned char decToBcd(int dec, unsigned char* bdcPointer);

/* interrupts routine for use with 7 segment display  
 * 
 *
 */
void SegInterruptRoutine(); 

#endif	/* SEVENSEGDISP_H */

