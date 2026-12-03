# Space Invaders – Embedded System

**Author:** Alfredo Regla  
**Hardware:** TM4C123GXL LaunchPad (ARM Cortex-M4F, 80 MHz) · Nokia 5110 LCD · Slide potentiometer · 4-bit R2R DAC + speaker  
**Tools:** Keil µVision 5, bare-metal C (register level)

A real-time Space Invaders game on the TM4C123. A slide pot moves the ship, SW1
fires, and eight animated invaders march across a Nokia 5110 screen. Hits play
sound effects through a 4-bit resistor-ladder DAC.

---

## How it plays

1. The start screen says **Press SW2 To Start**.
2. Turn the slide pot to move the ship left and right along the bottom.
3. Press **SW1** to fire a missile (one on screen at a time).
4. Each invader hit shows an explosion, plays a sound and adds 1 point.
5. When every invader is gone or has crossed the screen, **Game Over** shows
   your score for 3 seconds and the start screen returns.

---

## How it works

| Part | How it is done |
|------|----------------|
| Display | Nokia 5110 (84×48) driven over **SSI2**. Sprites are drawn into a frame buffer and the whole buffer is sent once per frame. |
| Frame timing | **SysTick** interrupts every 100 ms (reload 7,999,999 at 80 MHz) and sets a flag. The main loop then moves every sprite and redraws: 10 frames per second. |
| Ship control | **ADC1, sample sequencer 3**, reads the slide pot on PE5 (Ain8). The 12-bit value is scaled to the ship's x position (0–66 pixels). |
| Buttons | SW1 (PF4) and SW2 (PF0) use **GPIO edge interrupts** (`GPIOPortF_Handler`). |
| Sound | **Timer1A** interrupts at 11.025 kHz and writes the next 4-bit sample of the current sound to the DAC. |
| DAC | 4-bit R2R ladder on PA2–PA5. |
| Collisions | Each frame, the missile's position is checked against the box of every live invader (16 px wide, 10 px tall). |
| Clock | PLL set to 80 MHz. |

## Repository structure

```
├── keil/
│   └── SpaceInvaders.uvprojx   # Keil project – open this
├── src/
│   ├── SpaceInvaders.c         # Game: sprites, Game_Init, Move, Draw, screens, SysTick/Port F handlers
│   ├── Nokia5110.c             # SSI2 driver for the Nokia 5110: text, bitmaps, frame buffer
│   ├── ADC1SS3.c               # ADC1 sample sequencer 3 on PE5 for the slide pot
│   ├── Sound.c                 # Sound sample tables (shoot, killed, explosion, invader steps) and playback
│   ├── DAC.c                   # 4-bit DAC output on PA2–PA5
│   ├── Timer1.c                # Timer1A periodic interrupt that calls the sound playback routine
│   ├── Systick.c               # 100 ms SysTick interrupt and delay helpers
│   ├── switch.c                # SW1/SW2 setup with edge interrupts
│   ├── PLL.c                   # 80 MHz system clock
│   └── startup.s               # TM4C123 startup code
└── inc/
    ├── Nokia5110.h, ADC1SS3.h, Sound.h, DAC.h,
    ├── Timer1.h, Systick.h, switch.h, PLL.h
    └── tm4c123gh6pm.h          # TM4C123 register definitions
```

---

## Wiring

**Nokia 5110**

| Nokia 5110 | LaunchPad |
|------------|-----------|
| RST | PB2 |
| CE (SSI2Fss) | PB5 |
| DC | PB3 |
| Din (SSI2Tx) | PB7 |
| Clk (SSI2Clk) | PB4 |
| Vcc / Backlight | 3.3 V |
| Gnd | Ground |

**Slide potentiometer:** pin 1 to ground, pin 2 (wiper) to PE5, pin 3 through
a 1 kΩ resistor to 3.3 V.

**DAC:** a 4-bit R2R ladder on PA2 (bit 0, least significant) to PA5 (bit 3).
The ladder output drives the speaker/amplifier input.

**Buttons:** onboard SW1 (PF4) fires, SW2 (PF0) starts the game.

---

## Building

1. Open `keil/SpaceInvaders.uvprojx` in Keil uVision 5 (device TM4C123GH6PM).
   The project compiles the files in `src/` and finds headers in `inc/`;
   build output goes to `keil/Objects/`.
2. In **Options for Target > Debug**, select **Stellaris ICDI**.
3. Build with **F7**, flash with **F8**, then press reset.
