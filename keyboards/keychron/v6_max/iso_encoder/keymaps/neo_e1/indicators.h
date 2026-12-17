// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#if !defined(BT_INDCATION_LED_MATRIX_LIST) || !defined(P24G_INDICATION_LED_INDEX) || defined(CAPS_LOCK_INDEX)
#    error "Check V6 Max indicator defaults and configuration include order"
#endif

#undef BT_INDCATION_LED_MATRIX_LIST
#define BT_INDCATION_LED_MATRIX_LIST {16, 17, 18}
#undef P24G_INDICATION_LED_INDEX
#define P24G_INDICATION_LED_INDEX 19
