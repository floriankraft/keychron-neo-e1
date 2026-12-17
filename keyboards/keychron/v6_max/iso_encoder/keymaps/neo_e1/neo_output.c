// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "neo_keys.h"
#include "neo_output.h"
#include "neo_state.h"

typedef struct {
    uint16_t first;
    uint16_t second;
} e1_sequence_t;

_Static_assert(sizeof(e1_sequence_t) == 4, "Unexpected E1 descriptor size");

// The second stroke completes the printable character, even for a dead stroke
// such as Extra + Grave (yen) or Extra + Acute (pound).
#define E1_DESCRIPTOR(id, first, second) [id - NEO_SEQUENCE_FIRST] = {first, second},
static const e1_sequence_t sequences[] = {E1_SEQUENCES(E1_DESCRIPTOR)};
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

// QMK owns source layers. Keep only position flags, never copies of actions.
// A local release without a held key belongs to a tap, suppression or retirement.
static matrix_row_t held[MATRIX_ROWS];
static matrix_row_t local_release[MATRIX_ROWS];
static matrix_row_t inverted[MATRIX_ROWS];
static uint8_t      generated_mods;

#define SHORTCUT_MODS (MOD_MASK_CTRL | MOD_BIT(KC_LALT) | MOD_MASK_GUI)

static bool is_letter(uint16_t base) {
    return (base >= KC_A && base <= KC_Z) || base == DE_SS || base == DE_UDIA || base == DE_ODIA || base == DE_ADIA;
}

static bool is_navigation(uint16_t stroke) {
    uint8_t key = QK_MODS_GET_BASIC_KEYCODE(stroke);
    return (key >= KC_ENT && key <= KC_TAB) || (key >= KC_INS && key <= KC_UP);
}

// The only held modified strokes in the compiled layout use Shift or AltGr.
// Undo/Redo use temporary Ctrl through tap_code16 instead.
static uint8_t stroke_mods(uint16_t stroke) {
    if (stroke & QK_LSFT) {
        return MOD_BIT(KC_LSFT);
    }
    return (stroke & QK_RALT) == QK_RALT ? MOD_BIT(KC_RALT) : 0;
}

static uint16_t held_stroke(keypos_t key) {
    uint8_t layer = read_source_layers_cache(key);
    if (inverted[key.row] & (1u << key.col)) {
        layer = layer == E1_BASE ? E1_LAYER_2 : E1_BASE;
    } else if (local_release[key.row] & (1u << key.col)) {
        // Only layer-2 shortcuts replace a compiled stroke with Shift + base.
        return S(keymap_key_to_keycode(E1_BASE, key));
    }
    return keymap_key_to_keycode(layer, key);
}

static void set_generated_mods(uint8_t mods) {
    // QMK clears weak mods on every press, even for an unrelated encoder.
    del_weak_mods(generated_mods & ~mods);
    add_weak_mods(mods);
    if (mods != generated_mods) {
        generated_mods = mods;
        send_keyboard_report();
    }
}

// Retain native modifier and consumer positions only for host changes.
static bool native_host_control(uint16_t code) {
    return IS_MODIFIER_KEYCODE(code) || IS_CONSUMER_KEYCODE(code);
}

static bool host_action(uint16_t code) {
    return native_host_control(code) || IS_BASIC_KEYCODE(code) || IS_QK_MODS(code) || (code >= NEO_SEQUENCE_FIRST && code <= NEO_SEQUENCE_LAST);
}

// The USB wake loop scans the matrix without dispatching its new presses.
// A wake key must be released before its first host action.
void neo_block_wake_keys(void) {
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        for (matrix_row_t bits = matrix_get_row(row); bits; bits &= bits - 1) {
            keypos_t key = {.row = row, .col = __builtin_ctz(bits)};
            if (host_action(keymap_key_to_keycode(layer_switch_get_layer(key), key))) {
                local_release[row] |= 1u << key.col;
            }
        }
    }
}

// A wake key pressed and released entirely inside suspend may have no
// QMK release edge. Drop its marker after normal event processing.
void neo_finish_wake(void) {
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        local_release[row] &= matrix_get_row(row);
    }
}

// One HID report has one modifier mask. Held text owners agree on it.
// Navigation follows physical Shift whenever no text owner takes priority.
void neo_reconcile_output(void) {
    bool navigation = false;
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        for (matrix_row_t bits = held[row]; bits; bits &= bits - 1) {
            keypos_t key    = {.row = row, .col = __builtin_ctz(bits)};
            uint16_t stroke = held_stroke(key);
            if (native_host_control(stroke)) continue;
            if (!is_navigation(stroke)) {
                set_generated_mods(stroke_mods(stroke));
                return;
            }
            navigation = true;
        }
    }
    set_generated_mods(navigation && neo_shift_held() ? MOD_BIT(KC_LSFT) : 0);
}

