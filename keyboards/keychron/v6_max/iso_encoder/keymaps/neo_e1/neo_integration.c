// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "wireless.h"
#include "neo_state.h"

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (neo_handle_state_key(keycode, record->event.pressed)) {
        // Consumed edges bypass Keychron's normal wireless activity handling.
        process_record_wireless(KC_NO, record);
        return false;
    }
    return true;
}

bool dip_switch_update_mask_user(uint32_t state) {
    // The board has already committed the translated default layer.
    neo_apply_overlay();
    return true;
}
