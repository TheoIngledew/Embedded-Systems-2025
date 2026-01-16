/* 
 * File:   CompCapture.h
 * Author: TheoIngledew
 *
 * Created on November 7, 2025, 11:43 AM
 */

#ifndef COMPCAPTURE_H
#define	COMPCAPTURE_H


/* enables CCP1 module
 * CCP interrupt is triggered when TMR1 = CCP1
 * on interrupt trigger CCP output pin is pulses (NOT CONFIGED DO THAT )
 * on interrupt TMR1 reset back to zero
 * @param periodCode: number of timer ticks until interrupt is triggered
 */
void initCCP1Compare(int periodCode);

/* sets period of CCP1
 * @param periodCode: number of timer ticks until interrupt is triggered
 */
void setCCP1Period(int periodCode);


/* sets period of CCPS1 channel to trigger interrupt periodically at set time periods
 * @param timeUs: time between each interrupt trigger
 * @param preScalerTmr1: pre scalar for TMR used for calculating register code
 */
void setCCP1PeriodTime(float timeUs, unsigned char preScalerTmr1);
#endif	/* COMPCAPTURE_H */

