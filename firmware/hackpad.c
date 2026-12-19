// Copyright 2025
// SPDX-License-Identifier: GPL-2.0-or-later

#include "quantum.h"
#include "color.h"

#define HP_LED_COUNT 4
#define HP_LED_HUE_SPACING (256 / HP_LED_COUNT)
#define HP_LED_FRAME_MS 20
#define HP_LED_CYCLE_MS 8000

void keyboard_post_init_kb(void) {
    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    rgblight_set();

    keyboard_post_init_user();
}

void housekeeping_task_kb(void) {
    static uint16_t last_frame = 0;

    if (timer_elapsed(last_frame) < HP_LED_FRAME_MS) {
        return;
    }
    last_frame = timer_read();

    uint32_t phase = timer_read32() % HP_LED_CYCLE_MS;
    uint8_t  base  = (uint8_t)((phase * 256U) / HP_LED_CYCLE_MS);

    uint8_t val = rgblight_get_val();

    for (uint8_t i = 0; i < HP_LED_COUNT; i++) {
        hsv_t hsv = {
            .h = (uint8_t)(base + i * HP_LED_HUE_SPACING),
            .s = 255,
            .v = val,
        };
        rgb_t rgb = hsv_to_rgb(hsv);
        rgblight_setrgb_at(rgb.r, rgb.g, rgb.b, i);
    }
}
