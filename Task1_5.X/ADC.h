/* 
 * File:   ADC.h
 * Author: TheoIngledew
 *
 * Created on November 7, 2025, 7:50 AM
 */

#ifndef ADC_H
#define	ADC_H

/*set up ADC*/
void initADC(void);

int getADC(void);

float getVoltage(void);

float getTemp(void);
#endif	/* ADC_H */

