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

// Interim build. Only the encoder press is assigned. All other positions
// are zero-initialized to KC_NO, including the reserved NEO-DE group.
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [DE_BASE]             = {[0][13] = KC_MUTE},
    [DE_LAYER_2]          = {[0][13] = KC_MUTE},
    [DE_LAYER_3]          = {[0][13] = KC_MUTE},
    [DE_LAYER_4]          = {[0][13] = KC_MUTE},
    [DE_MANUFACTURER]     = {[0][13] = UG_TOGG},
    [DE_LAYER_6_RESERVED] = {[0][13] = KC_MUTE},
    [DE_PSEUDO]           = {[0][13] = KC_MUTE},
    [DE_TRIPLE]           = {[0][13] = KC_MUTE},
    [E1_BASE]             = {[0][13] = KC_MUTE},
    [E1_LAYER_2]          = {[0][13] = KC_MUTE},
    [E1_LAYER_3]          = {[0][13] = KC_MUTE},
    [E1_LAYER_4]          = {[0][13] = KC_MUTE},
    [E1_LAYER_5]          = {[0][13] = UG_TOGG},
    [E1_LAYER_6]          = {[0][13] = KC_MUTE},
    [E1_PSEUDO]           = {[0][13] = KC_MUTE},
    [E1_TRIPLE]           = {[0][13] = KC_MUTE},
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
