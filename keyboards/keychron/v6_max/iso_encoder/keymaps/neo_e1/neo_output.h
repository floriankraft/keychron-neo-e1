// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "action.h"

bool neo_handle_output_key(uint16_t keycode, keyrecord_t *record, bool suspended);
void neo_reconcile_output(void);

// Host boundaries only. Retire keyboard, shortcut and consumer ownership together.
void neo_retire_output(bool send_release);
void neo_block_wake_keys(void);
void neo_finish_wake(void);
