// Copyright 2025 EPOMAKER (@Epomaker)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "rgb_record/rgb_record.h"

static const int LED_TOTAL = 68;
static const uint8_t GAME_LED_IDS[] = {41, 47, 48, 49, /* these are o k l ; */ 36, 52, 53 /* these are end, pgup, pgdn */};

// Add this near the top of your keymap.c file, after includes
// static bool last_charging_state = false;
// static bool rgb_initialized = false;
static uint32_t last_charging_check = 0;

enum layers {
    _BL = 0,
    _FL,
    _MBL,
    _MFL,
    GAME
};

#define ______ HS_BLACK

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_BL] = LAYOUT( /* Win Base */
        QK_GESC,  KC_1,     KC_2,     KC_3,     KC_4,     KC_5,               KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC, KC_MUTE,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,               KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS, KC_PGUP,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,               KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_ENT,            KC_PGDN,
        KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,               KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,  KC_UP,   KC_END,
        KC_LCTL,  KC_LCMD,  KC_LALT,  KC_SPC,                                 KC_SPC,   KC_RALT,  MO(_FL),  KC_RCTL,                      KC_LEFT,  KC_DOWN, KC_RGHT),

    [_FL] = LAYOUT( /* Win Function */
        KC_GRV,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,              KC_F6,    KC_F7,    KC_F8,    KC_F9,     KC_F10,   KC_F11,  KC_F12,   EE_CLR,   KC_MUTE,
        RM_NEXT,  KC_BT1,   KC_BT2,   KC_BT3,   KC_2G4,   KC_T,               KC_Y,     KC_U,     KC_I,     KC_O,      KC_P,     RM_HUED, RM_HUEU,  KC_BSLS,  KC_INS,
        KC_CAPS,  KC_A,     TO(_MBL), KC_D,     KC_F,     KC_G,               KC_H,     KC_J,     KC_K,     KC_L,      RM_SATD,  RM_SATU, KC_ENT,             KC_HOME,
        KC_LSFT,  KC_Z,     RM_TOGG,  KC_C,     KC_V,     HS_BATQ,            NK_TOGG,  KC_M,     KC_COMM,  KC_DOT,    KC_SLSH,           KC_RSFT,  RM_VALU,  KC_END,
        KC_FILP,  GU_TOGG,  KC_LALT,  KC_BATQ,                                KC_SPC,   TG(GAME), KC_NO,    KC_RCTL,                      RM_SPDD,  RM_VALD,  RM_SPDU),

    [_MBL] = LAYOUT( /* Mac Base */
        QK_GESC,  KC_1,     KC_2,     KC_3,     KC_4,     KC_5,               KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,  KC_EQL,   KC_BSPC, KC_MUTE,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,               KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_LBRC,  KC_RBRC,  KC_BSLS, KC_PGUP,
        KC_CAPS,  KC_A,     KC_S,     KC_D,     KC_F,     KC_G,               KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,  KC_QUOT,  KC_ENT,            KC_PGDN,
        KC_LSFT,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,               KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,            KC_RSFT,  KC_UP,   KC_END,
        KC_LCMD,  KC_LCTL,  KC_LALT,  KC_SPC,                                 KC_SPC,   KC_RALT,  MO(_MFL), KC_RCTL,                      KC_LEFT,  KC_DOWN, KC_RGHT),

    [_MFL] = LAYOUT( /* Mac Function */
        KC_GRV,   KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,              KC_F6,    KC_F7,    KC_F8,    KC_F9,     KC_F10,   KC_F11,  KC_F12,   EE_CLR,   KC_MUTE,
        RM_NEXT,  KC_BT1,   KC_BT2,   KC_BT3,   KC_2G4,   KC_T,               KC_Y,     KC_U,     KC_I,     KC_O,      KC_P,     RM_HUED, RM_HUEU,  KC_BSLS,  KC_INS,
        KC_CAPS,  TO(_BL),  KC_S,     KC_D,     KC_F,     KC_G,               KC_H,     KC_J,     KC_K,     KC_L,      RM_SATD,  RM_SATU, KC_ENT,             KC_HOME,
        KC_LSFT,  KC_Z,     RM_TOGG,  KC_C,     KC_V,     HS_BATQ,            NK_TOGG,  KC_M,     KC_COMM,  KC_DOT,    KC_SLSH,           KC_RSFT,  RM_VALU,  KC_END,
        KC_FILP,  KC_LALT,  KC_LGUI,  KC_BATQ,                                KC_SPC,   TG(GAME), KC_NO,    KC_RCTL,                      RM_SPDD,  RM_VALD,  RM_SPDU),

    [GAME] = LAYOUT( /* Game */
        _______,  _______,  _______,  _______,  _______,  _______,            _______,  KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,     KC_B,     _______,
        _______,  _______,  _______,  _______,  _______,  _______,            _______,  KC_R,     KC_E,     KC_W,     KC_Q,     KC_TAB,   KC_B,     _______,  _______,
        _______,  _______,  _______,  _______,  _______,  _______,            KC_G,     KC_F,     KC_A,     KC_S,     KC_D,     _______,  _______,            _______,
        _______,  _______,  _______,  _______,  _______,  _______,            _______,  KC_M,     KC_X,     KC_V,     KC_LCTL,            KC_LSFT,  _______,  _______,
        _______,  _______,  _______,  _______,                                _______,  _______,  MO(_FL),  KC_LCTL,                      _______,  _______,  _______),

};


