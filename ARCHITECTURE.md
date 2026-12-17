# Neo-E1 firmware architecture

This document is authoritative for approved technical architecture and implementation principles. [NEO-E1.md](NEO-E1.md) defines functional behaviour and [AGENTS.md](AGENTS.md) governs development and approvals. Sections 1–5 record approved decisions. Section 6 records feasibility evidence. Section 7 tracks outstanding work.

## 1. Compiled layer architecture (A2)

Use dedicated, statically compiled QMK keymaps in version-controlled firmware. Disable VIA only for the future custom keymap. Preserve the independently enabled Keychron RAW HID interface and manufacturer configuration, including dynamic debounce, RGB and wireless settings. Retain the native 16-bit QMK layer state, existing EEPROM geometry and manufacturer configuration offsets.

Use native QMK layer resolution, source-layer caching for ordinary press/release ownership and native encoder mappings for every layer. Do not introduce a general logical assignment resolver or a custom source-layer cache. Limit custom processing to concrete requirements native mechanisms cannot satisfy. Avoid per-position action resolution unless a later requirement demonstrates the need.

QMK searches active and default layers together, highest first, and ultimately falls back to physical layer 0. Use `KC_TRNS` only for deliberate inheritance and `KC_NO` for intentional blanks. Explicitly define all required assignments and blanks on `E1_BASE` to prevent unintended fallback into `DE_BASE`. Check encoder inheritance as well as matrix keys.

## 2. Final physical allocation

Both operating modes have eight contiguous layers in identical relative order. Use descriptive identifiers and explicit invariants. The constant group offset of eight may be used where it simplifies implementation.

| Index | Identifier | Logical purpose |
|---:|---|---|
| 0 | `DE_BASE` | NEO-DE layer 1 |
| 1 | `DE_LAYER_2` | NEO-DE layer 2 |
| 2 | `DE_LAYER_3` | NEO-DE layer 3 |
| 3 | `DE_LAYER_4` | NEO-DE layer 4 |
| 4 | `DE_MANUFACTURER` | NEO-DE layer 5, manufacturer functions |
| 5 | `DE_LAYER_6_RESERVED` | NEO-DE layer 6, reserved |
| 6 | `DE_PSEUDO` | NEO-DE pseudo-layer |
| 7 | `DE_TRIPLE` | NEO-DE triple-modifier state |
| 8 | `E1_BASE` | NEO-E1 layer 1 |
| 9 | `E1_LAYER_2` | NEO-E1 layer 2 |
| 10 | `E1_LAYER_3` | NEO-E1 layer 3 |
| 11 | `E1_LAYER_4` | NEO-E1 layer 4 |
| 12 | `E1_LAYER_5` | NEO-E1 layer 5 |
| 13 | `E1_LAYER_6` | NEO-E1 layer 6 |
| 14 | `E1_PSEUDO` | NEO-E1 pseudo-layer |
| 15 | `E1_TRIPLE` | NEO-E1 triple-modifier state |

Later integration of the existing NEO-DE implementation must respect this allocation. Extend its layer 5 only for the approved manufacturer functions and leave layer 6 reserved. Any necessary deviation requires separate user approval.

## 3. Operating-mode selection

### 3.1 Default-layer translation

The physical Mac/Windows switch is authoritative. Mac selects NEO-DE and Windows selects NEO-E1. Preserve the [board DIP-switch implementation](keyboards/keychron/v6_max/v6_max.c) and the [manufacturer-owned diagnostic callback](keyboards/keychron/common/factory_test.c). Do not replace the driver, poll for mode changes or maintain redundant operating-mode state.

Translate the board's Windows default-layer request from physical layer 2 to 8 in a keymap-local `default_layer_state_set_modules()`. Match exact masks. The translation must be idempotent.

| Requested mask | Effective mask |
|---|---|
| `0x0001` | `0x0001` |
| `0x0004` | `0x0100` |
| `0x0100` | `0x0100` |
| All other masks, including combinations | Unchanged |

[QMK default-layer processing](quantum/action_layer.c) passes the translated mask to `default_layer_state_set_kb()`. Preserve the [Keychron notification](keyboards/keychron/common/state_notify.c) and the original `default_layer_state_set_user()` unless a later approved requirement needs that user callback. Notification occurs before the user callback and before QMK commits the new default. Translating in the module hook ensures Keychron reports the effective index. Ordinary active-layer changes use the separate `layer_state_set()` path and never undergo this translation. Physical layer 2 therefore remains available as `DE_LAYER_3`.

### 3.2 Linkage contract

Define the module callback as a strong symbol in a separate keymap-local C compilation unit. Keep the weak declaration from [action_layer.h](quantum/action_layer.h) out of that unit, including through indirect includes. Inheriting it can make the override weak and leave selection dependent on link order. Preserve this separation during refactoring.

