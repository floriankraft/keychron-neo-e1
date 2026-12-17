// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "keyboards/keychron/v6_max/iso_encoder/config.h"

// Reserve this LED for firmware-local Caps Lock.
#undef CAPS_LOCK_INDEX

// Private factory recognizer inputs. These never appear in the matrix.
#define FN_KEY_3     (QK_USER_MAX - 4)
#define FN_J_KEY     (QK_USER_MAX - 3)
#define FN_Z_KEY     (QK_USER_MAX - 2)
#define BL_CYCLE_KEY (QK_USER_MAX - 1)
#define BL_TRIG_KEY  QK_USER_MAX