// A tap borrows the modifier mask. A new held action permanently replaces
// incompatible text owners. Release an identical usage before reusing it.
static void retire_conflicts(uint8_t usage, uint8_t mods, bool temporary) {
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        for (matrix_row_t bits = held[row]; bits; bits &= bits - 1) {
            keypos_t key    = {.row = row, .col = __builtin_ctz(bits)};
            uint16_t stroke = held_stroke(key);
            if (native_host_control(stroke) || ((uint8_t)stroke != usage && (temporary || is_navigation(stroke) || stroke_mods(stroke) == mods))) {
                continue;
            }

            held[row] &= ~(1u << key.col);
            inverted[row] &= ~(1u << key.col);
            local_release[row] |= 1u << key.col;
            unregister_code((uint8_t)stroke);
        }
    }
}

void neo_retire_output(bool send_release) {
    // Send one empty report. Per-key releases could expose the other
    // previously held keys to a newly selected host.
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        local_release[row] |= held[row];
        held[row]     = 0;
        inverted[row] = 0;
    }
    generated_mods = 0;
    if (send_release) {
        clear_keyboard();
    } else {
        // Sending even an empty wireless report can initiate reconnection.
        clear_keys();
        clear_mods();
        clear_weak_mods();
    }
}

static void tap_stroke(uint16_t stroke) {
    retire_conflicts((uint8_t)stroke, 0, true);
    if (generated_mods && generated_mods == stroke_mods(stroke)) {
        // A modified QMK tap would unregister the shared weak bit on key-up.
        tap_code16(QK_MODS_GET_BASIC_KEYCODE(stroke));
    } else {
        set_generated_mods(0);
        tap_code16(stroke);
    }
}

static bool release_output(keypos_t key, uint16_t keycode) {
    matrix_row_t bit   = 1u << key.col;
    bool         local = (local_release[key.row] & bit) && host_action(keycode);
    if (held[key.row] & bit) {
        uint16_t stroke = held_stroke(key);
        held[key.row] &= ~bit;
        inverted[key.row] &= ~bit;
        if (local || IS_QK_MODS(keycode)) {
            unregister_code((uint8_t)stroke);
            local = true;
        }
    }
    local_release[key.row] &= ~bit;
    return local;
}

bool neo_handle_output_key(uint16_t keycode, keyrecord_t *record, bool suspended) {
    // Restore cleared weak bits before any release, tap or forwarded event.
    add_weak_mods(generated_mods);
    if (!IS_KEYEVENT(record->event)) {
        return false;
    }

    keypos_t key = record->event.key;
    if (!record->event.pressed) {
        bool local = release_output(key, keycode);
        if (local) {
            neo_reconcile_output();
        }
        return local;
    }

    matrix_row_t bit = 1u << key.col;
    if ((suspended || (local_release[key.row] & bit)) && host_action(keycode)) {
        local_release[key.row] |= bit;
        return true;
    }
    local_release[key.row] &= ~bit;
    if (native_host_control(keycode)) {
        held[key.row] |= bit;
        if (IS_CONSUMER_KEYCODE(keycode)) return false;
        // Never carry generated AltGr or Caps-derived Shift into a shortcut.
        retire_conflicts(keycode, neo_shift_held() ? MOD_BIT(KC_LSFT) : 0, false);
        neo_reconcile_output();
        return false;
    }

    uint8_t layer    = read_source_layers_cache(key);
    bool    shortcut = get_mods() & SHORTCUT_MODS;
    bool    dead     = is_dead_stroke(keycode);
    bool    edit     = keycode == C(DE_Z) || keycode == C(DE_Y);
    bool    fixed    = keycode >= NEO_SEQUENCE_FIRST && keycode <= NEO_SEQUENCE_LAST;

    // Resolve shortcuts before testing fixed actions: Shift+3 normally
    // produces per mille, but Ctrl+Shift+3 needs the base digit.
    if (shortcut && layer == E1_LAYER_2 && !dead && (fixed || IS_QK_MODS(keycode) || IS_BASIC_KEYCODE(keycode))) {
        keycode = S(keymap_key_to_keycode(E1_BASE, key));
        local_release[key.row] |= bit;
    } else if (fixed || dead || edit) {
        local_release[key.row] |= bit;
        if (edit || !shortcut) {
            if (fixed) {
                const e1_sequence_t *sequence = &sequences[keycode - NEO_SEQUENCE_FIRST];
                tap_stroke(sequence->first);
                tap_stroke(sequence->second);
            } else {
                tap_stroke(keycode);
            }
            neo_reconcile_output();
        }
        return true;
    } else if (!IS_BASIC_KEYCODE(keycode) && !IS_QK_MODS(keycode)) {
        return false;
    } else if (shortcut && stroke_mods(keycode) == MOD_BIT(KC_RALT)) {
        local_release[key.row] |= bit;
        return true;
    } else if (!shortcut && neo_caps_locked() && (layer == E1_BASE || layer == E1_LAYER_2) && is_letter(keymap_key_to_keycode(E1_BASE, key))) {
        inverted[key.row] |= bit;
        local_release[key.row] |= bit;
        keycode = held_stroke(key);
    }

    uint8_t mods = is_navigation(keycode) && neo_shift_held() ? MOD_BIT(KC_LSFT) : stroke_mods(keycode);
    retire_conflicts((uint8_t)keycode, mods, false);
    held[key.row] |= bit;
    neo_reconcile_output();
    if ((local_release[key.row] & bit) || IS_QK_MODS(keycode)) {
        register_code((uint8_t)keycode);
        return true;
    }
    return false;
}
