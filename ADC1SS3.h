// ADC1SS3.h
// Runs on LM4F120/TM4C123
// Description: Function prototypes and definitions for ADC1 Sample Sequencer 3.
//              Declares initialization, analog-to-digital conversion, and
//              coordinate mapping functions. Defines maximum X-axis value (83)
//              for Nokia 5110 display. Provides interface for reading slide
//              potentiometer position on PE5 (Ain8) and converting 12-bit ADC
//              values to screen coordinates for player ship movement control.
// By: Alfredo Regla
// 10/09/2025

#include <stdint.h>

// This initialization function sets up the ADC1 Samplw Sequencer 3 
// Max sample rate: <=125,000 samples/second
// SS3 triggering event: software trigger
// SS3 1st sample source: Ain9 (PE4)
// SS3 interrupts: flag set on completion but no interrupt requested
void ADC1SS3_Init(void); 

//------------ADC1SS3_In------------
// Busy-wait Analog to digital conversion
// Input: none
// Output: 12-bit result of ADC conversion
uint16_t ADC1SS3_In(void); 


uint8_t ADCValue_To_X_AXIS(uint16_t ADCValue, uint8_t max_x_axis);
