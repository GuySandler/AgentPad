// Copyright 2025
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(KC_A, KC_S, KC_W, KC_D),
};

#define GREETING "Hello World"
#define GREETING_LEN (sizeof(GREETING) - 1)

bool oled_task_user(void) {
    oled_set_cursor((OLED_DISPLAY_WIDTH - GREETING_LEN * OLED_FONT_WIDTH) / 2, 1);
    oled_write_P(PSTR(GREETING), false);

    return false;
}
