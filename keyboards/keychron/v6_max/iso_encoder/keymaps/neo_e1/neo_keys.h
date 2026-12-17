// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "keycodes.h"

enum neo_layer {
    DE_BASE             = 0,
    DE_LAYER_2          = 1,
    DE_LAYER_3          = 2,
    DE_LAYER_4          = 3,
    DE_MANUFACTURER     = 4,
    DE_LAYER_6_RESERVED = 5,
    DE_PSEUDO           = 6,
    DE_TRIPLE           = 7,
    E1_BASE             = 8,
    E1_LAYER_2          = 9,
    E1_LAYER_3          = 10,
    E1_LAYER_4          = 11,
    E1_LAYER_5          = 12,
    E1_LAYER_6          = 13,
    E1_PSEUDO           = 14,
    E1_TRIPLE           = 15,
    NEO_LAYER_COUNT
};

enum neo_keycode {
    NEO_LSHIFT = QK_USER,
    NEO_RSHIFT,
    NEO_LMOD3,
    NEO_RMOD3,
    NEO_LMOD4,
    NEO_RMOD4,
    NEO_TAB_LOCK,
    NEO_SEQUENCE_FIRST,
    NEO_SEQUENCE_LAST = NEO_SEQUENCE_FIRST + 100 - 1
};

_Static_assert(IS_QK_USER((int)NEO_LSHIFT) && IS_QK_USER((int)NEO_SEQUENCE_LAST), "Neo keycodes exceed QMK user range");
