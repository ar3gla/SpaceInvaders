// DAC.c
// Runs on LM4F120/TM4C123
// Description: 4-bit Digital-to-Analog Converter implementation using
//              GPIO Port A pins PA2-PA5. Converts digital values (0-15)
//              to analog voltages (0-3.3V) for audio output. Uses bit-
//              specific addressing for efficient output. PA2 is LSB and
//              PA5 is MSB. Output voltage = input * 3.3V/15. Used by
//              sound system to generate audio waveforms.
// By: Alfredo Regla
// 10/09/2025


#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "DAC.h"

#define DAC_DATA (*((volatile uint32_t *)0x400040F0))  // Bit-specific addressing for PA5-2

// **************DAC_Init*********************
// Initialize 4-bit DAC
// DAC bit 0 on PA2 (least significant bit)
// DAC bit 1 on PA3
// DAC bit 2 on PA4  
// DAC bit 3 on PA5 (most significant bit)
void DAC_Init(void)
{  
  SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOA; // activate port A
  while ((SYSCTL_RCGC2_R&SYSCTL_RCGC2_GPIOA)!=SYSCTL_RCGC2_GPIOA){}
  
  GPIO_PORTA_AMSEL_R &= ~0x3C;      // disable analog on PA5-2 (bits 5,4,3,2)
  GPIO_PORTA_PCTL_R &= ~0x00FFFF00; // clear function on PA5-2
  GPIO_PORTA_DIR_R |= 0x3C;         // make PA5-2 outputs (0x3C = 0011 1100)
  GPIO_PORTA_AFSEL_R &= ~0x3C;      // disable alt funct on PA5-2
  GPIO_PORTA_DEN_R |= 0x3C;         // enable digital I/O on PA5-2
}

// **************DAC_Out*********************
// output to DAC
// Input: 4-bit data, 0 to 15 
// Input=n is converted to n*3.3V/15
// Output: none
void DAC_Out(uint8_t data)
{
  DAC_DATA = data;
}


