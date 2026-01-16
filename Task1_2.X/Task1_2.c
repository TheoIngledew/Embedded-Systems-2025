/*
 * File:   main.c
 * Author: TheoIngledew
 *
 * Created on October 16, 2025, 11:46 AM
 */

#include "config.h"
#include "lightMeter.h"

void main(void) {
    
    setupLightMeter();
    
    while(1) {
    
        for(int i = 0; i < 100; i++) {
        
            lightMeterInc(i);
            __delay_ms(10);
        }
    }
}
