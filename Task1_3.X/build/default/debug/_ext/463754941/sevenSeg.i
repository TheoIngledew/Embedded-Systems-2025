# 1 "../New folder/sevenSeg.c"
# 1 "<built-in>" 1
# 1 "<built-in>" 3
# 295 "<built-in>" 3
# 1 "<command line>" 1
# 1 "<built-in>" 2
# 1 "C:\\Program Files\\Microchip\\xc8\\v3.10\\pic\\include/language_support.h" 1 3
# 2 "<built-in>" 2
# 1 "../New folder/sevenSeg.c" 2
# 1 "../New folder/sevenSeg.h" 1
# 16 "../New folder/sevenSeg.h"
unsigned char decToBcd(int dec, unsigned char* bdcPointer);
# 2 "../New folder/sevenSeg.c" 2

unsigned char decToBcd(int dec, unsigned char* bcdPointer) {

    unsigned char leng = 0;
    unsigned char digit;

    while(dec > 0) {

        digit = (unsigned char)dec % 10;
        digit /= 10;
        bcdPointer[leng] = digit;
        leng++;
    }

    return leng;
}
