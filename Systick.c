// Systick.c
// Runs on LM4F120/TM4C123
// Description: SysTick timer configuration and delay functions. Provides
//              periodic interrupt generation at 10Hz (100ms intervals) for
//              game timing control and screen refresh synchronization. Also
//              includes blocking delay functions for creating timed delays
//              in multiples of 100ms. Configured with priority 2 for
//              interrupt handling. Used as the main game loop timer.
// By: Alfredo Regla
// 10/09/2025
#include "Systick.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>
 
void SysTick_Init(void)
{
		NVIC_ST_CTRL_R = 0;              // disable SysTick during setup
    NVIC_ST_RELOAD_R = 7999999;      // reload value for 10Hz / 100ms (assuming 80MHz clock)     // 80,000,000 / 10 = 8,000,000 - 1 = 7,999,999
    NVIC_ST_CURRENT_R = 0;           // clear current value
    NVIC_SYS_PRI3_R = (NVIC_SYS_PRI3_R & 0x00FFFFFF) | 0x40000000; // priority 2
    NVIC_ST_CTRL_R = 0x07;           // enable with core clock and interrupts
}

void SysTick_100ms_Delay(void)
{
    NVIC_ST_RELOAD_R = 7999999; 
    NVIC_ST_CURRENT_R = 0;
     NVIC_ST_CTRL_R = 0x07;
    while ((NVIC_ST_CTRL_R & NVIC_ST_CTRL_COUNT) == 0){};    
}

void Wait_N_100ms(uint8_t num)
{
    uint8_t i;
  for (i=0;i<num;i++) {
        SysTick_100ms_Delay();
    }
}