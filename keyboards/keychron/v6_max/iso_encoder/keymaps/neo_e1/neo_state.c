// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "neo_keys.h"
#include "neo_state.h"

// Zero-initialized at reset. DIP readings must never reset held keys or locks.
static struct {
    uint8_t physical_modifiers;
    bool    caps_lock;
    bool    mod4_lock;
} neo;

#define MODIFIER_BIT(key) (1u << ((key) - NEO_LSFT))
enum {
    SHIFT_PAIR = MODIFIER_BIT(NEO_LSFT) | MODIFIER_BIT(NEO_RSFT),
    MOD3_PAIR  = MODIFIER_BIT(NEO_LM3) | MODIFIER_BIT(NEO_RM3),
    MOD4_PAIR  = MODIFIER_BIT(NEO_LM4) | MODIFIER_BIT(NEO_RM4),
};
_Static_assert(NEO_RM4 - NEO_LSFT == 5, "Expected six contiguous modifier keycodes");

bool neo_physical_triple_held(void) {
    return (neo.physical_modifiers & SHIFT_PAIR) && (neo.physical_modifiers & MOD3_PAIR) && (neo.physical_modifiers & MOD4_PAIR);
}

bool neo_shift_held(void) {
    return neo.physical_modifiers & SHIFT_PAIR;
}

bool neo_caps_locked(void) {
    return neo.caps_lock;
}

bool neo_mod4_locked(void) {
    return neo.mod4_lock;
}

void neo_apply_overlay(void) {
    // Relative layer indices in binary order (effective Mod4, Mod3, Shift).
    static const uint8_t offsets[] = {
        DE_BASE, DE_LAYER_2, DE_LAYER_3, DE_MANUFACTURER,
        DE_LAYER_4, DE_PSEUDO, DE_LAYER_6_RESERVED, DE_TRIPLE,
    };
    bool shift = neo.physical_modifiers & SHIFT_PAIR;
    bool mod3  = neo.physical_modifiers & MOD3_PAIR;
    bool mod4  = neo.physical_modifiers & MOD4_PAIR;
    uint8_t offset = offsets[((mod4 ^ neo.mod4_lock) << 2) | (mod3 << 1) | shift];
    uint8_t base   = default_layer_state == (1u << E1_BASE) ? E1_BASE : DE_BASE;
    layer_state_t desired = offset ? 1u << (base + offset) : 0;
    if (desired != layer_state) {
        layer_state_set(desired);
    }
}

static bool chord_completed(uint8_t previous, uint8_t pair) {
    return (previous & pair) != pair && (neo.physical_modifiers & pair) == pair;
}

bool neo_handle_state_key(uint16_t keycode, bool pressed) {
    if (keycode == NEO_TAB_LOCK) {
        if (pressed) {
            neo.mod4_lock = !neo.mod4_lock;
        }
    } else if (keycode >= NEO_LSFT && keycode <= NEO_RM4) {
        uint8_t previous = neo.physical_modifiers;
        uint8_t bit      = MODIFIER_BIT(keycode);
        neo.physical_modifiers = pressed ? previous | bit : previous & ~bit;
        if (chord_completed(previous, SHIFT_PAIR)) {
            neo.caps_lock = !neo.caps_lock;
        }
        if (chord_completed(previous, MOD4_PAIR)) {
            neo.mod4_lock = !neo.mod4_lock;
        }
    } else {
        return false;
    }

    neo_apply_overlay();
    return true;
}

// Rebuild the six bits without synthesizing lock edges. The matrix is empty
// after MCU wake, whereas USB resume can retain physical holds.
void neo_sync_physical_modifiers(void) {
    neo.physical_modifiers = 0;
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        for (matrix_row_t bits = matrix_get_row(row); bits; bits &= bits - 1) {
            keypos_t key  = {.row = row, .col = __builtin_ctz(bits)};
            uint16_t code = keymap_key_to_keycode(DE_BASE, key);
            if (code >= NEO_LSFT && code <= NEO_RM4) {
                neo.physical_modifiers |= MODIFIER_BIT(code);
            }
        }
    }
    neo_apply_overlay();
}
