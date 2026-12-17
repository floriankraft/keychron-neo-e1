// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "keycodes.h"
#include "keymap_german.h"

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

// Native E1 dead strokes in addition to DE_CIRC, DE_GRV and DE_ACUT.
#define E1_CARON         ALGR(DE_T)
#define E1_CEDILLA       ALGR(DE_J)
#define E1_TILDE         ALGR(DE_I)
#define E1_EXTRA         ALGR(DE_F)
#define E1_RING          ALGR(DE_O)
#define E1_STROKE        ALGR(DE_ADIA)
#define E1_DOT_ABOVE     ALGR(DE_ACUT)
#define E1_DIAERESIS     ALGR(DE_Z)
#define E1_DOUBLE_ACUTE  ALGR(DE_R)
#define E1_HOOK          ALGR(DE_UDIA)
#define E1_COMMA_BELOW   ALGR(DE_K)
#define E1_OGONEK        ALGR(DE_L)
#define E1_DOT_BELOW     ALGR(DE_ODIA)
#define E1_MACRON        ALGR(DE_W)
#define E1_BREVE         ALGR(DE_U)

#define E1_NBSP  ALGR(KC_SPC)
#define E1_NNBSP ALGR(DE_C)
#define E1_NBHY  ALGR(DE_COMM)
#define E1_SHY   ALGR(DE_MINS)

