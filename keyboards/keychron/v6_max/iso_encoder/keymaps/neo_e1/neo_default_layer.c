// SPDX-License-Identifier: GPL-2.0-or-later

// Do not include action_layer.h, even indirectly. Its weak declaration
// would make this override depend on link order.
#include <stdint.h>

uint16_t default_layer_state_set_modules(uint16_t state) {
    // Translate only the board's exact Windows request before Keychron notification.
    return state == (1u << 2) ? (1u << 8) : state;
}
