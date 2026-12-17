// Arcade Controller - keyboard-niveau code (geldt voor elke keymap)
#include QMK_KEYBOARD_H

/* Analoge assen op de ADC-connectors.
 * QMK leest de ADC hier 10-bit uit (0-1023), dus 512 is het midden.
 * Pas low/rest/high aan na het meten van je echte joystick/potmeter.
 *   JOYSTICK_AXIS_IN(pin, low, rest, high)                     */
joystick_config_t joystick_axes[JOYSTICK_AXIS_COUNT] = {
    JOYSTICK_AXIS_IN(A0, 0, 512, 1023), // J44 ADC0 -> X
    JOYSTICK_AXIS_IN(A1, 0, 512, 1023), // J45 ADC1 -> Y
    JOYSTICK_AXIS_IN(A2, 0, 512, 1023), // J46 ADC2 -> Z
    JOYSTICK_AXIS_IN(A3, 0, 512, 1023), // J47 ADC3 -> Rx
};
