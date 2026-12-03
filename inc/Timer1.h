// Timer1.h
// Runs on LM4F120/TM4C123
// Description: Header file for Timer1 periodic interrupt functions. Provides
//              initialization function that accepts a function pointer and
//              period value for generating periodic interrupts. Used by
//              sound system for audio sample timing at 11.025 kHz rate.
// By: Alfredo Regla
// 10/09/2025

#ifndef __TIMER0INTS_H__ // do not include more than once
#define __TIMER0INTS_H__
#include <stdint.h>
// ***************** Timer1_Init ****************
// Activate Timer1 interrupts to run user task periodically
// Inputs:  task is a pointer to a user function
//          period in units (1/clockfreq)
// Outputs: none
void Timer1_Init(void(*task)(void), uint32_t period);

#endif // __TIMER2INTS_H__