#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [0] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [1] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [2] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [3] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [4] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
};
#endif
// clang-format on

bool is_keyboard_master(void) {
    gpio_set_pin_input(SPLIT_HAND_PIN);
    return gpio_read_pin(SPLIT_HAND_PIN);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Custom keymap code here
    return true;
}

void set_game_leds(void) {

    // for (uint8_t i = 0; i < LED_TOTAL; i++) {
    //     rgb_matrix_set_color(i, 0, 0, 0);
    // }

    for (uint8_t i = 0; i < 7; i++) {
        HSV hsv = { 0, 255, 120 }; //rgb_matrix_get_val() };
        RGB rgb = hsv_to_rgb(hsv);
        rgb_matrix_set_color(GAME_LED_IDS[i], rgb.r, rgb.g, rgb.b);
    }
}

bool rgb_matrix_indicators_user(void) {

    // For checking led numbers
    // rgb_matrix_set_color(led_index, 255, 255, 255);

    if (IS_LAYER_ON(GAME)) {
        set_game_leds();
    }

    return true;
}

/*
 * FIX 2: Guard RGB mode changes to only fire when the power source changes.
 * Changed from: unconditionally calling rgb_matrix_mode_noeeprom() and
 *   rgb_matrix_sethsv_noeeprom() every 500ms. Each call resets animation
 *   state, triggers a full LED chain re-render, and an extra SPI flush on
 *   the split keyboard. This created bursts of SPI activity that competed
 *   with the split serial UART for MCU time, contributing to lockups.
 *   On the slave half, wireless_get_current_devs() may not match the
 *   master, causing erratic mode switching.
 * Changed to: track last-known device state and only apply RGB changes
 *   when it transitions between USB and wireless (or on first run).
 */
static uint8_t last_power_devs = 0xFF; // impossible initial value forces first-run update

void update_rgb_based_on_power(void) {
    uint8_t current_devs = wireless_get_current_devs();
    bool is_usb = (current_devs == DEVS_USB);
    bool was_usb = (last_power_devs == DEVS_USB);

    // Only update when the power source actually changes (or first run)
    if (last_power_devs != 0xFF && is_usb == was_usb) {
        return;
    }
    last_power_devs = current_devs;

    if (is_usb) {
        // USB/Charging: jellybean_raindrops
        rgb_matrix_mode_noeeprom(RGB_MATRIX_JELLYBEAN_RAINDROPS);
        rgb_matrix_sethsv_noeeprom(250, 255, 50);
        rgb_matrix_set_speed_noeeprom(100);
    } else {
        // Battery: solid_color, red
        // rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
        // rgb_matrix_sethsv_noeeprom(0, 255, 50);
    }
}

// Add this to periodically check charging state
void housekeeping_task_user(void) {
    // Check charging state every 500ms to avoid checking too frequently
    if (timer_elapsed32(last_charging_check) > 500) {
        last_charging_check = timer_read32();
        update_rgb_based_on_power();
    }
}

// Apply on keyboard initialization
void keyboard_post_init_user(void) {
    // Wait a bit for split communication to stabilize
    wait_ms(500);
    update_rgb_based_on_power();
}
