/*
 * File:   main.c
 * Author: TheoIngledew
 *
 * Created on October 16, 2025, 11:46 AM
 */

#include "config.h"
//#include "lightMeter.h"
#include "sevenSegDisp.h"

void main(void) {
    
    setupDisplay();
    
    while(1) {
    
        for(int i = 0; i < 100; i++) {
        
            for(int j = 0; j < 50; j++) {
                    
                display2digitNum(i);
            }
        }        
    }
}
