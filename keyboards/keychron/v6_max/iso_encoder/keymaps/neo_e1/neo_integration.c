// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "keychron_common.h"
#include "wireless.h"
#include "transport.h"
#include "usb_device_state.h"
#include "backlit_indicator.h"
#include "indicator.h"
#include "bat_level_animation.h"
#include "battery.h"
#include "factory_test.h"
#include "neo_keys.h"
#include "neo_state.h"
#include "neo_output.h"

static transport_t           last_transport;
static wt_state_t            last_wireless;
static uint8_t               bluetooth_slot;
static bool                  wireless_boundary;
static bool                  mcu_sleeping;
static usb_configure_state_t usb_state;
static bool                  usb_boundary;
static bool                  usb_resume;

static bool usb_suspended(void) {
    return get_transport() == TRANSPORT_USB && usb_state == USB_DEVICE_STATE_SUSPEND;
}

// Keychron owns the timer, completion and diagnostic mode. Keep the
// candidate down until its cached release, even after cancellation.
static uint16_t armed_operation;
static uint8_t  candidates_down;

static void factory_input(uint16_t code, bool pressed) {
    keyrecord_t input = {.event.pressed = pressed};
    process_record_factory_test(code, &input);
}

static void clear_recognition(void) {
    // Drop Fn first. Ordinary J and Z can also set recognition bits.
    factory_input(FN_KEY_3, false);
    factory_input(FN_J_KEY, false);
    factory_input(FN_Z_KEY, false);
    factory_input(BL_CYCLE_KEY, false);
    factory_input(BL_TRIG_KEY, false);
}

static void cancel_maintenance(void) {
    if (armed_operation) {
        clear_recognition();
        armed_operation = KC_NO;
    }
}

static bool protected_triple(void) {
    uint8_t triple = default_layer_state == (1u << E1_BASE) ? E1_TRIPLE : DE_TRIPLE;
    return layer_state == (1u << triple) && neo_physical_triple_held() && !neo_mod4_locked();
}

static bool isolated_candidate(uint16_t candidate) {
    // Inspect the entire debounced scan, including blanks and simultaneous
    // presses that have not yet reached process_record_user.
    bool down = false;
    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        for (matrix_row_t bits = matrix_get_row(row); bits; bits &= bits - 1) {
            keypos_t key  = {.row = row, .col = __builtin_ctz(bits)};
            uint16_t code = keymap_key_to_keycode(DE_TRIPLE, key);
            if (code == candidate) {
                down = true;
            } else if (code < NEO_LSFT || code > NEO_RM4) {
                return false;
            }
        }
    }
    return down;
}

static bool handle_maintenance(uint16_t code, bool pressed) {
    // Any non-modifier edge (including encoder input) breaks the hold.
    cancel_maintenance();
    if (code < NEO_RESET_HOLD || code > NEO_LIGHT_EXIT) return false;

    bool eligible = protected_triple() && !usb_suspended() && !usb_resume && !mcu_sleeping;
    if (code == NEO_LIGHT_CYCLE || code == NEO_LIGHT_EXIT) {
        if (pressed && eligible) {
            uint16_t control = code == NEO_LIGHT_CYCLE ? BL_CYCLE_KEY : BL_TRIG_KEY;
            factory_input(control, true);
            factory_input(control, false);
        }
        return true;
    }

    uint8_t bit = 1u << (code - NEO_RESET_HOLD);
    if (!pressed) {
        candidates_down &= ~bit;
        return true;
    }
    bool fresh = !candidates_down;
    candidates_down |= bit;
    if (!fresh || !eligible || !isolated_candidate(code)) return true;

    bool reset = code == NEO_RESET_HOLD;
    // The native renderer returns false while diagnostic lighting is active.
    // Replaying the lighting pair then would immediately cycle and exit.
    if (!reset && !factory_test_indicator()) return true;
    clear_recognition();
    armed_operation = code;
    factory_input(FN_KEY_3, true);
    factory_input(reset ? FN_J_KEY : BL_CYCLE_KEY, true);
    factory_input(reset ? FN_Z_KEY : BL_TRIG_KEY, true);
    return true;
}

void keyboard_post_init_user(void) {
    last_transport = get_transport();
    last_wireless  = wireless_get_state();
    usb_state      = usb_device_state_get_configure_state();
    neo_apply_overlay();
}

// ChibiOS delivers USB changes through its event queue. Do no report I/O
// from wake callbacks. Reconcile before new input or in housekeeping.
void notify_usb_device_state_change_user(struct usb_device_state state) {
    if (state.configure_state == usb_state) return;
    usb_state = state.configure_state;
    if (get_transport() != TRANSPORT_USB) return;
    cancel_maintenance();
    // The manufacturer wake loop can send a report before housekeeping.
    if (usb_suspended()) neo_retire_output(false);
    usb_boundary = true;
}

void suspend_wakeup_init_user(void) {
    if (get_transport() == TRANSPORT_USB || get_transport() != last_transport) cancel_maintenance();
    if (get_transport() == TRANSPORT_USB) {
        neo_block_wake_keys();
        usb_boundary = true;
        usb_resume   = true;
    }
}

