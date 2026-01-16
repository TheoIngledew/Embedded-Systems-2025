#include "lightMeter.h"
#include <xc.h>
#include <pic18f45k40.h>

void setupLightMeter() {

    TRISC &= ~0xFF;
}

void lightMeterInc(unsigned char intensity) {
    
    float strength = (intensity * 9) / 256;
    unsigned char portCode = (unsigned char)strength;
    LATC = (1 << portCode) - 1;
    
}

void lightMeterDot(unsigned char intensity) {
    
    float strength = (intensity * 9) / 256;
    unsigned char portCode = (unsigned char)strength;
    LATC = (1 << portCode);
    
}