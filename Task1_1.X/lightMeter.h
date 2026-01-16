/* 
 * File:   lightMeter.h
 * Author: TheoIngledew
 *
 * Created on 16 October 2025, 14:13
 */

#ifndef LIGHTMETER_H
#define	LIGHTMETER_H

/* sets ports as outputs so LED'scan be used
 */
void setupLightMeter(); 

/* Controls LED's on port C
 * Led bars height is proportional to intensity
 * intensity mapped to 0-8 
 * direct port control using intensity
 * @param intensity: variable which determines  
 */
void lightMeterInc(unsigned char intensity);

#endif	/* LIGHTMETER_H */

