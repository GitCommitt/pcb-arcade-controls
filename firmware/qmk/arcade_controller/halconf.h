// ChibiOS HAL: alleen de drivers aanzetten die we gebruiken.
#pragma once

#define HAL_USE_PWM TRUE // WS2812 LED-strip
#define HAL_USE_ADC TRUE // analoge ingangen (joystick-assen)

#include_next <halconf.h>
