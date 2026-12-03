// switch.h
// Runs on LM4F120/TM4C123
// Description: Function prototype for GPIO Port F switch initialization. Declares
//              Switch_Init() which configures onboard pushbuttons SW1 (PF4) and
//              SW2 (PF0) with pull-up resistors and falling-edge interrupt
//              detection. SW1 controls bullet firing, SW2 starts the game.
//              Interrupts handled by GPIOPortF_Handler with priority 2.
// By: Alfredo Regla
// 10/09/2025

// Initialize the onboard two switches.
void Switch_Init(void);