The verified callback takes and returns `uint16_t`. In a QMK-aware compilation unit, use compile-time type assertions to check compatibility with the actual `layer_state_t`. On upstream integration, recheck the signature, layer-state type, linked symbol binding, execution order and possible conflicts with new module implementations.

### 3.3 Initialization and persistence

Mode selection is volatile. [QMK startup](quantum/keyboard.c) reads the stored default first. [DIP initialization](quantum/dip_switch.c) then forces a physical reading that determines the effective mode. The Keychron wireless wake path also initializes the switch.

Keep the existing eight-bit default-layer EEPROM bitmask representation. Never persist the translated layer 8 mask through that field or enable `DEFAULT_LAYER_STATE_IS_VALUE_NOT_BITMASK` for this purpose. No storage migration is required for translation.

The existing factory reset saves a full runtime `layer_state_t` before configuration initialization and restores it through `default_layer_set()`. The translated layer 8 mask survives that round trip without truncation. This describes runtime mode restoration only. Factory reset can erase persistent configuration.

## 4. Modifier and state management

### 4.1 Authoritative state

Use this conceptual representation for the six physical positions and two volatile locks.

```c
typedef struct {
    uint8_t physical_modifiers;
    bool caps_lock;
    bool mod4_lock;
} neo_modifier_state_t;
```

