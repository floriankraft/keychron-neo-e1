// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <stdbool.h>
#include <stdint.h>

bool neo_physical_triple_held(void);
bool neo_shift_held(void);
bool neo_caps_locked(void);
bool neo_mod4_locked(void);
void neo_apply_overlay(void);
bool neo_handle_state_key(uint16_t keycode, bool pressed);
void neo_sync_physical_modifiers(void);
