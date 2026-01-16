/* 
 * File:   TmerOne.h
 * Author: TheoIngledew
 *
 * Created on November 7, 2025, 10:10 AM
 */

#ifndef TMERONE_H
#define	TMERONE_H

#define PRESC8_BM 0x30                 /*prescaler to multiply period by 8*/
#define PRESC4_BM 0x20                 /*prescaler to multiply period by 4*/
#define PRESC2_BM 0x01                 /*prescaler to multiply period by 2*/
#define PRESC1_BM 0x00                 /*prescaler to multiply period by 1*/

/* sets up TMR1 in Timer mode
 * period is natively 1us can be increased using parameter
 * high priority interrupt on overflow 
 * @param preScalerBm: pre scaler for TMR1 increases period by multiple of itself
 * @param intEnabled: if set high level interrupt will be enabled on TMR1 overflow
 */
void initTimerOne(unsigned char preScalerBm, unsigned char intEnabled);

/* changes preScaler of TMR1
 * @param preScalerBm: pre scaler for TMR1 increases period by multiple of itself
 */
void changePreScaler(unsigned char preScalerBm);

#endif	/* TMERONE_H */

