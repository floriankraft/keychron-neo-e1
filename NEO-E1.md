# NEO-E1 Functional Specification

## 1. Project Goals

The firmware shall provide a Neo2 typing experience on the Keychron V6 Max ISO Encoder without requiring additional host-side software beyond the selected host keyboard layout.

NEO-E1 shall reproduce Neo2 as faithfully as the native Windows E1 layout permits while keeping the firmware simple (KISS). Avoid unnecessary firmware complexity in pursuit of exact Neo2 behaviour.

The firmware shall remain maintainable, testable and compatible with future QMK updates wherever practical.

## 2. Operating Modes

### 2.1 NEO-E1

- Primary operating mode.
- Selected using the Windows position of the physical operating-system switch.
- Requires the E1 host keyboard layout.
- Provides all six logical Neo2 layers, subject to explicitly approved deviations.
- Basic numeric keypad functionality remains in scope. Defer extended Neo2 keypad development until the main keyboard is functional and stable. Section 7.2 defines the approved manufacturer controls separately. This deferral does not affect the main keyboard's layer 4 keypad functions.
- Use native E1 output and composition as defined in Section 6.

### 2.2 NEO-DE

**Interim operation.** Windows selects complete primary NEO-E1. Mac selects the reserved NEO-DE group with all unimplemented typing positions explicitly disabled. Shared modifiers, locks, basic physical keypad, manufacturer controls, encoder and protected maintenance remain available. Do not supply a substitute German layout or fall through to E1.

**Later integration.** Once primary NEO-E1 is stable, integrate the previous NEO-DE implementation under the following requirements.

- Compatibility operating mode.
- Selected using the Mac position of the physical operating-system switch.
- Requires the standard German keyboard layout on the host.
- Initially based on the user's existing custom NEO-DE firmware.
- Provides four typing layers. Extend logical layer 5 only for the shared manufacturer controls in Section 7.2. Reserve the rest of layer 5 and all of layer 6 for potential future use.
- Reuse the existing implementation wherever practical.
- Preserve its existing typing behaviour subject to the shared requirements in Sections 5 and 7.
- Beyond shared modifiers, locks, indicators, lifecycle behaviour, protected maintenance and the approved manufacturer controls, limit future changes to bug fixes and necessary compatibility adjustments.
- Feature parity with NEO-E1 is explicitly not required.

### 2.3 Operating System Support

Windows is the primary supported operating system.

Dedicated macOS support is currently out of scope. Future macOS support may require refactoring the firmware and its layer architecture.

## 3. Neo2 Standard

The official Neo2 standard is the authoritative functional reference for:

- Character assignments.
- Logical layers.
- Modifier semantics.
- Dead keys.
- Composition behaviour.
- Navigation and editing functions.
- Numeric keypad behaviour.
- Layer locking.
- Other typing behaviour defined by the standard.

Unambiguous Neo2 behaviour applies without separate approval or duplication unless this specification defines a limitation or an approved deviation. For dead keys, Neo2 defines the intended function and native Windows E1 determines how the assigned function composes.

The existing NEO-DE implementation is not a functional reference for NEO-E1.

## 4. E1 Reference Implementation

The native E1 keyboard layout integrated into Microsoft Windows is the authoritative host-layout reference.

Separately installed E1 drivers are secondary compatibility targets.

Differences between E1 implementations shall be documented.

Compatibility with legacy E1 drivers must not compromise correctness under the native Windows E1 layout.

Driver-specific workarounds require explicit user approval.

## 5. Logical Layer Model

### 5.1 Physical Neo modifiers

NEO-E1 shall track all six physical positions independently using minimal keymap-local state.

| Modifier | Left position (German ISO) | Right position (German ISO) |
|---|---|---|
| Shift | Left Shift (`LFSH`) | Right Shift (`RTSH`) |
| Mod3 | Caps Lock (`CAPS`) | `#` immediately left of Enter (`BKSL`) |
| Mod4 | `<` between left Shift and Y (`LSGT`) | AltGr (`RALT`) |

### 5.2 Momentary layer selection

Derive the logical modifiers and layer deterministically from the physical states and the locks in Section 5.4. Either side holds its momentary modifier active until both sides are released. Recompute the selection on each press and release, independently of event order. Do not introduce tapping terms, timing thresholds or custom debounce for this selection.

The following table covers all eight logical combinations. Use effective Mod4 after applying Mod4 Lock.

