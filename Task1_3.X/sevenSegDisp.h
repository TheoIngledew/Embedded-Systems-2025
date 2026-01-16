/* 
 * File:   sevenSegDisp.h
 * Author: TheoIngledew
 *
 * Created on October 22, 2025, 9:46 PM
 */

#ifndef SEVENSEGDISP_H
#define	SEVENSEGDISP_H

/* sets all pins of port D as outputs 
 * sets pins on port E as outputs 
 */
void setupDisplay();

/* displays number on a 2 digit display
 * can display number 0-99
 * @param num: number to print on display
 * @returns true (1) is valid input 
 */
unsigned char display2digitNum(int num);

/* converts a decimal number into binary coded decimal
 * @param dec: decimal number to b converted
 * @param bcdPointer: pointer to unsigned char array holding all bcd values
 * @returns: length of bcd array
 */
unsigned char decToBcd(int dec, unsigned char* bdcPointer);


#endif	/* SEVENSEGDISP_H */

