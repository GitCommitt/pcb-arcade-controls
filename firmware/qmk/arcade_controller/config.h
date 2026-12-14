// Arcade Controller - STM32F072CBT6
// Pinindeling komt uit de KiCad-PCB (pcb-arcade-controls.kicad_pcb).
#pragma once

/* ---------- WS2812 LED-strip op PA8 (TIM1_CH1, AF2) ----------
 * PA8 gebruikt de hardware-PWM van TIM1 met DMA, zodat de CPU
 * niet bezig is met het timen van de LED-data.
 * TIM1_UP zit op de STM32F072 op DMA1 kanaal 5. */
#define WS2812_PWM_DRIVER PWMD1
#define WS2812_PWM_CHANNEL 1
#define WS2812_PWM_PAL_MODE 2
#define WS2812_PWM_DMA_STREAM STM32_DMA1_STREAM5
#define WS2812_PWM_DMA_CHANNEL 5

/* Op de PCB zit R4 (1k) als pull-up van LED_DATA naar +5V.
 * Daarom moet de pin open-drain zijn: de MCU trekt alleen omlaag,
 * de weerstand trekt omhoog naar 5V (WS2812 wil 5V-logica). */
#define WS2812_EXTERNAL_PULLUP

/* ---------- Joystick (USB gamepad) ----------
 * 32 knoppen zodat elke input ook als gamepadknop kan werken.
 * 4 analoge assen op de ADC-connectors J44-J47 (PA0-PA3). */
#define JOYSTICK_BUTTON_COUNT 32
#define JOYSTICK_AXIS_COUNT 4
