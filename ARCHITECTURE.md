# Neo-E1 firmware architecture

This document is authoritative for approved technical architecture and implementation principles. [NEO-E1.md](NEO-E1.md) defines functional behaviour and [AGENTS.md](AGENTS.md) governs development and approvals. Sections 1–6 record approved decisions. Section 7 records feasibility evidence. Section 8 tracks outstanding work.

## 1. Compiled layer architecture (A2)

Use dedicated, statically compiled QMK keymaps in version-controlled firmware. Disable VIA only for the custom keymap. Preserve the independently enabled Keychron RAW HID interface and manufacturer configuration, including dynamic debounce, RGB and wireless settings. Retain the native 16-bit QMK layer state, existing EEPROM geometry and manufacturer configuration offsets.

Use native QMK layer resolution, source-layer caching for ordinary press/release ownership and native encoder mappings for every layer. Do not introduce a general logical assignment resolver or a custom source-layer cache. Limit custom processing to concrete requirements native mechanisms cannot satisfy. Avoid per-position action resolution unless a later requirement demonstrates the need.

QMK searches active and default layers together, highest first, and ultimately falls back to physical layer 0. Use `KC_TRNS` only for deliberate inheritance and `KC_NO` for intentional blanks. Explicitly define all required assignments and blanks on `E1_BASE` to prevent unintended fallback into `DE_BASE`. Check encoder inheritance as well as matrix keys.

### 1.1 Approved source organization

Keep the custom keymap flat under `keyboards/keychron/v6_max/iso_encoder/keymaps/`.

```text
neo_e1/
├── keymap.c
├── rules.mk
├── config.h
├── indicators.h
├── neo_keys.h
├── neo_state.h
├── neo_state.c
├── neo_output.h
├── neo_output.c
├── neo_integration.c
└── neo_default_layer.c
```

| File | Responsibility |
|---|---|
| `keymap.c` | All sixteen compiled physical layers and explicit encoder maps. QMK includes this file through keymap introspection. |
| `rules.mk` | Disable VIA locally, register the four additional C units through `SRC +=` and include the late configuration header under Section 6.4. |
| `config.h`, `indicators.h` | Keymap-local manufacturer configuration, including private maintenance identities and host Caps indication suppression in the former and late wireless LED overrides in the latter. |
| `neo_keys.h` | Shared layer identifiers, custom keycodes and E1 aliases. |
| `neo_state.c`, `neo_state.h` | Own the six physical modifier bits and local locks. Derive logical selection and apply QMK overlays through a small state interface. |
| `neo_output.c`, `neo_output.h` | Own contextual output, fixed E1 descriptors, shortcuts, generated modifiers and transformed, suppressed and retired HID actions. Expose processing, reconciliation and retirement operations. |
| `neo_integration.c` | Coordinate state and output through QMK callbacks. Own event routing, manufacturer integration, lifecycle observations, RGB indications and protected maintenance coordination. |
| `neo_default_layer.c` | Isolate the strong early translation callback under Section 3.2. |

Integration coordinates both modules. Output may query state. State stays independent of output and E1 behaviour. Give each mutable state category one authoritative owner and retain native QMK and Keychron ownership where applicable. Use small direct C interfaces and private static helpers. Finalize internal ownership records and helper signatures during implementation. Avoid additional frameworks, generic layout backends and unnecessary files.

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

Later integration of the existing NEO-DE implementation must respect this allocation. Extend its layer 5 for the approved manufacturer functions and leave layer 6 reserved. Any necessary deviation requires separate user approval.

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