// One list keeps keycode order and descriptor coverage identical.
// clang-format off
#define E1_SEQUENCES(ENTRY) \
    ENTRY(E1_PERMILLE, E1_EXTRA, DE_5)             /* ‰ U+2030 */ \
    ENTRY(E1_DLOW, E1_EXTRA, DE_X)                 /* „ U+201E */ \
    ENTRY(E1_DLEFT, E1_EXTRA, DE_V)                /* “ U+201C */ \
    ENTRY(E1_DRIGHT, E1_EXTRA, DE_B)               /* ” U+201D */ \
    ENTRY(E1_BULLET, E1_EXTRA, DE_MINS)            /* • U+2022 */ \
    ENTRY(E1_SUP1, DE_CIRC, DE_1)                  /* ¹ U+00B9 */ \
    ENTRY(E1_CENT, E1_EXTRA, DE_C)                 /* ¢ U+00A2 */ \
    ENTRY(E1_YEN, E1_EXTRA, DE_GRV)                /* ¥ U+00A5 */ \
    ENTRY(E1_SLOW, E1_EXTRA, S(DE_X))              /* ‚ U+201A */ \
    ENTRY(E1_SLEFT, E1_EXTRA, S(DE_V))             /* ‘ U+2018 */ \
    ENTRY(E1_ELLIPSIS, E1_EXTRA, DE_DOT)           /* … U+2026 */ \
    ENTRY(E1_CARET, DE_CIRC, KC_SPC)               /* ^ U+005E */ \
    ENTRY(E1_LONG_S, E1_EXTRA, DE_S)               /* ſ U+017F */ \
    ENTRY(E1_GRAVE, DE_GRV, KC_SPC)                /* ` U+0060 */ \
    ENTRY(E1_ORDF, E1_EXTRA, DE_W)                 /* ª U+00AA */ \
    ENTRY(E1_ORDM, E1_EXTRA, DE_Q)                 /* º U+00BA */ \
    ENTRY(E1_NUMERO, E1_EXTRA, DE_SLSH)            /* № U+2116 */ \
    ENTRY(E1_POUND, E1_EXTRA, DE_ACUT)             /* £ U+00A3 */ \
    ENTRY(E1_CURRENCY, E1_EXTRA, DE_4)             /* ¤ U+00A4 */ \
    ENTRY(E1_SUB1, E1_CARON, DE_1)                 /* ₁ U+2081 */ \
    ENTRY(E1_SUB2, E1_CARON, DE_2)                 /* ₂ U+2082 */ \
    ENTRY(E1_SUB3, E1_CARON, DE_3)                 /* ₃ U+2083 */ \
    ENTRY(E1_FEMALE, E1_EXTRA, S(DE_W))            /* ♀ U+2640 */ \
    ENTRY(E1_MALE, E1_EXTRA, S(DE_Q))              /* ♂ U+2642 */ \
    ENTRY(E1_BOTH, E1_EXTRA, S(DE_I))              /* ⚥ U+26A5 */ \
    ENTRY(E1_PLUSMINUS, E1_EXTRA, DE_PLUS)         /* ± U+00B1 */ \
    ENTRY(E1_LANGLE, E1_EXTRA, DE_8)               /* ⟨ U+27E8 */ \
    ENTRY(E1_RANGLE, E1_EXTRA, DE_9)               /* ⟩ U+27E9 */ \
    ENTRY(E1_SUB0, E1_CARON, DE_0)                 /* ₀ U+2080 */ \
    ENTRY(E1_XI, E1_HOOK, DE_J)                    /* ξ U+03BE */ \
    ENTRY(E1_LAMBDA, E1_HOOK, DE_L)                /* λ U+03BB */ \
    ENTRY(E1_CHI, E1_HOOK, DE_X)                   /* χ U+03C7 */ \
    ENTRY(E1_OMEGA, E1_HOOK, DE_V)                 /* ω U+03C9 */ \
    ENTRY(E1_KAPPA, E1_HOOK, DE_K)                 /* κ U+03BA */ \
    ENTRY(E1_PSI, E1_HOOK, DE_C)                   /* ψ U+03C8 */ \
    ENTRY(E1_GAMMA, E1_HOOK, DE_G)                 /* γ U+03B3 */ \
    ENTRY(E1_PHI, E1_HOOK, DE_F)                   /* φ U+03C6 */ \
    ENTRY(E1_IDENT, E1_MACRON, DE_EQL)             /* ≡ U+2261 */ \
    ENTRY(E1_FINAL_S, E1_HOOK, DE_W)               /* ς U+03C2 */ \
    ENTRY(E1_IOTA, E1_HOOK, DE_I)                  /* ι U+03B9 */ \
    ENTRY(E1_ALPHA, E1_HOOK, DE_A)                 /* α U+03B1 */ \
    ENTRY(E1_EPSILON, E1_HOOK, DE_E)               /* ε U+03B5 */ \
    ENTRY(E1_OMICRON, E1_HOOK, DE_ODIA)            /* ο U+03BF */ \
    ENTRY(E1_SIGMA, E1_HOOK, DE_S)                 /* σ U+03C3 */ \
    ENTRY(E1_NU, E1_HOOK, DE_N)                    /* ν U+03BD */ \
    ENTRY(E1_RHO, E1_HOOK, DE_R)                   /* ρ U+03C1 */ \
    ENTRY(E1_TAU, E1_HOOK, DE_T)                   /* τ U+03C4 */ \
    ENTRY(E1_DELTA, E1_HOOK, DE_D)                 /* δ U+03B4 */ \
    ENTRY(E1_UPSILON, E1_HOOK, DE_Y)               /* υ U+03C5 */ \
    ENTRY(E1_LE, E1_EXTRA, DE_LABK)                /* ≤ U+2264 */ \
    ENTRY(E1_GE, E1_EXTRA, DE_RABK)                /* ≥ U+2265 */ \
    ENTRY(E1_ETA, E1_HOOK, DE_H)                   /* η U+03B7 */ \
    ENTRY(E1_PI, E1_HOOK, DE_P)                    /* π U+03C0 */ \
    ENTRY(E1_ZETA, E1_HOOK, DE_Z)                  /* ζ U+03B6 */ \
    ENTRY(E1_BETA, E1_HOOK, DE_B)                  /* β U+03B2 */ \
    ENTRY(E1_MU, E1_HOOK, DE_M)                    /* μ U+03BC */ \
    ENTRY(E1_NE, E1_EXTRA, DE_SS)                  /* ≠ U+2260 */ \
    ENTRY(E1_APPROX, E1_TILDE, DE_TILD)            /* ≈ U+2248 */ \
    ENTRY(E1_THETA, E1_HOOK, DE_UDIA)              /* θ U+03B8 */ \
    ENTRY(E1_NOT, E1_EXTRA, DE_QUES)               /* ¬ U+00AC */ \
    ENTRY(E1_OR, E1_RING, DE_V)                    /* ∨ U+2228 */ \
    ENTRY(E1_AND, E1_RING, S(DE_V))                /* ∧ U+2227 */ \
    ENTRY(E1_PERP, E1_RING, DE_T)                  /* ⊥ U+22A5 */ \
    ENTRY(E1_ANGLE, E1_RING, DE_O)                 /* ∡ U+2221 */ \
    ENTRY(E1_PARALLEL, E1_RING, DE_UDIA)           /* ∥ U+2225 */ \
    ENTRY(E1_RIGHT, E1_EXTRA, DE_P)                /* → U+2192 */ \
    ENTRY(E1_INFINITY, E1_RING, DE_I)              /* ∞ U+221E */ \
    ENTRY(E1_PROP, E1_RING, S(DE_I))               /* ∝ U+221D */ \
    ENTRY(E1_EMPTY, E1_EXTRA, DE_EQL)              /* ∅ U+2205 */ \
    ENTRY(E1_CAP_XI, E1_HOOK, S(DE_J))             /* Ξ U+039E */ \
    ENTRY(E1_ROOT, E1_RING, DE_R)                  /* √ U+221A */ \
    ENTRY(E1_CAP_LAMBDA, E1_HOOK, S(DE_L))         /* Λ U+039B */ \
    ENTRY(E1_COMPLEX, E1_RING, S(DE_C))            /* ℂ U+2102 */ \
    ENTRY(E1_CAP_OMEGA, E1_HOOK, S(DE_V))          /* Ω U+03A9 */ \
    ENTRY(E1_CAP_PSI, E1_HOOK, S(DE_C))            /* Ψ U+03A8 */ \
    ENTRY(E1_CAP_GAMMA, E1_HOOK, S(DE_G))          /* Γ U+0393 */ \
    ENTRY(E1_CAP_PHI, E1_HOOK, S(DE_F))            /* Φ U+03A6 */ \
    ENTRY(E1_RATIONAL, E1_RING, S(DE_Q))           /* ℚ U+211A */ \
    ENTRY(E1_SUM, E1_EXTRA, S(DE_S))               /* ∑ U+2211 */ \
    ENTRY(E1_SUBSET, E1_RING, DE_G)                /* ⊂ U+2282 */ \
    ENTRY(E1_INTEGRAL, E1_RING, DE_SS)             /* ∫ U+222B */ \
    ENTRY(E1_ALL, E1_RING, DE_Q)                   /* ∀ U+2200 */ \
    ENTRY(E1_EXISTS, E1_RING, DE_E)                /* ∃ U+2203 */ \
    ENTRY(E1_ELEMENT, E1_RING, DE_ODIA)            /* ∈ U+2208 */ \
    ENTRY(E1_CAP_SIGMA, E1_HOOK, S(DE_S))          /* Σ U+03A3 */ \
    ENTRY(E1_NATURAL, E1_RING, S(DE_N))            /* ℕ U+2115 */ \
    ENTRY(E1_REAL, E1_RING, S(DE_R))               /* ℝ U+211D */ \
    ENTRY(E1_PARTIAL, E1_RING, DE_D)               /* ∂ U+2202 */ \
    ENTRY(E1_CAP_DELTA, E1_HOOK, S(DE_D))          /* Δ U+0394 */ \
    ENTRY(E1_NABLA, E1_RING, S(DE_S))              /* ∇ U+2207 */ \
    ENTRY(E1_UNION, E1_RING, DE_L)                 /* ∪ U+222A */ \
    ENTRY(E1_INTERSECT, E1_RING, S(DE_L))          /* ∩ U+2229 */ \
    ENTRY(E1_ALEPH, E1_RING, S(DE_X))              /* ℵ U+2135 */ \
    ENTRY(E1_CAP_PI, E1_HOOK, S(DE_P))             /* Π U+03A0 */ \
    ENTRY(E1_INTEGER, E1_RING, S(DE_Z))            /* ℤ U+2124 */ \
    ENTRY(E1_IMPL_LEFT, E1_RING, DE_N)             /* ⇐ U+21D0 */ \
    ENTRY(E1_IFF, E1_RING, DE_B)                   /* ⇔ U+21D4 */ \
    ENTRY(E1_IMPL_RIGHT, E1_RING, DE_M)            /* ⇒ U+21D2 */ \
    ENTRY(E1_PRODUCT, E1_RING, DE_P)               /* ∏ U+220F */ \
    ENTRY(E1_CAP_THETA, E1_HOOK, S(DE_UDIA))       /* Θ U+0398 */
// clang-format on

enum neo_keycode {
    NEO_LSFT = QK_USER,
    NEO_RSFT,
    NEO_LM3,
    NEO_RM3,
    NEO_LM4,
    NEO_RM4,
    NEO_TAB_LOCK,

#define E1_ID(id, first, second) id,
    E1_SEQUENCES(E1_ID)
#undef E1_ID
    NEO_RESET_HOLD,
    NEO_LIGHT_HOLD,
    NEO_LIGHT_CYCLE,
    NEO_LIGHT_EXIT,

    NEO_SEQUENCE_FIRST = E1_PERMILLE,
    NEO_SEQUENCE_LAST  = E1_CAP_THETA,
};

_Static_assert(IS_QK_USER((int)NEO_LSFT) && IS_QK_USER((int)NEO_SEQUENCE_LAST), "Neo keycodes exceed QMK user range");
_Static_assert(NEO_SEQUENCE_LAST - NEO_SEQUENCE_FIRST + 1 == 100, "Expected 100 fixed E1 sequences");

_Static_assert(NEO_LIGHT_EXIT < FN_KEY_3, "Neo keycodes overlap private factory inputs");
