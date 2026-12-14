// ChibiOS MCU-config: timer en ADC van de STM32F072 inschakelen.
#pragma once

#include_next <mcuconf.h>

#undef STM32_PWM_USE_TIM1
#define STM32_PWM_USE_TIM1 TRUE // TIM1_CH1 = PA8 = LED_DATA

#undef STM32_ADC_USE_ADC1
#define STM32_ADC_USE_ADC1 TRUE // PA0-PA3 = ADC0-ADC3
