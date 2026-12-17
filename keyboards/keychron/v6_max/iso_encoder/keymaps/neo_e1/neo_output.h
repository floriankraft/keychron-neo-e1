// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "action.h"

bool neo_handle_output_key(uint16_t keycode, keyrecord_t *record);
void neo_reconcile_output(void);

// Release held keyboard actions and generated mods. Real modifiers and
// transport-specific cleanup remain the responsibility of the caller.
void neo_retire_output(void);
