// Sound.h
// Runs on LM4F120/TM4C123
// Description: Header file for sound generation system. Provides function
//              prototypes for initializing the sound system and playing
//              various Space Invaders sound effects including shoot,
//              explosion, invader killed, and four different invader
//              movement sounds. Also includes high pitch sound for UFO.
//              All functions use Timer1-based interrupt-driven playback.
// By: Alfredo Regla
// 10/09/2025


#include <stdint.h>


void Sound_Init(void);
void Sound_Play(const uint8_t *pt, uint16_t count);
void Sound_Shoot(void);
void Sound_Killed(void);
void Sound_Explosion(void);

void Sound_Fastinvader1(void);
void Sound_Fastinvader2(void);
void Sound_Fastinvader3(void);
void Sound_Fastinvader4(void);
void Sound_Highpitch(void);

