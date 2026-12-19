// Copyright 2026 Daan Pronk
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * Testlayout: elke input stuurt een eigen toets (A t/m Z en 1 t/m 6)
     *
     *           1   2   3   4   5   6   7   8
     *         ┌───┬───┬───┬───┬───┬───┬───┬───┐
     * P1 JOY  │ A │ B │ C │ D │ E │ F │ G │ H │
     *         ├───┼───┼───┼───┼───┼───┼───┼───┤
     * P1 BTN  │ I │ J │ K │ L │ M │ N │ O │ P │
     *         ├───┼───┼───┼───┼───┼───┼───┼───┤
     * P2 JOY  │ Q │ R │ S │ T │ U │ V │ W │ X │
     *         ├───┼───┼───┼───┼───┼───┼───┼───┤
     * P2 BTN  │ Y │ Z │ 1 │ 2 │ 3 │ 4 │ 5 │ 6 │
     *         └───┴───┴───┴───┴───┴───┴───┴───┘
     */
    [0] = LAYOUT(
        KC_A, KC_B, KC_C, KC_D, KC_E, KC_F, KC_G, KC_H,
        KC_I, KC_J, KC_K, KC_L, KC_M, KC_N, KC_O, KC_P,
        KC_Q, KC_R, KC_S, KC_T, KC_U, KC_V, KC_W, KC_X,
        KC_Y, KC_Z, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6
    )
};

