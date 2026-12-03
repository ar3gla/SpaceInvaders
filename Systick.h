// Systick.h
// Runs on LM4F120/TM4C123
// Description: Function prototypes for SysTick timer configuration and delay
//              functions. Declares SysTick_Init() for 10Hz periodic interrupt
//              generation (100ms intervals), and blocking delay functions for
//              creating timed pauses. Used for game loop timing, screen refresh
//              synchronization, and end-game display delays.
// By: Alfredo Regla
// 10/09/2025

#include "tm4c123gh6pm.h"
#include <stdint.h>

void SysTick_Init(void);
void SysTick_100ms_Delay(void);
void Wait_N_100ms(uint8_t num);
