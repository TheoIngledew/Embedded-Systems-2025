/* 
 * File:   TimerZero.h
 * Author: TheoIngledew
 *
 * Created on 24 October 2025, 12:43
 */

#ifndef TIMERZERO_H
#define	TIMERZERO_H

/* sets up timer 0 in 16 bit mode 
 * period is natively ... can be reduced using parameter
 * high priority interrupt on overflow 
 * @param postScaler: post scaler for timer 
 */
void initTimer(unsigned char postScaler);

#endif	/* TIMERZERO_H */

