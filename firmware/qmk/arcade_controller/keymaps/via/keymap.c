// Arcade Controller - VIA keymap (zelfde lagen als default, aanpasbaar in VIA)
//
// Laag 0 (BASE):    toetsenbord, MAME-standaardtoetsen. Speler 1 = joystick + 6 knoppen.
// Laag 1 (GAMEPAD): elke input is een USB-gamepadknop (aan/uit via FN + P2 Extra 1).
// Laag 2 (FN):      ingedrukt houden met P1 Extra 1 -> muis, media, LED, bootloader.
#include QMK_KEYBOARD_H

enum layers { _BASE, _GAMEPAD, _FN };

// Volgorde in LAYOUT = matrixvolgorde:
//   rij 0: P1 Up, Down, Left, Right, Start, Coin, Extra1, Extra2
//   rij 1: P1 Button 1-8
//   rij 2: P2 Up, Down, Left, Right, Start, Coin, Extra1, Extra2
//   rij 3: P2 Button 1-8
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_UP,   KC_DOWN, KC_LEFT, KC_RGHT, KC_1,    KC_5,    MO(_FN), KC_ESC,
        KC_LCTL, KC_LALT, KC_SPC,  KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,
        KC_R,    KC_F,    KC_D,    KC_G,    KC_2,    KC_6,    KC_P,    KC_TAB,
        KC_A,    KC_S,    KC_Q,    KC_W,    KC_I,    KC_K,    KC_J,    KC_L
    ),
    [_GAMEPAD] = LAYOUT(
        JS_0,    JS_1,    JS_2,    JS_3,    JS_4,    JS_5,    MO(_FN), JS_6,
        JS_7,    JS_8,    JS_9,    JS_10,   JS_11,   JS_12,   JS_13,   JS_14,
        JS_15,   JS_16,   JS_17,   JS_18,   JS_19,   JS_20,   JS_21,   JS_22,
        JS_23,   JS_24,   JS_25,   JS_26,   JS_27,   JS_28,   JS_29,   JS_30
    ),
    [_FN] = LAYOUT(
        MS_UP,   MS_DOWN, MS_LEFT, MS_RGHT, UG_TOGG, UG_NEXT, _______, QK_BOOT,
        MS_BTN1, MS_BTN2, KC_MPLY, KC_MUTE, KC_VOLD, KC_VOLU, KC_MPRV, KC_MNXT,
        UG_HUEU, UG_HUED, UG_SATU, UG_SATD, UG_VALU, UG_VALD, TG(_GAMEPAD), _______,
        _______, _______, _______, _______, _______, _______, _______, _______
    )
};