| Shift | Mod3 | Mod4 | Result |
|---|---|---|---|
| Off | Off | Off | Layer 1 |
| On | Off | Off | Layer 2 |
| Off | On | Off | Layer 3 |
| Off | Off | On | Layer 4 |
| On | On | Off | Layer 5 |
| On | Off | On | Shift + layer 4 (pseudo-layer) |
| Off | On | On | Layer 6 |
| On | On | On | No character output by default (XKB level 8) |

With all three logical modifiers active, prevent character fallback to lower layers. Continue processing modifier releases and unrelated manufacturer functions. Allow the protected operations in Section 7.3.

Keep logical Neo modifiers separate from host HID modifiers. Apply the host modifiers required by each action or E1 stroke. Preserve QMK's existing key-release handling wherever possible, including when the logical layer changes while a key remains held.

### 5.3 Physical QMK layers

Each operating mode shall conceptually accommodate six logical Neo layers.

Logical Neo layers must not be assumed to correspond directly to physical QMK layers.

See [ARCHITECTURE.md §2](ARCHITECTURE.md#2-final-physical-allocation) for the approved physical allocation. Define the custom layout exclusively in version-controlled firmware source in both modes.

### 5.4 Shared volatile locks

Apply the same lock semantics in NEO-E1 and NEO-DE. Maintain two independent firmware-local Boolean states for Caps Lock and Mod4 Lock. Both are volatile. Start with both off after power-on or firmware reset, preserve them during ordinary operation and never store them in EEPROM.

**Caps Lock.** Only holding both physical Shift keys together toggles Caps Lock. Invert case selection only for eligible alphabetic assignments on layers 1 and 2. Preserve logical layer selection. Leave digits, punctuation, dead keys and all higher-layer assignments, including Greek letters, unchanged.

Host Caps Lock must remain disabled during NEO-E1 operation. The Neo gesture sends no host Caps Lock keystroke. If host Caps Lock is enabled externally, the firmware shall neither change it automatically nor compensate for it.

**Mod4 Lock.** Compute effective Mod4 as momentary Mod4 XOR Mod4 Lock. Holding either Mod4 key temporarily inverts the locked selection. Only holding both physical Mod4 keys together toggles Mod4 Lock.

The physical Tab key sends Tab on layer 1 and Shift+Tab on layer 2 in NEO-E1. Leave it disabled on every other layer, including layer 5 and the triple-modifier state. Apply the same rule when integrating NEO-DE typing. Until then, keep physical Tab disabled throughout the interim NEO-DE group.

**Physical locking chords.** Toggle the corresponding lock immediately when the second physical Shift or Mod4 key becomes held. Toggle once per chord activation. Releasing either member breaks the chord. Only re-establishing the chord can trigger it again. Derive momentary behaviour from the physical keys that remain held.

### 5.5 Mode, host and power transitions

| Transition | Physical Neo modifiers | Local locks | Held HID output | Overlay |
|---|---|---|---|---|
| Ordinary operation | Preserve | Preserve | Preserve | Recompute normally |
| Operating-mode change | Preserve | Preserve | Preserve original ownership | Recompute for new mode |
| Cable power change with unchanged wireless host | Preserve | Preserve | Preserve | Preserve |
| Transport change | Preserve physical state | Preserve | Retire existing output | Recompute |
| Bluetooth host-slot change | Preserve physical state | Preserve | Retire existing output | Recompute |
| Pairing or connection loss | Preserve physical state | Preserve | Retire existing output | Recompute |
| Reconnection | Preserve valid physical state | Preserve | Require fresh presses | Recompute |
| USB suspend/resume | Reconcile with physical state | Preserve | Require fresh host-action presses | Recompute |
| Wireless MCU sleep/wake | Empty momentary state after genuine wake | Preserve | Clear ownership | Recompute |
| Power-on or firmware reset | Clear | Clear | Clear | Read physical switch |

Switching typing modes preserves all six physical modifier positions, independently held shortcut modifiers and valid manufacturer gestures. Cancel armed maintenance as specified in Section 7.3. Held characters can continue repeating their original host identities until released. Apply the new mode to fresh presses. Never replay held characters or retrigger a locking gesture on a switch or repeated switch reading.

Across host boundaries, require fresh presses for retired characters and shortcut modifiers. Continue layer selection from valid physical Neo modifiers. Ignore stale host-action releases without disrupting newer input. Preserve valid manufacturer holds and releases. Delivery to a lost host is best effort. Never replay interrupted sequences or try to repair the host's pending composition state.

## 6. Implementation Priorities

Prefer standard QMK mechanisms for layers, modifiers and other keyboard functions. Keep custom logic to the minimum needed to meet the approved requirements.

### 6.1 Individual character output

Prefer a direct native E1 key combination. The firmware may also send a fixed sequence of native E1 keystrokes to produce an individual character, including a dead key followed by a predetermined input. Do not emulate characters unavailable through native E1 sequences.

Emit each of the 100 fixed sequences once per physical press. Holding the key does not repeat the character and release has no effect. Direct characters retain native host repeat where compatible. Use no firmware character repeat timers.

Preserve rapid typing and compatible rollover. When generated modifiers conflict, prioritize the newly pressed character without waiting for earlier releases or dropping the new input. The earlier character may stop repeating or be retired. Retire an earlier identical host key where necessary for a new stroke. Never automatically replay it or let its later physical release affect a newer action.

A verified fixed sequence assumes its applicable neutral starting state. If a native dead key is already pending, accept Windows E1's interpretation. Never detect, mirror or neutralize that state or inject Escape, Backspace or Space to clear it.

### 6.2 Interactive dead keys

Activate each of the 18 interactive functions once per physical press. Holding does not reactivate it. Deliberate repeated presses remain possible. Let Windows E1 interpret subsequent input using its original composition semantics. Differences between the E1 and Neo2 composition repertoires are an accepted architectural limitation.

Do not implement firmware-managed dead-key state, a custom composition engine, composition lookup tables or XCompose emulation.

### 6.3 Approved native E1 dead-key assignments

T1 is immediately left of `1`, T2 is two keys right of `0`, and T3 is immediately right of Neo2 `ß`. The table gives the native E1 activation to send for each Neo position and layer. All activation combinations use German QWERTZ physical key positions. The `´` key is immediately right of German QWERTZ `ß`.

| Neo layer | T1 | T2 | T3 |
|---|---|---|---|
| 1 | Circumflex (`^`) | Grave (`Shift+´`) | Acute (`´`) |
| 2 | Caron (`AltGr+T`) | Cedilla (`AltGr+J`) | Tilde (`AltGr+I`) |
| 3 | Extra selector (`AltGr+F`) | Ring above (`AltGr+O`) | Stroke (`AltGr+Ä`) |
| 4 | Dot above (`AltGr+´`) | Diaeresis (`AltGr+Z`) | Double acute (`AltGr+R`) |
| 5 | E1 Hook (`AltGr+Ü`) | Comma below (`AltGr+K`) | Ogonek (`AltGr+L`) |
| 6 | Dot below (`AltGr+Ö`) | Macron (`AltGr+W`) | Breve (`AltGr+U`) |

All 18 assignments use the native E1 semantics in Section 6.2, including spacing variants, repeated activation and chained composition. Section 8 records the four approved changes of function.

### 6.4 Main keyboard navigation and text editing

Adopt the official Neo2 layer 4 and Shift+Mod4 pseudo-layer assignments on the main keyboard, subject to Section 8.4. Use effective Mod4, including Mod4 Lock. Preserve intentional blanks on both layers, including the physical Tab position. The following positions use Neo base key names.

| Neo keys in order | Layer 4 | Pseudo-layer |
|---|---|---|
| x, w | Page Up, Page Down | Shift with the same keys |
| u, i, l, a, e, o | Home, Left, Up, Down, Right, End | Shift with the same keys |
| v, c, ü, ä, p | Backspace, Delete, Escape, Insert, ordinary Enter | Shift with the same keys |
| Physical Backspace, Enter | Backspace, Enter | Shift with the same keys |
| 8, ö | Tab | Shift+Tab |
| z | Undo | Redo |
| h, g, f / n, r, t / m, comma, period / Space | 789 / 456 / 123 / 0 | Same digits |
| 9, 0, hyphen, q | Divide, multiply, subtract, add | Same operators |
| d, y | Comma, period | Comma, period |
| b, j, ß | Colon, semicolon, mathematical minus (U+2212) | Unassigned |

Use ordinary QMK navigation and editing keycodes wherever possible. Preserve host Shift for pseudo-layer navigation and editing except where an explicit action specifies its own modifiers. Pressing or releasing Shift during held cursor movement shall start or stop selection without interrupting movement. Prefer held HID keys and host-generated repeat. Preserve the correct key release across modifier and layer changes. Do not introduce custom navigation repeat timers.

If shifted navigation conflicts with unshifted integrated numeric input, prioritize correct numbers. Keep the navigation identity held, suspend generated selection Shift as necessary and restore the appropriate Shift when the conflict ends. Applications may observe unshifted movement during that interval.

Send Undo as German E1 Ctrl+Z (`C(DE_Z)`, physical QWERTZ Z, QMK `KC_Y`) and Redo as Ctrl+Y (`C(DE_Y)`, physical QWERTZ Y, QMK `KC_Z`). Complete each shortcut once per physical press without repeat. Release generated Ctrl at completion and preserve independently held Ctrl. Redo depends on application support for Ctrl+Y. Do not add application-specific switching.

### 6.5 NEO-E1 shortcuts and host modifiers

Treat independently held left or right Ctrl, ordinary left Alt or either GUI key as shortcut input. Physical Neo Mod3, physical Neo Mod4 and synthetic E1 AltGr do not themselves trigger shortcut handling.

- On layers 1 and 2, translate the corresponding Neo base-key identity to its German E1 host position. Preserve genuine physical Shift. Firmware-local Caps Lock shall neither change shortcut case nor add Shift.
- On higher layers, retain the selected action when directly and safely representable, including suitable single-stroke symbols. Suppress unsafe character assignments without falling back to unrelated Neo base letters.
- While an independent shortcut modifier is held, never generate synthetic AltGr-dependent characters, activate interactive dead keys or start fixed multi-stroke E1 character sequences. Never release independently held host modifiers temporarily to type characters.
- Preserve explicit navigation, editing, numeric, internal and manufacturer actions. Maintain ordinary held keys, dynamic Shift selection and correct releases across modifier and layer changes.
- Apply one general policy without application-specific handling or individually programmed common shortcuts.

## 7. Manufacturer Functionality

Existing manufacturer functionality shall be preserved unless explicitly agreed otherwise.

This includes:

- USB connectivity.
- Bluetooth connectivity.
- 2.4 GHz wireless connectivity.
- Rotary encoder functionality.
- RGB lighting.
- Power management.
- Persistent configuration.
- Manufacturer configuration, especially dynamic debounce, RGB and wireless settings.
- Required manufacturer diagnostics and factory reset.
- Keychron Launcher compatibility wherever practical.
- Bootloader access and recovery mechanisms.

The manufacturer configuration protocol is distinct from VIA dynamic keymaps. Dynamic keymap editing, dynamic layer editing and VIA macros are not required. VIA may be disabled. Avoid extra architectural complexity solely to retain dynamic editing. This permission does not authorize EEPROM resets, loss of manufacturer settings, shared manufacturer code changes or firmware deployment.

The physical operating-system switch is intentionally repurposed as described in Section 2.

Any additional conflicts between Neo2 behaviour and manufacturer functionality shall be identified and resolved explicitly.

### 7.1 Shared local lock indicators

| Lock | Physical position | LED | Colour |
|---|---|---:|---|
| Local Caps Lock | Caps Lock / left Mod3 | 61 | Blue |
| Local Mod4 Lock | Left Mod4 / ISO extra key | 79 | Red |
| Local Mod4 Lock | Right Mod4 / AltGr | 99 | Red |

Blue and red follow the Neo Shift and Mod4 keycap concepts. Show both locks together at every active global RGB brightness level. Return inactive positions to ordinary lighting. Extinguish the indicators when RGB is disabled or the keyboard sleeps and restore applicable indications on wake. Preserve host Num Lock indication and suppress host Caps Lock indication.

In descending priority, respect shutdown, critical battery and power management first, then factory reset and lighting diagnostics, wireless connection, pairing and battery status, local locks, and finally decorative and reactive effects.

### 7.2 Menu and shared manufacturer controls

Restore the Neo2 Menu position between right GUI and right Ctrl as the Windows context-menu key (`KC_APP`). Eliminate the dedicated Keychron Fn key while preserving the required functionality in both NEO-E1 and NEO-DE. Preserve ordinary F1–F12 and the basic physical keypad.

Use logical layer 5 on the 17 keypad switches and four keys above them in both modes. Shift+Mod3 selects it when effective Mod4 is off. Apply Section 5 without bypassing Mod4 Lock. A separate manufacturer activation gesture requires explicit approval.

| Physical position | Matrix | Function | Keycode |
|---|---|---|---|
| F13 / upper 1 | 0,17 | Bluetooth host 1 | `BT_HST1` |
| F14 / upper 2 | 0,18 | Bluetooth host 2 | `BT_HST2` |
| F15 / upper 3 | 0,19 | Bluetooth host 3 | `BT_HST3` |
| F16 / upper 4 | 0,20 | 2.4 GHz pairing | `P2P4G` |
| Num Lock | 1,17 | RGB toggle | `UG_TOGG` |
| Divide | 1,18 | Previous RGB effect | `UG_PREV` |
| Multiply | 1,19 | Next RGB effect | `UG_NEXT` |
| Minus | 1,20 | Battery indication | `BAT_LVL` |
| 7 | 2,17 | Hue increase | `UG_HUEU` |
| 8 | 2,18 | Saturation increase | `UG_SATU` |
| 9 | 2,19 | Effect speed increase | `UG_SPDU` |
| 4 | 3,17 | Hue decrease | `UG_HUED` |
| 5 | 3,18 | Saturation decrease | `UG_SATD` |
| 6 | 3,19 | Effect speed decrease | `UG_SPDD` |
| Plus | 3,20 | RGB brightness increase | `UG_VALU` |
| 1 | 4,17 | Previous track | `KC_MPRV` |
| 2 | 4,18 | Play/pause | `KC_MPLY` |
| 3 | 4,19 | Next track | `KC_MNXT` |
| Zero | 5,17 | Display brightness decrease | `KC_BRID` |
| Decimal | 5,19 | Display brightness increase | `KC_BRIU` |
| Enter | 5,20 | RGB brightness decrease | `UG_VALD` |

```text
+---------+---------+---------+---------+
| BT1 *   | BT2 *   | BT3 *   | 2.4G *  |
+---------+---------+---------+---------+

+---------+---------+---------+---------+
| RGB on/ | Effect- | Effect+ | Battery |
| off     |         |         |         |
+---------+---------+---------+---------+
| Hue+    | Sat+    | Speed+  |         |
+---------+---------+---------+ RGB+    |
| Hue-    | Sat-    | Speed-  |         |
+---------+---------+---------+---------+
| Prev    | Play/II | Next    |         |
+---------+---------+---------+ RGB-    |
| Display-          | Display+|         |
+-------------------+---------+---------+
* Hold for pairing
```

Preserve base F13–F16 and ordinary keypad functions. The physical transport switch remains authoritative. Bluetooth slots select on press. Hold the corresponding wireless key for more than two seconds to request pairing in the selected transport. A short 2.4 GHz press does not switch transports. Retain the manufacturer's battery display during wireless operation without USB power, RGB mode restrictions and native consumer-control behaviour.

Wireless status follows the four upper controls in both modes. Bluetooth hosts 1–3 use LEDs 16–18 respectively and 2.4 GHz uses LED 19. Preserve the existing status colours, animations and timing, the battery animation on LEDs 21–30 and all low-battery indications.

Use the secondary encoder exclusively on logical layer 5 in both modes. Counterclockwise, clockwise and press decrease RGB brightness, increase it and toggle RGB respectively. Elsewhere these actions decrease volume, increase it and mute. Omit separate volume keys, dedicated Task View and Explorer macros and redundant Fn paths.

### 7.3 Maintenance and recovery

In both modes, first hold at least one physical key from each group (Shift, Mod3 and Mod4) with the effective triple state selected. Mod4 Lock alone cannot substitute for physical Mod4. With Mod4 Lock active, holding Mod4 cancels effective Mod4 and also prevents activation.

With no unrelated keys held, press the maintenance key afresh and hold the complete gesture continuously.

| Operation | Neo position | German QWERTZ | Matrix | Hold |
|---|---|---|---|---|
| Manufacturer factory reset (destructive) | F | O | 2,9 | >3,000 ms |
| Manufacturer lighting test | L | E | 2,3 | >3,000 ms |

A key already held on entering the protected state cannot arm either operation. Execute only once per completed hold. Maintenance releases produce no character or unmatched host release. Ordinary typing must never activate reset.

Cancel a pending operation on early key release, loss of any required physical group, exit from the effective triple state, a second maintenance candidate or unrelated key or encoder input. Also cancel on an actual typing-mode, transport or host change, connection loss, pairing transition, suspend or sleep. An unchanged forced mode reading leaves a valid hold intact.

**Lighting test.** After entering with the protected L hold, release the activation keys. Re-establish the protected triple and press Right Arrow to cycle White → Red → Green → Blue → White. Use protected triple + Home to exit. Neither protected control sends host navigation. Unmodified Right Arrow and Home remain ordinary navigation keys.

Keep the retail demonstration implementation without an activation gesture. Preserve independent hardware bootloader and recovery paths.

### 7.4 Keys above the navigation cluster

Use the conventional PC assignments in both operating modes.

| Physical position | Action | QMK keycode |
|---|---|---|
| Above Insert | Print Screen | `KC_PSCR` |
| Above Home | Scroll Lock | `KC_SCRL` |
| Above Page Up | Pause | `KC_PAUS` |

These assignments replace the stock mode-dependent mappings, including the dedicated Windows+C and next RGB effect paths. Keep the underlying manufacturer implementations intact. RGB effect selection remains available through Section 7.2.

## 8. Deviations from Neo2

Document intentional differences from Neo2. The native composition limitation in Section 6.2 is approved generally. Differences inherent in the native dead-key repertoire require no separate approval for each composition.

If no suitable native E1 equivalent exists, either leave the assignment unused or propose an alternative native E1 character or function. Every individual replacement requires explicit user approval. Leaving a specified Neo2 assignment unused also remains subject to the existing approval requirement for intentional deviations.

All other intentional functional deviations from Neo2 require explicit user approval.

For each individual deviation, document the following.

- Original Neo2 behaviour.
- Technical limitation.
- Considered alternatives.
- Approved behaviour, including any unused assignment.
- Rationale.

### 8.1 Approved dead-key replacements

| Position | Original Neo2 function | Native limitation and alternatives considered | Approved function and rationale |
|---|---|---|---|
| T1, layer 3 | Rotation | E1 lacks general rotation. Comma below reverses prime and double prime only. | Extra selector provides broad access to symbols, fractions, typography and letters such as `ł` and `ø`. |
| T1, layer 5 | Hook | Neo2 hook transformations are spread across several E1 functions. Breve and Comma below each cover only a small subset. | E1 Hook retains `o → ơ` and `u → ư` and adds Greek character selection. |
| T2, layer 5 | Spiritus asper (Greek rough breathing) | E1 Hook can emit the combining rough breathing mark but cannot reproduce the Neo2 breathing function. | Comma below provides Romanian `ș` and `ț`, phonetic symbols and additional combining marks. |
| T3, layer 5 | Spiritus lenis (Greek smooth breathing) and Vietnamese tone hook | The previously considered Vietnamese tone hook (`AltGr+P`) covers the Latin tone function only. | Ogonek supersedes that proposal and restores access to vowels such as `ą` and `ę` that Neo2 provides through Cedilla and native E1 Cedilla lacks. |

### 8.2 Approved main keyboard character assignments

The Windows E1 reference exports provide no native sequence for the eight original characters below. Layer 5 on Neo `ü` is an extension of an unassigned position. The official Neo2 diagram leaves it blank and XKB selects `NoSymbol` for `AB01` with Shift + Mod3.

| Neo layer | Neo key | Original Neo2 | NEO-E1 | Unicode | Native E1 sequence |
|---|---|---|---|---|---|
| 2 | 3 | ℓ | ‰ | U+2030 | `AltGr+F → 5` |
| 5 | 7 | ϰ | ± | U+00B1 | `AltGr+F → +` |
| 5 | q | ϕ | ≡ | U+2261 | `AltGr+W → Shift+0` |
| 5 | ü | Unassigned | ≤ | U+2264 | `AltGr+F → <` |
| 5 | ö | ϵ | ≥ | U+2265 | `AltGr+F → Shift+<` |
| 5 | Comma | ϱ | ≠ | U+2260 | `AltGr+F → ß` |
| 5 | Period | ϑ | ≈ | U+2248 | `AltGr+I → AltGr+Plus` |
| 6 | ß | ∘ | ∑ | U+2211 | `AltGr+F → Shift+S` |
| 6 | Period | ↦ | ∏ | U+220F | `AltGr+O → P` |

All sequences use German QWERTZ physical positions. Both `+` and `Plus` mean the key immediately right of `Ü`. The `<` key is between left Shift and `Y`. The arrow separates strokes. Apply only the modifiers shown for each stroke.

All nine assignments follow the KISS principle in Section 6.1 by using fixed two-stroke native E1 sequences. The design accepts overlap with extended keypad assignments.

- Layer 2 adds the per mille sign for numerical and typographical use. It was preferred over fractions and copyright symbols.
- Layer 5 adds plus-minus, comparisons and relations alongside the existing Greek letters. The ordinary Greek counterparts of the five unavailable variants already have dedicated keys.
- Layer 6 adds dedicated summation and product operators alongside Greek `Σ` and `Π`, which Neo2 also uses for these mathematical purposes.

### 8.3 Approved locking chord simplification

Neo2 defines the two-sided lock gestures but leaves intermediate key states unspecified. XKB assigns different roles to the first and second keys and uses asymmetric activation and release timing. As an intentional KISS deviation from XKB, Section 5.4 uses the same immediate toggle rule for locking and unlocking. This avoids tracking which side was pressed first.

Omit the alternative Neo2 Shift+Mod3+Tab lock gesture, including both XKB `ISO_Level5_Lock` assignments. Each lock now has one symmetric physical chord. The alternative Tab assignments on Neo `8` and `ö` in Section 6 remain unchanged.

### 8.4 Main keyboard numeric input and punctuation

Reliable output independent of host Num Lock takes priority over exact Neo2 and XKB key identities on layer 4 and the pseudo-layer. Use the simplest native E1-compatible keycodes. Suppress logical Shift selectively to preserve the intended digits, arithmetic operators, comma and period. Retain the Neo2 keypad arithmetic operators where they already produce the intended output independently of Num Lock.

- Use ordinary number-row digit keycodes for the integrated numeric block on both layers. Neo2 keypad digit keycodes can produce navigation actions with Num Lock off.
- Use ordinary comma and period keycodes for `d` and `y` on both layers. This replaces Neo2's layer 4 `KP_Separator` on `d` and XKB's pseudo-layer `KP_Decimal` on `y`. The E1 keypad decimal position can yield comma or Delete depending on Num Lock.

Do not toggle host Num Lock automatically or implement conditional compensation. Preserve basic physical keypad functionality. Section 12.1 continues to defer extended physical keypad functionality.

### 8.5 Shortcut translation

XKB selects symbols by level and key type. Windows E1 may require different physical keys, extra modifiers or several strokes for the same symbols. Section 6.5 intentionally uses Neo base identities for ordinary layer 1 and 2 shortcuts and suppresses unsafe higher-layer character output. This avoids unintended host commands and partial compositions from replaying E1 text sequences under shortcut modifiers.

### 8.6 Physical keypad layer 5

Neo2 assigns extended symbols and keypad functions to layer 5. Section 7.2 instead dedicates the keypad area on that layer to manufacturer controls. This restores Menu and provides a common control layout without a dedicated Fn key. Identify every displaced Neo2 assignment during the deferred review in Section 12.1. This designation grants no blanket approval to discard those functions.

### 8.7 Compose

Omit general-purpose Neo2 Compose. Leave Mod3+Tab (layer 3) intentionally unassigned. Native E1 offers no equivalent general Compose mechanism, and emulating it would require additional composition logic. Preserve the native E1 dead keys in Section 6.

### 8.8 Keyboard mouse control

Omit Neo2 keyboard mouse control. Leave both original pseudo-layer toggles, Shift+Mod4+T1 and Shift+Mod4+Num Lock, intentionally unassigned. The latter decision applies even while extended keypad development is deferred.

Host Mouse Keys depends on keypad identities that conflict with Section 8.4. Reproducing Neo2 button selection and dragging in firmware would add state and complexity. Keep the existing QMK Mouse Keys build configuration and manufacturer mouse-report infrastructure. Introduce no mouse-mode state, button-selection logic or mouse-specific assignments.

## 9. Keycap Design

The final keycap legends shall accurately reflect the resulting NEO-E1 layout, including native dead-key functions, approved replacements and unused positions. Keycap design shall follow the approved layout and shall not determine firmware behaviour.

Final character assignments and intentional deviations shall be established before finalizing the custom keycap design. The final legends shall show all nine approved characters from Section 8.2 on their assigned keys and layers.

Visually distinguish dead keys that provide significant additional character selection. Explore dedicated symbols for the Extra selector, Greek character selection, phonetic character selection and other relevant functions. Also explore showing selected useful dead-key transformations directly on the corresponding character keycaps.

Show all 21 controls on their assigned keycaps and explicitly mark hold-to-pair on the four upper keys. Graphical legends, typography, colours and legend placement remain open.

Keep legends readable and avoid excessive visual complexity. Any colours used for additional functions shall be distinguishable from the existing layer colours. Final symbols, colours and supplementary legends remain undecided.

## 10. Verification and Acceptance

Verify the implementation against Neo2 subject to the limitations and approved deviations in this specification. Verify fixed sequences against the intended character output and interactive dead keys against native Windows E1 composition behaviour.

Verification shall distinguish between:

- Firmware-internal behaviour.
- Generated HID key events.
- Resulting host-side characters and actions.
- Physical keyboard and wireless behaviour.

Use systematic manual testing on the physical keyboard as the primary functional verification method after authorized deployment. Report build and static verification separately from observed behaviour on hardware and Windows E1.

Once the primary mappings are implemented, perform a one-time exhaustive comparison against this specification, the approved architecture and the reference snapshots. Verify each physical position and logical selection, exact Unicode outputs, all 18 interactive activations and both strokes of every one of the 100 fixed descriptors from the applicable neutral state. Account explicitly for approved deviations and report discrepancies.

Permanent automated test infrastructure and the interactive keyboard emulator are postponed with step 8.6.6. They may be reconsidered after the primary firmware is stable. The finished firmware and project documentation shall suffice for maintenance without the original snapshots or temporary checks.

Reference snapshots must not become build or runtime dependencies.

## 11. Reference Material

Reference sources, provenance, licensing information and integrity checks are documented in `references/README.md`.

The official Neo2 specification is the functional reference as described in Section 3.

The XKB implementation provides supplementary machine-readable Neo2 reference data.

The Windows E1 exports provide supplementary data for evaluating native E1 output capabilities.

Reference snapshots are development and analysis material, not firmware dependencies.

## 12. Functional status and outstanding work

The main keyboard functional specification is complete for implementation. Implementation, Windows behaviour and hardware operation have yet to be verified. Section 3 governs unambiguous original assignments. Further deviations remain subject to Section 8.

Development guidelines and approval requirements are defined in `AGENTS.md`.

### 12.1 Deferred extended numeric keypad

Once the main keyboard is functional and stable, review the extended Neo2 keypad assignments, including all functions displaced by Section 8.6. Account for overlap with the original 19 unavailable characters below, including the two on layer 5. Individual replacements and omissions remain open under Section 8.

| Neo layer | Keypad position and expected character | Count |
|---|---|---:|
| 2 | KP1 ♦, KP3 ♠, KP4 ♣ | 3 |
| 3 | KP7 ↕, KP9 U+20D7 COMBINING RIGHT ARROW ABOVE | 2 |
| 4 | KP− ∖, KP+ ∓ | 2 |
| 5 | KP× ⊙, KP5 ⊶ | 2 |
| 6 | KP÷ ∣, KP− ∸, KP+ ∔, KP1 ⌊, KP2 ⋃, KP3 ⌋, KP5 ⊷, KP7 ⌈, KP8 ⋂, KP9 ⌉ | 10 |

### 12.2 Remaining layout and keycap decisions

Evaluate exact lock LED colour components on hardware. Finalize keycap legends, symbols, colours and positioning under Section 9.

### 12.3 Architecture decisions

- Complete recovery planning and persistent configuration safeguards before deployment.

### 12.4 Outstanding validation

- Verify character output, interactive dead keys and fixed sequences on native Windows E1. Include pending dead keys, once-per-press output, overlapping characters, duplicate host identities and numeric input during selection.
- Verify shortcuts across Windows applications, especially symbols, overlapping keys, held modifiers and release order. Check dynamic selection and repeat.
- Test NEO-E1 and the approved interim switch behaviour on hardware, then test NEO-DE when integrated. Cover USB, Bluetooth, 2.4 GHz, manufacturer controls, encoder, indicators, power transitions, manufacturer configuration (including dynamic debounce, RGB and wireless settings), Launcher compatibility, persistence and recovery.
- Check held actions across mode and host transitions, interrupted sequences, pairing overlaps, first wake events, simultaneous lock indications and manufacturer status priority. Verify protected maintenance eligibility, cancellation timing, single execution, diagnostic colour cycling and exit without host navigation.
