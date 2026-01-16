#include <xc.h>
#include "ADC.h"

#define ADC_MAX 0x03FF                                          /*max ten bit value for ADC*/
#define ADC_REF 0x0005                                          /*ADC reference*/
#define ADC_FACT ADC_REF / ADC_MAX                              /*ADC result multiplication factor*/

void initADC(void) {

    ADCON0 = 0x00;                                              /*clears register*/
    ADCON0 |= 0x14;                                             /*sets ADFM & ADCS bit high*/
    ADCLK = 0x0C;                               /*slows ADC Clock*/
    ADPCH = 0x01;                                               /*PA1 set to analog channel pin*/
    TRISA |= 0x02;                                              /*PA1 set to input*/
    ANSELA |= 0x02;                                             /*PA1 set to analog input*/
    ADCON0 |= 0x80;                                             /*ADC enabled*/
    
}

int getADC(void) {

    int TenBitResult;                                           /*variable to store ADC result*/
    unsigned char LSBResult, MSBResult;                         /*variable to store individual bytes*/
    
    ADCON0 |= 0x01;                                             /*ADC conversion started*/
    while (ADCON0bits.ADGO);                                     /*wait until conversion finished*/
    MSBResult = ADRESH;                                         /*gets upper 2 bits*/
    LSBResult = ADRESL;                                         /*gets lower 8 bits*/
    TenBitResult = (int)LSBResult | (((int)MSBResult) << 2);    /*add bytes together to get result*/
    return TenBitResult;
}

float getVoltage(void) {

    float ADCCode = (float)getADC();                            /*gets ADC code*/
    float voltage;                                              /*variable to store ADC result*/
    voltage = ((float)ADCCode * ADC_REF) / ADC_MAX;                    /*voltage calculated*/
    return voltage;                                             /*returns result*/
}

float getTemp(void) {

    float voltage = getVoltage();                               /*gets voltage*/
    float temp = voltage * 100;                                 /*converts voltage to temperature*/
    return temp;                                                /*returns result*/
}
