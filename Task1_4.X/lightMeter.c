#include "lightMeter.h"
#include <xc.h>
#include <pic18f45k40.h>

void setupLightMeter() {

    TRISC &= ~0xFF;
}

void lightMeterInc(unsigned char intensity) {
    
    LATC = (1 << intensity);
    
}

void lightMeterDot(unsigned char intensity) {
    

    LATC = (1 << intensity) - 1;
    
}