Give left and right Shift, left and right Mod3 and left and right Mod4 one independent bit each. Keep both locks as named Booleans. Derive each momentary modifier from either side of its pair. Effective Mod4 is momentary Mod4 XOR Mod4 Lock. Apply Caps Lock case inversion only as specified in [NEO-E1.md §5.4](NEO-E1.md#54-shared-volatile-locks), independently of layer selection.

Use committed QMK `default_layer_state` for the operating mode. Derive logical and physical selections as needed. Do not cache the mode, logical modifier flags or current Neo layer. Keep any output ownership information separate.

### 4.2 Physical events and locks

Assign six distinct keymap-local custom keycodes explicitly at the same six physical positions on all sixteen compiled layers. Handle both edges in `process_record_user()` and consume them. Forward unrelated events through the original Keychron processing chain. Use no modifier timers, tap-hold semantics or generalized state machine.

Compare the previous and updated physical masks on each event. Toggle the corresponding lock immediately on the transition from an incomplete to a complete Shift or Mod4 pair. A complete pair cannot toggle again until broken and re-established. No persistent chord latches are needed. Derive momentary behaviour from the remaining held positions.

Only the physical pairs toggle the locks. Use `KC_NO` for physical Tab outside typing layers 1 and 2 and throughout interim NEO-DE. Route these blanks like any other disabled position. See [the intentional Neo2 deviation](NEO-E1.md#83-approved-locking-chord-simplification).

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

Use `dip_switch_update_mask_user()` for post-switch reconciliation. The individual board handler sets the default through Section 3, QMK commits it, and the board calls the manufacturer diagnostic `dip_switch_update_user()` before the mask hook runs. The first manufacturer notification can briefly pair the new default with the previous overlay. A changed overlay produces a subsequent notification.

Derive the desired overlay from the committed default and apply Section 4.3 without setting the default again. Initial detection and repeated forced readings, including wake, must be idempotent. Preserve all physical bits, both shared volatile locks, held ownership, independent shortcut modifiers and valid manufacturer events across typing-mode changes. Never synthesize lock edges. The same lock semantics apply to NEO-DE.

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

## 6. Keychron integration

### 6.1 Event routing and power

Forward ordinary native actions and both edges of manufacturer controls through [Keychron's existing chain](keyboards/keychron/common/keychron_task.c). Consume only necessary Neo events. For each consumed physical press or release call `process_record_wireless(KC_NO, record);` exactly once to preserve MCU activity and low-battery handling. Do not repeat the full chain or route generated strokes as physical events. Preserve native reactive RGB processing. Reconcile generated ownership after unrelated native presses, including encoder events, because QMK clears weak modifiers on press.

Keep manufacturer sleep management and thresholds. The MCU inactivity timer and wireless module connection timeout are separate. Report-free activity can reset the former without producing traffic for the latter. Add no independent inactivity timer.

### 6.2 Lifecycle boundaries

Apply [the transition matrix](NEO-E1.md#55-mode-host-and-power-transitions) using the existing integration points. Keep all Neo state volatile. Use the ownership boundaries in Section 1.1.

| Integration point | Responsibility |
|---|---|
| `keyboard_post_init_user()`, DIP mask hook | Finish startup against the physical mode and reconcile subsequent readings under Section 4.4. |
| `wireless_post_task()` | Observe transport and connection changes after manufacturer wireless processing. Intermediate events can occur within one task. |
| `wireless_enter_reconnecting_kb()`, `wireless_enter_discoverable_kb()`, `wireless_enter_sleep_kb()` | Flag reconnection, pairing and module sleep boundaries for the selected transport. |
| `wireless_enter_connected_kb()` | Reconcile after manufacturer keyboard clearing. |
| `notify_usb_device_state_change_user()`, `suspend_wakeup_init_user()` | Identify relevant USB lifecycle changes and flag resume cleanup. Distinguish cable power from a host change. |
| `lpm_pre_enter_low_power()`, `lpm_post_wakeup()` | Prepare for genuine MCU sleep and reconcile the reinitialized empty matrix and restored indications on wake. |
| `housekeeping_task_user()` | Complete deferred reconciliation in normal task context. |

Preserve manufacturer-owned `wireless_pre_task()`, disconnection and reset callbacks. At detected host boundaries retire generated modifiers and stale transformed and native host actions, including shortcut modifiers. Match existing manufacturer clearing and reconnection handling. Suppress stale releases until physical release, preserve valid manufacturer holds and releases, and derive overlays from valid physical Neo inputs and shared locks. Add no duplicate matrix-wide ownership system.

Validate complete sequences before synchronous execution. Transport delivery remains asynchronous. Cleanup is best effort when a previous host becomes unreachable. Never replay interrupted output, infer pending Windows composition or inject corrective Escape, Backspace or Space. Additional wireless queue handling requires demonstrated need and approval.

### 6.3 Controls and encoder

Compile the [21 keypad assignments](NEO-E1.md#72-menu-and-shared-manufacturer-controls) on physical layers 4 and 12 and restore `KC_APP`. Use explicit native encoder-map entries on all sixteen layers and matrix [0,13] for press. Preserve the native 2 ms encoder event delay and manufacturer handling.

| Physical layers | Counterclockwise | Clockwise | Press |
|---|---|---|---|
| 0–3 | `KC_VOLD` | `KC_VOLU` | `KC_MUTE` |
| 4 | `UG_VALD` | `UG_VALU` | `UG_TOGG` |
| 5–11 | `KC_VOLD` | `KC_VOLU` | `KC_MUTE` |
| 12 | `UG_VALD` | `UG_VALU` | `UG_TOGG` |
| 13–15 | `KC_VOLD` | `KC_VOLU` | `KC_MUTE` |

Apply the effective modifier truth table. Keep logical and generated Shift from reversing RGB operations through QMK's real modifier check. Bypass character shortcut translation for consumer controls.

### 6.4 Indicators

In keymap-local `config.h`, explicitly include `keyboards/keychron/v6_max/iso_encoder/config.h` before undefining `CAPS_LOCK_INDEX`. This prevents a later ISO definition from restoring host Caps indication. Keep Num Lock at LED 37. The advertised Launcher indicator capabilities may change.

The board includes keymap configuration indirectly before defining its wireless defaults. For this C keymap append `KEYMAP_H += $(KEYMAP_PATH)/indicators.h` in keymap-local `rules.mk`. The fork adds this header after the board and keymap configuration. In that local header check that both defaults are present and host Caps indication is absent, then override only these two macros using the manufacturer's spelling.

```c
#undef BT_INDCATION_LED_MATRIX_LIST
#define BT_INDCATION_LED_MATRIX_LIST {16, 17, 18}
#undef P24G_INDICATION_LED_INDEX
#define P24G_INDICATION_LED_INDEX 19
```

This moves Bluetooth from 21–23 to 16–18 and 2.4 GHz from 24 to 19. Keep `BAT_LEVEL_LED_LIST` (21–30), `LOW_BAT_IND_INDEX` (98) and active-high B12 unchanged. Retain all manufacturer animations, timing and colours.

Render [local lock indications](NEO-E1.md#71-shared-local-lock-indicators) in `rgb_matrix_indicators_user()`. Return `true` to continue manufacturer processing. The wireless renderer can call the hook again, so keep it idempotent and yield to higher-priority indications on every invocation. Use global brightness at all active levels. Leave inactive positions to ordinary effects and draw nothing during RGB-off or sleep. Restore on wake without an independent renderer or scheduler.

### 6.5 Maintenance

Use approved Alternative B for [the protected gestures](NEO-E1.md#73-maintenance-and-recovery) on `DE_TRIPLE` (7) and `E1_TRIPLE` (15). Keep integration keymap-local. Reuse [Keychron's recognizer](keyboards/keychron/common/factory_test.c), private recognition state, timer, `factory_test_task()`, original factory reset and lighting-test state and renderer. Add no maintenance timer, duplicate reset or diagnostic state, or changes to shared manufacturer or QMK code. Keep only the armed operation and the information needed to consume eventual physical releases.

Check the physical modifier mask, effective selection, absence of unrelated held keys and fresh press before arming. Establish clean recognition state first. Pass distinct private recognition identities directly to `process_record_factory_test()` in order.

| Operation | First | Second | Third |
|---|---|---|---|
| Reset | Private Fn | Reset J | Reset Z |
| Lighting test | Private Fn | Lighting cycle | Lighting trigger |

The switch branches require distinct identities. Ordinary `KC_J` and `KC_Z` can complete reset recognition if Fn is exposed. Never expose private Fn during ordinary input. Configure dedicated `BL_CYCLE_KEY` and `BL_TRIG_KEY` identities for protected Right and Home. Consume these controls locally. Confine recognition calls to the factory handler, with no host keypresses, artificial matrix events, duplicated wireless activity or Neo lock transitions. Apply Section 6.1 once per consumed physical edge.

Release applicable recognition identities on cancellation and clean up on physical release. Never rearm a held key. Disarm before forwarding conflicting input and before the manufacturer timer can execute on any cancelling lifecycle transition. Distinguish real mode changes from forced readings. Use the ordering of `wireless_post_task()` before `factory_test_task()` and handle USB suspend promptly, including the subsequent USB wake loop. Deferred housekeeping alone is too late. Keep retail demonstration activation absent and independent recovery intact.

## 7. Verified feasibility evidence

- **8.6.1a.** A temporary stock non-VIA build compiled and linked with manufacturer RAW HID and dynamic debounce retained.
- **8.6.1b.** The temporary sixteen-layer `layer_probe` build compiled and linked. Active and default states were both 16 bits. Matrix assignments occupied 4,032 bytes and encoder assignments 64 bytes, totalling 4,096 bytes. Translation occupied 10 bytes of code and required no extra persistent storage.
- The linked ELF showed a strong module callback and disassembly confirmed translation before manufacturer notification. DIP-switch diagnostics, RAW HID and dynamic debounce remained structurally intact. Neither probe changed shared or board-specific manufacturer source.
- Deterministic host tests verified translation and idempotence for all 65,536 masks. All 512 combinations of stored default byte and switch position passed, including independent active-layer 2 selection, diagnostic reporting and simulated default-layer restoration.
- **8.6.3.** Reference analysis found 260 printable main-keyboard assignments covering 222 unique characters. Of these assignments, 160 are direct and 100 use two strokes. None requires more. All 18 interactive activations are structurally available. Raw descriptors occupy about 400 bytes. The current keymap uses 110 consecutive identifiers for six modifiers, 100 sequences and four maintenance actions. Five private recognizer identities occupy the top of the 448-value user range.
- Isolated host tests demonstrated premature loss of shared weak modifiers and release of an already held identical HID key by a generated stroke. These failures motivate the limited ownership in Section 5.3.
- **8.6.4.** Isolated ARM and host probes verified post-commit DIP reconciliation, diagnostic ordering, neutral wireless activity handling and keymap-local Caps indicator suppression.
- **8.6.4a.** The combined sixteen-layer non-VIA ARM probe verified wireless LED relocation through keymap configuration alone. Preprocessing and ELF inspection confirmed the relocated renderer targets and independent battery indications. The conditional placement is technically resolved. Visual behaviour still needs hardware testing.
- **8.6.4a maintenance.** Extracted manufacturer functions with a stub clock and harmless execution stand-ins verified recognition, the strict hold threshold, once-per-hold execution and lighting controls. Physical eligibility and lifecycle cancellation were simulated. No actual factory reset or physical firmware integration was performed.

These results establish feasibility. The complete Neo firmware, physical hardware, destructive factory reset and practical Launcher compatibility remain unverified. Temporary probes and analysis artifacts are not build or runtime dependencies.

## 8. Outstanding implementation and validation

Prioritize a buildable primary NEO-E1 with the approved main keyboard, basic physical keypad and manufacturer integration. Reserve layers 0–7 for later NEO-DE integration without inventing typing assignments. Windows selects primary NEO-E1. On Mac explicitly disable missing assignments with `KC_NO` and retain the shared controls in [Section 2.2 of the specification](NEO-E1.md#22-neo-de). No substitute layout or E1 fallback. Defer the advanced keypad repertoire, its 19 unresolved characters and final keycap design.

Postpone step 8.6.6, permanent automated test infrastructure and the interactive emulator until the primary firmware is stable enough to reconsider them. Follow [AGENTS.md §5](AGENTS.md#5-testing-and-validation) for builds, compile-time assertions, focused static checks and necessary ELF inspection. Perform the one-time exhaustive mapping and descriptor audit in [NEO-E1.md §10](NEO-E1.md#10-verification-and-acceptance) on the implemented layout. Systematic manual testing on hardware is the primary functional check after authorized deployment.

- Verify protected maintenance disarming against actual callback ordering and hardware transition timing. Verify lifecycle reconciliation with held keys, stale releases, connection changes, suspend and wake.
- Test output ownership, USB backpressure, wireless queue saturation, report loss and Windows timing in neutral and pending E1 states. Connection changes can leave queued reports insufficiently isolated and releases undelivered. Wake events may never reach the host.
- Exercise the shared Bluetooth pairing timer with overlapping selections and stale pairing requests after transport changes. Test configured Snap Click pairs for conflicts with Neo output ownership.
- Verify all controls, encoder directions, RGB priority, battery indications and exact lock colours on hardware. Check practical Launcher access without VIA, default layer 8 and indicator reporting.
- Retain inherited implementations initially. Changes to shared manufacturer or QMK source require concrete justification and explicit approval.

### 8.6.7 — Approved implementation milestones

Build each milestone where practical and review it independently. No intermediate flash is required. Each row is a suggested commit boundary, subject to approval.

| Step | Scope | Completion check |
|---|---|---|
| 1. Foundation | Non-VIA configuration, 16 layers, explicit encoder maps, interim Mac group, isolated early translation and indicator overrides | Build stock `keychron` and `neo_e1`, check assertions, strong ELF binding, manufacturer features and memory baseline |
| 2. State | Six physical modifiers, both locks, native overlay selection, DIP reconciliation, event routing and neutral activity | Check all eight selections, release order, chords, XOR and forced readings |
| 3. Mappings | Complete primary assignments, aliases, interactive dead keys, fixed descriptors and execution, editing and basic keypad | One-time exhaustive reference audit including all 100 descriptors and 18 activations |
| 4. Output | Case, shortcuts, generated modifiers, collisions, overlap, stale releases, navigation, numbers and editing | Check repeat, suppression before emission, independent modifiers and release ownership |
| 5. Integration | All 21 controls, Menu, encoder, transport and power transitions, output retirement and RGB | Inspect callback linkage, control positions, indicators and lifecycle handling |
| 6. Maintenance and final verification | Protected reset, lighting test, cancellation and diagnostic controls | Use harmless stand-ins for safety checks. Rebuild both targets, recheck changed mappings, invariants, ELF, flash/RAM and Git diff |

### 8.6.8 — Deployment, persistence and recovery

1. Implement and review the source changes. Intermediate milestone builds are for review only.
2. In Ubuntu WSL, build the standard QMK BIN for `keychron/v6_max/iso_encoder:neo_e1` using [the build command](AGENTS.md#5-testing-and-validation). Require successful compilation and linking. Verify the target, filename and nonempty output against the build and compare SHA-256 if transferring the BIN.
3. Confirm the rollback BIN is available and the connected target is the Keychron V6 Max ISO Encoder. Obtain explicit user approval for **each** flash, including rollback. Use the [hardware bootloader entry](keyboards/keychron/v6_max/readme.md) and manually flash the selected standard BIN with QMK Toolbox on Windows. Keep automatic flashing disabled.
4. Verify functionality manually after each flash, including typing, mode switching, releases, wireless connections, controls and settings. Iterate through review and build again for changes.

**Rollback.** The user accepts `~/projects/keychron-firmware-backups/legacy-v6-max/keychron_v6_max_iso_encoder_neo-via.bin` as the authoritative rollback firmware. The backup contains BIN, ELF, HEX and map files for both `neo-via` and `via` from the old Ubuntu 20 WSL directory `/home/florian/Entwicklung/qmk_firmware_keychron_v6_max/.build`. The custom build dates to 29 May 2025. Keep `~/projects/keychron-firmware-backups/neo-e1-base.bin` as a separate manufacturer reference.

**Accepted persistence risk.** The STM32F401 target has 256 KiB flash and 64 KiB RAM. Vectors start at `0x08000000` and application code at `0x08008000`. The standard flat BIN spans sector 1 (`0x08004000–0x08007FFF`), including the 6,144-byte backing store for 3,072 logical EEPROM bytes. Flashing or rolling back can overwrite or reinitialize settings. Restoring legacy firmware does not restore previous settings. No MCU readback, installed-image comparison, separate EEPROM backup, split images or sector-specific procedure is required.

Keep the [manufacturer offsets](keyboards/keychron/common/eeconfig_kb.h) unchanged. Bytes 0–36 hold QMK configuration including RGB, 37 language, 38–39 debounce, 40–99 Snap Click, 100–621 custom RGB and 622–625 wireless timeouts. Invalid configuration magic can trigger initialization. Disabling VIA removes its additional build-date check only.
