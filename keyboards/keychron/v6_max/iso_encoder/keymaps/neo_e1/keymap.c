// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "neo_keys.h"

_Static_assert(__builtin_types_compatible_p(layer_state_t, uint16_t), "Expected 16-bit layer state");
_Static_assert(__builtin_types_compatible_p(__typeof__(&default_layer_state_set_modules), uint16_t (*)(uint16_t)), "Check isolated translation hook");
_Static_assert(DE_BASE == 0 && DE_LAYER_3 == 2 && E1_BASE == 8 && NEO_LAYER_COUNT == 16, "Check default-layer translation");
_Static_assert(NUM_ENCODERS == 1 && KC_NO == 0, "Check foundation matrix defaults");

_Static_assert(E1_BASE - DE_BASE == 8, "Unexpected E1_BASE offset");
_Static_assert(E1_LAYER_2 - DE_LAYER_2 == 8, "Unexpected E1_LAYER_2 offset");
_Static_assert(E1_LAYER_3 - DE_LAYER_3 == 8, "Unexpected E1_LAYER_3 offset");
_Static_assert(E1_LAYER_4 - DE_LAYER_4 == 8, "Unexpected E1_LAYER_4 offset");
_Static_assert(E1_LAYER_5 - DE_MANUFACTURER == 8, "Unexpected E1_LAYER_5 offset");
_Static_assert(E1_LAYER_6 - DE_LAYER_6_RESERVED == 8, "Unexpected E1_LAYER_6 offset");
_Static_assert(E1_PSEUDO - DE_PSEUDO == 8, "Unexpected E1_PSEUDO offset");
_Static_assert(E1_TRIPLE - DE_TRIPLE == 8, "Unexpected E1_TRIPLE offset");

// Interim matrix. Unimplemented positions initialize to KC_NO on every layer.
#define NEO_MATRIX(press, tab) { \
    [0][13] = press, [2][0] = tab, \
    [3][0] = NEO_LM3, [3][12] = NEO_RM3, \
    [4][0] = NEO_LSFT, [4][12] = NEO_RSFT, \
    [4][1] = NEO_LM4, [5][10] = NEO_RM4 \
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [DE_BASE]             = NEO_MATRIX(KC_MUTE, KC_NO),
    [DE_LAYER_2]          = NEO_MATRIX(KC_MUTE, KC_NO),
    [DE_LAYER_3]          = NEO_MATRIX(KC_MUTE, KC_NO),
    [DE_LAYER_4]          = NEO_MATRIX(KC_MUTE, KC_NO),
    [DE_MANUFACTURER]     = NEO_MATRIX(UG_TOGG, NEO_TAB_LOCK),
    [DE_LAYER_6_RESERVED] = NEO_MATRIX(KC_MUTE, KC_NO),
    [DE_PSEUDO]           = NEO_MATRIX(KC_MUTE, KC_NO),
    [DE_TRIPLE]           = NEO_MATRIX(KC_MUTE, NEO_TAB_LOCK),
    [E1_BASE]             = NEO_MATRIX(KC_MUTE, KC_NO),
    [E1_LAYER_2]          = NEO_MATRIX(KC_MUTE, KC_NO),
    [E1_LAYER_3]          = NEO_MATRIX(KC_MUTE, KC_NO),
    [E1_LAYER_4]          = NEO_MATRIX(KC_MUTE, KC_NO),
    [E1_LAYER_5]          = NEO_MATRIX(UG_TOGG, NEO_TAB_LOCK),
    [E1_LAYER_6]          = NEO_MATRIX(KC_MUTE, KC_NO),
    [E1_PSEUDO]           = NEO_MATRIX(KC_MUTE, KC_NO),
    [E1_TRIPLE]           = NEO_MATRIX(KC_MUTE, NEO_TAB_LOCK),
};

const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][2] = {
    [DE_BASE]             = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [DE_LAYER_2]          = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [DE_LAYER_3]          = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [DE_LAYER_4]          = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [DE_MANUFACTURER]     = {ENCODER_CCW_CW(UG_VALD, UG_VALU)},
    [DE_LAYER_6_RESERVED] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [DE_PSEUDO]           = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [DE_TRIPLE]           = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [E1_BASE]             = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [E1_LAYER_2]          = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [E1_LAYER_3]          = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [E1_LAYER_4]          = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [E1_LAYER_5]          = {ENCODER_CCW_CW(UG_VALD, UG_VALU)},
    [E1_LAYER_6]          = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [E1_PSEUDO]           = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [E1_TRIPLE]           = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
};

_Static_assert(ARRAY_SIZE(keymaps) == NEO_LAYER_COUNT, "Missing compiled layers");
_Static_assert(ARRAY_SIZE(encoder_map) == NEO_LAYER_COUNT, "Missing encoder layers");
