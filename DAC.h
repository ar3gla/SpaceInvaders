// DAC.h
// Runs on LM4F120/TM4C123
// Description: Header file for 4-bit DAC functions. Provides initialization
//              and output functions for converting 4-bit digital values to
//              analog voltages on Port A pins PA2-PA5. Used for audio
//              output in the Space Invaders sound system.
// By: Alfredo Regla
// 10/09/2025

#ifndef DAC_H
#define DAC_H
#include <stdint.h>

// Header files contain the prototypes for public functions
// this file explains what the module does

// **************DAC_Init*********************
// Initialize 4-bit DAC, called once 
// Input: none
// Output: none
void DAC_Init(void);


// **************DAC_Out*********************
// output to DAC
// Input: 4-bit data, 0 to 15 
// Input=n is converted to n*3.3V/15
// Output: none
void DAC_Out(uint8_t data);

#endif
