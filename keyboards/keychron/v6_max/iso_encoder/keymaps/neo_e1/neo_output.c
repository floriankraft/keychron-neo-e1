// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "neo_keys.h"
#include "neo_output.h"

typedef struct {
    uint16_t first;
    uint16_t second;
} e1_sequence_t;

_Static_assert(sizeof(e1_sequence_t) == 4, "Unexpected E1 descriptor size");

// The second stroke completes the printable character, even for a dead stroke
// such as Extra + Grave (yen) or Extra + Acute (pound).
#define E1_DESCRIPTOR(id, first, second) [id - NEO_SEQUENCE_FIRST] = {first, second},
static const e1_sequence_t sequences[] = {
    E1_SEQUENCES(E1_DESCRIPTOR)
};
#undef E1_DESCRIPTOR

_Static_assert(ARRAY_SIZE(sequences) == NEO_SEQUENCE_LAST - NEO_SEQUENCE_FIRST + 1, "Incomplete E1 sequence table");

static bool is_dead_stroke(uint16_t keycode) {
    switch (keycode) {
        case DE_CIRC:
        case DE_GRV:
        case DE_ACUT:
        case E1_CARON:
        case E1_CEDILLA:
        case E1_TILDE:
        case E1_EXTRA:
        case E1_RING:
        case E1_STROKE:
        case E1_DOT_ABOVE:
        case E1_DIAERESIS:
        case E1_DOUBLE_ACUTE:
        case E1_HOOK:
        case E1_COMMA_BELOW:
        case E1_OGONEK:
        case E1_DOT_BELOW:
        case E1_MACRON:
        case E1_BREVE:
            return true;
        default:
            return false;
    }
}

bool neo_handle_output_key(uint16_t keycode, bool pressed) {
    bool fixed = keycode >= NEO_SEQUENCE_FIRST && keycode <= NEO_SEQUENCE_LAST;
    if (!fixed && !is_dead_stroke(keycode)) {
        return false;
    }

    // Reject the whole action before entering a native dead-key state.
    if (!pressed || (get_mods() & (MOD_MASK_CTRL | MOD_BIT(KC_LALT) | MOD_MASK_GUI))) {
        return true;
    }

    if (fixed) {
        const e1_sequence_t *sequence = &sequences[keycode - NEO_SEQUENCE_FIRST];
        tap_code16(sequence->first);
        tap_code16(sequence->second);
    } else {
        tap_code16(keycode);
    }
    return true;
}