Give left and right Shift, left and right Mod3 and left and right Mod4 one independent bit each. Keep both locks as named Booleans. Derive each momentary modifier from either side of its pair. Effective Mod4 is momentary Mod4 XOR Mod4 Lock. Apply Caps Lock case inversion only as specified in [NEO-E1.md §5.4](NEO-E1.md#54-neo-e1-locks), independently of layer selection.

Use committed QMK `default_layer_state` for the operating mode. Derive logical and physical selections as needed. Do not cache the mode, logical modifier flags or current Neo layer. Keep any output ownership information separate.

### 4.2 Physical events and locks

Assign six distinct keymap-local custom keycodes explicitly at the same six physical positions on all sixteen compiled layers. Handle both edges in `process_record_user()` and consume them. Forward unrelated events through the original Keychron processing chain. Use no modifier timers, tap-hold semantics or generalized state machine.

Compare the previous and updated physical masks on each event. Toggle the corresponding lock immediately on the transition from an incomplete to a complete Shift or Mod4 pair. A complete pair cannot toggle again until broken and re-established. No persistent chord latches are needed. Derive momentary behaviour from the remaining held positions.

Use a dedicated consumed custom keycode for the Tab lock action on layer 5 and in the triple-modifier state. Toggle the same Mod4 Lock on press and consume the release even when the overlay changes.

### 4.3 Active layer invariant

Keep the operating-mode base exclusively in `default_layer_state`. Use the explicit mapping below with the group offset from Section 2. The base selection has an empty active mask. For every other selection, set just the bit for the physical layer at the group base plus the relative index.

| Shift | Mod3 | Effective Mod4 | Selection | Relative index |
|---:|---:|---:|---|---:|
| 0 | 0 | 0 | Base | 0 |
| 1 | 0 | 0 | Layer 2 | 1 |
| 0 | 1 | 0 | Layer 3 | 2 |
| 0 | 0 | 1 | Layer 4 | 3 |
| 1 | 1 | 0 | Layer 5 | 4 |
| 1 | 0 | 1 | Pseudo-layer | 6 |
| 0 | 1 | 1 | Layer 6 | 5 |
| 1 | 1 | 1 | Triple modifier | 7 |

Compute the complete desired mask and call `layer_state_set()` only when it differs from `layer_state`. Preserve manufacturer callbacks and avoid recursive updates. Never retain a stale overlay from the other mode.

### 4.4 Releases and post-switch reconciliation

Use QMK's native source-layer cache to preserve the original compiled assignment across layer changes. Keep manufacturer presses and releases native wherever possible. Add ownership information only where a custom transformation or suppression genuinely needs it. Never maintain a second matrix-wide source-layer cache.

Investigate `dip_switch_update_mask_user()` first for reconciliation after the individual switch handler commits the new default. Its integration still requires verification. Keep the early module callback in Section 3 limited to translation.

## 5. E1 character output

### 5.1 Compiled actions

Reuse [German QMK aliases](quantum/keymap_extras/keymap_german.h) for verified host identities and keep a small set of additional E1 aliases local to the keymap. Prefer ordinary and modified QMK keycodes where their behaviour suffices. Distinguish an interactive native dead-key activation from the same stroke used as part of a fixed printable action.

Allocate one descriptive custom keycode per fixed character in a contiguous block. Use the full inclusive `QK_USER` through `QK_USER_MAX` allocation. Check bounds at compile time, including the last allocated identifier. The narrower `IS_USER_KEYCODE()` predicate does not cover this range. Index a constant descriptor table by offset from the first sequence identifier. Check identifier order, coverage and table length against the block at compile time, for example by deriving both from one list.

```c
typedef struct {
    uint16_t first;
    uint16_t second;
} e1_sequence_t;
```

Each entry specifies two predetermined native output strokes. Leave composition to Windows. Use no general position-based character resolver, composition engine, runtime reference data or custom Unicode input method.

### 5.2 Execution

Apply [the functional output rules](NEO-E1.md#61-individual-character-output) and validate the entire action, including shortcut eligibility, before sending the first stroke. Execute both completed strokes synchronously through native QMK stroke and report APIs with no initial artificial inter-stroke delay. Scope temporary modifiers to the action and reconcile generated modifiers on completion. Consume the later physical release. Use the same once-per-press discipline for single interactive activations and completed Undo and Redo shortcuts.

Zero configured tap delay still permits blocking transport submission and asynchronous delivery. Do not add a general macro engine, scheduler or application-level output queue. Additional timing or buffering requires concrete evidence and approval.

### 5.3 Context and ownership

Keep native QMK resolution and source-layer caching. For eligible local Caps Lock actions select from compiled lower/upper pairs, including the distinct E1 identities of `ß` and `ẞ`. Resolve ordinary layer 1 and 2 shortcuts from the compiled Neo base assignment with genuine physical Shift. Suppress incompatible higher-layer output before any synthetic stroke. Preserve native navigation identities and host repeat. Pass manufacturer actions through their existing handlers.

Distinguish independently held Ctrl, left Alt and GUI from generated held-action modifiers, temporary stroke modifiers and dynamic navigation Shift. Generated Ctrl and AltGr never establish shortcut intent. Where native handling falls short, use a small shared reconciliation mechanism. Preserve independent modifiers throughout. Never indiscriminately clear or restore complete masks or virtualize all modifiers.

Track only the ownership needed for transformed, suppressed and retired actions, including their releases. Retire conflicting output before reusing a host identity. Reconcile navigation Shift dynamically, including suspension and restoration during conflicting numeric input. Keep the record layout an implementation detail. Avoid a second source-layer cache or a full matrix-wide output structure.

## 6. Verified feasibility evidence

- **8.6.1a.** A temporary stock non-VIA build compiled and linked with manufacturer RAW HID and dynamic debounce retained.
- **8.6.1b.** The temporary sixteen-layer `layer_probe` build compiled and linked. Active and default states were both 16 bits. Matrix assignments occupied 4,032 bytes and encoder assignments 64 bytes, totalling 4,096 bytes. Translation occupied 10 bytes of code and required no extra persistent storage.
- The linked ELF showed a strong module callback and disassembly confirmed translation before manufacturer notification. DIP-switch diagnostics, RAW HID and dynamic debounce remained structurally intact. Neither probe changed shared or board-specific manufacturer source.
- Deterministic host tests verified translation and idempotence for all 65,536 masks. All 512 combinations of stored default byte and switch position passed, including independent active-layer 2 selection, diagnostic reporting and simulated default-layer restoration.
- **8.6.3.** Reference analysis found 260 printable main-keyboard assignments covering 222 unique characters. Of these assignments, 160 are direct and 100 use two strokes. None requires more. All 18 interactive activations are structurally available. Raw descriptors occupy about 400 bytes. The 448 user values accommodate an estimated minimum of 107 identifiers (100 sequences, six modifiers and the Tab lock).
- Isolated host tests demonstrated premature loss of shared weak modifiers and release of an already held identical HID key by a generated stroke. These failures motivate the limited ownership in Section 5.3.

These results establish feasibility. The complete Neo firmware, physical hardware, destructive factory reset and practical Launcher compatibility remain unverified. Temporary probes and analysis artifacts are not build or runtime dependencies.

## 7. Outstanding implementation and validation

- Verify output ownership and release ordering under rollover, USB backpressure, wireless queue saturation, report loss and native Windows timing. Test neutral and pending E1 dead-key states.
- Verify post-switch reconciliation and address mode changes with held keys, transport changes, disconnects, suspend and wake.
- Verify Launcher access to manufacturer settings without VIA and interpretation of physical default layer 8.
- Integrate protected factory reset without a dedicated Fn key and investigate factory lighting-test access. Preserve diagnostics and recovery.

### 8.6.8 — Deployment, Persistence & Recovery

Resolve these blockers before the first deployment. Architecture approval does not authorize deployment or flashing.

- Establish backup and recovery of the installed custom firmware and independently back up and preserve manufacturer configuration. Verify safe bootloader entry and rollback, including configuration restoration.
- Investigate the observed flat binary overlap with the emulated EEPROM sector at `0x08004000–0x08007FFF`. The probe binary contained zero padding across this range. Unchanged logical offsets alone cannot protect settings during programming.
- Verify the eventual flashing utility's actual erase and programming ranges. Evaluate address-based formats such as Intel HEX or ELF for preserving the sector, including whether the utility erases gaps or performs a mass erase. Confirm preservation before relying on any format.