static void finish_usb_boundary(void) {
    if (!usb_boundary) return;
    if (get_transport() == TRANSPORT_USB) {
        neo_retire_output(usb_state == USB_DEVICE_STATE_CONFIGURED);
        if (usb_resume) neo_sync_physical_modifiers();
    }
    usb_boundary = false;
}

// Remember intermediate events even if several arrive in one wireless task.
// Keychron owns the disconnect/reset hooks and clears reports on connection.
static void wireless_event_boundary(void) {
    if (get_transport() & TRANSPORT_WIRELESS) wireless_boundary = true;
}

void wireless_enter_reconnecting_kb(uint8_t host_idx) {
    wireless_event_boundary();
}

void wireless_enter_discoverable_kb(uint8_t host_idx) {
    wireless_event_boundary();
}

void wireless_enter_connected_kb(uint8_t host_idx) {
    if (get_transport() == TRANSPORT_BLUETOOTH) bluetooth_slot = host_idx;
    wireless_event_boundary();
}

void wireless_enter_sleep_kb(void) {
    wireless_event_boundary();
}

static void reconcile_transport(void) {
    transport_t transport = get_transport();
    wt_state_t  state     = wireless_get_state();
    if (transport != last_transport || ((transport & TRANSPORT_WIRELESS) && (wireless_boundary || state != last_wireless))) {
        cancel_maintenance();
        // Transport changes and connection establishment already clear the
        // old report in Keychron. Never send old keys to the new host.
        neo_retire_output(false);
    }
    if (transport != TRANSPORT_BLUETOOTH) bluetooth_slot = 0;
    last_transport    = transport;
    last_wireless     = state;
    wireless_boundary = false;
}

void wireless_post_task(void) {
    reconcile_transport();
    // Last check before Keychron runs factory_test_task().
    if (armed_operation && (!protected_triple() || !isolated_candidate(armed_operation))) cancel_maintenance();
}

void housekeeping_task_user(void) {
    // The USB wake loop can switch transports after wireless_post_task.
    if (get_transport() != last_transport) reconcile_transport();
    finish_usb_boundary();
    if (usb_resume) {
        neo_finish_wake();
        usb_resume = false;
    }
}

void lpm_pre_enter_low_power(void) {
    cancel_maintenance();
    mcu_sleeping = true;
    neo_retire_output(false);
}

void lpm_post_wakeup(void) {
    // The manufacturer has reinitialized the matrix and forced a DIP read.
    neo_sync_physical_modifiers();
    mcu_sleeping = false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    finish_usb_boundary();
    bool pressed     = record->event.pressed;
    bool modifier    = keycode >= NEO_LSFT && keycode <= NEO_RM4;
    bool maintenance = !modifier && handle_maintenance(keycode, pressed);
    if (pressed && keycode >= BT_HST1 && keycode <= BT_HST3 && get_transport() == TRANSPORT_BLUETOOTH) {
        uint8_t slot = keycode - BT_HST1 + 1;
        if (slot != bluetooth_slot) {
            neo_retire_output(wireless_get_state() == WT_CONNECTED);
            bluetooth_slot = slot;
        }
    }
    bool internal = maintenance || neo_handle_state_key(keycode, pressed);
    if (internal) {
        if (armed_operation && !protected_triple()) cancel_maintenance();
        neo_reconcile_output();
    }
    if (internal || neo_handle_output_key(keycode, record, usb_suspended())) {
        // Consumed edges bypass Keychron's normal wireless activity handling.
        process_record_wireless(KC_NO, record);
        return false;
    }
    return true;
}

bool dip_switch_update_mask_user(uint32_t state) {
    // The new default is committed but the previous overlay is still live.
    // Only a real change invalidates the mode-specific triple.
    if (armed_operation && !protected_triple()) cancel_maintenance();
    neo_apply_overlay();
    return true;
}

// Native releases must leave the report before restoring selection Shift.
void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        neo_reconcile_output();
    }
}

enum {
    CAPS_LED       = 61,
    LEFT_MOD4_LED  = 79,
    RIGHT_MOD4_LED = 99,
};

// Provisional pure blue and red, scaled by the current matrix value.
#define CAPS_BLUE(value) 0, 0, (value)
#define MOD4_RED(value) (value), 0, 0

bool rgb_matrix_indicators_user(void) {
    // Keychron can invoke this twice. Its full-matrix diagnostic renderer
    // and reset animation run after both calls.
    if (mcu_sleeping || usb_suspended() || !rgb_matrix_is_enabled() || rgb_matrix_get_suspend_state() || rgb_matrix_is_driver_shutdown()) return true;
    if (backlight_indicator_is_active() || indicator_is_running() || bat_level_animiation_actived()) return true;
    if ((get_transport() & TRANSPORT_WIRELESS) && (battery_is_empty() || battery_is_critical_low())) return true;

    uint8_t value = rgb_matrix_get_val();
    if (neo_caps_locked()) rgb_matrix_set_color(CAPS_LED, CAPS_BLUE(value));
    if (neo_mod4_locked()) {
        rgb_matrix_set_color(LEFT_MOD4_LED, MOD4_RED(value));
        rgb_matrix_set_color(RIGHT_MOD4_LED, MOD4_RED(value));
    }
    return true;
}
