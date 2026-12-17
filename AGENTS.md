# AGENTS.md

## 1. Project Context

This project implements a custom Neo-inspired keyboard firmware for the Keychron V6 Max ISO Encoder using the E1 host keyboard layout.

- Hardware: Keychron V6 Max ISO Encoder
- Upstream firmware: Keychron QMK fork
- Upstream branch: `2025q3`
- Base commit: `57e682caa0a821e6de1b589e6f983f266151ab02`
- Base tag: `neo-e1-base`
- Development branch: `neo-e1`
- Development environment: Ubuntu 24.04 LTS on WSL2

These instructions govern downstream project development. Apply upstream submission rules when preparing upstream contributions.

## 2. Architectural Principles

### QMK-native first

- Prefer existing QMK features over custom implementations.
- Inspect existing QMK and Keychron functionality before introducing new logic.
- Check the full behaviour of native features, including timing, overlapping presses, release order and modifier interactions. Avoid duplicating existing functionality.
- Justify custom implementations when native functionality is insufficient.

### E1-native first

- For NEO-E1, prefer direct native E1 combinations. Fixed native E1 keystroke sequences for individual characters are permitted. Do not emulate unavailable characters.
- Leave interactive dead-key state and composition to Windows E1. Accept its native repertoire as defined in `NEO-E1.md` Section 6.2. Do not implement composition engines, composition lookup tables or XCompose emulation in firmware.
- Avoid operating-system-specific workarounds wherever possible.
- Do not require additional host-side software beyond the E1 keyboard layout.
- Document any limitations or deviations from the functional specification.

### Minimal invasiveness

- Keep project-specific code within the dedicated `neo_e1` keymap whenever possible.
- Preserve the `default` and `keychron` keymaps unchanged. Use `keychron` as the reference implementation.
- Avoid unrelated refactoring, formatting changes and dependency updates.
- Preserve the ability to incorporate future upstream changes.

## 3. Hardware and Manufacturer Features

- Preserve USB, Bluetooth, 2.4 GHz, rotary encoder, RGB, battery and power management, required manufacturer diagnostics, factory reset, bootloader and recovery functionality. Evaluate dependencies before proposing any change.
- Before introducing a custom layer architecture, evaluate layer indices, physical switches, manufacturer keycodes, encoder mappings, manufacturer configuration and persistent storage together.
- Preserve QMK and Keychron event processing. Consume only intended events and preserve key-release and modifier semantics.
- Define the custom layout exclusively in version-controlled firmware source. Dynamic keymap and layer editing and VIA macros are unnecessary. VIA may be disabled.
- Preserve the manufacturer configuration protocol and capabilities, especially dynamic debounce, RGB and wireless settings. Treat these separately from VIA dynamic keymaps. Preserve Keychron Launcher compatibility wherever practical without adding complexity solely for dynamic editing.
- Preserve the logical EEPROM layout. The user accepts possible loss or reinitialization of settings during authorized standard BIN flashes and rollback. This does not authorize independent resets, shared manufacturer code changes or deployment.
- Preserve hardware debounce behaviour. Evaluate tap-hold timing separately.

## 4. Code Quality

- Prefer simple, readable and maintainable solutions.
- Follow the [QMK C coding conventions](docs/coding_conventions_c.md).
- Avoid blocking delays. Account for interrupted sequences, transport changes, suspend and wake when managing state.
- Use descriptive names for custom keycodes, layers and functions.
- Avoid unnecessary abstractions and premature optimization.
- Avoid unexplained magic numbers.
- Comment non-obvious behaviour and technical decisions rather than obvious code.
- Keep documentation consistent with implementation.

## 5. Testing and Validation

Use systematic manual testing on the physical keyboard as the primary functional verification method after authorized deployment. Step 8.6.6, permanent automated test infrastructure and the interactive keyboard emulator are postponed. Reconsider them after the primary firmware is stable.

- Before building or testing, check for side effects such as automatic submodule synchronization. Never silently initialize, synchronize, update or replace dependencies or submodules.
- Compile after implementation changes. Retain compile-time assertions, targeted static checks and ELF inspection where linkage or configuration requires it. A successful build alone establishes no functional correctness.
- Once the primary mappings are complete, exhaustively validate every implemented character assignment and all 100 fixed sequence descriptors against the approved specifications and reference snapshots. Use a one-time check outside the repository without adding permanent infrastructure.
- Small temporary checks are permitted to resolve specific implementation issues or verify safety-critical invariants. Report which checks ran and which hardware checks remain pending.
- Verify and report firmware behaviour, HID output and host-side E1 character generation separately.
- Never claim that hardware behaviour has been verified unless it has actually been tested.

Reference firmware build:

```bash
make keychron/v6_max/iso_encoder:keychron SKIP_GIT=yes
```

Custom firmware build:

```bash
make keychron/v6_max/iso_encoder:neo_e1 SKIP_GIT=yes
```

Follow [the deployment workflow](ARCHITECTURE.md#868--deployment-persistence-and-recovery). Review the source, confirm the V6 Max ISO Encoder target, compile and verify the standard QMK BIN in Ubuntu WSL. Confirm availability of the accepted rollback firmware at `~/projects/keychron-firmware-backups/legacy-v6-max/keychron_v6_max_iso_encoder_neo-via.bin`. Obtain explicit user authorization for each flash, including rollback. Use QMK Toolbox on Windows and verify functionality manually after each flash. Rollback restores firmware only. No MCU readback, separate EEPROM backup or installed-image comparison is required.

## 6. Development Workflow

For each implementation task:

1. Inspect the relevant existing implementation.
2. Identify applicable native QMK and E1 functionality.
3. Identify uncertainties, dependencies and potential side effects.
4. Obtain all required approvals.
5. Implement the smallest coherent change.
6. Compile and perform the applicable checks in Section 5.
7. Summarize the changes, test results and remaining limitations.

Do not implement unrelated functionality without being asked.

## 7. Git Strategy

- Keep changes small, coherent and reviewable.
- Preserve the original upstream history and base tag.
- Do not modify upstream references without explicit approval.
- Do not commit generated firmware binaries or build artifacts.
- Do not create commits, push changes or rewrite Git history without explicit approval.
- Record the initial working-tree state and never discard user changes. Distinguish known user edits and expected task changes from unexpected changes. Report unexpected changes before proceeding.

## 8. Decision-Making and Communication

Routine implementation decisions may be made autonomously within the approved architecture and functional requirements.

Resolve conflicts in descending order of precedence. This order never waives an explicit approval requirement.

1. Explicit user instructions and approval requirements
2. Preservation of user data and recoverability
3. Approved functional requirements
4. Manufacturer functionality except where changes are approved
5. Architectural preferences
6. Implementation and style preferences

Explicit approval is required for:

- Significant architectural or functional decisions
- Deviations from `NEO-E1.md`
- Individual replacements or omissions of Neo2 assignments under Section 8 of `NEO-E1.md`
- Changes to manufacturer functionality
- Changes to QMK core, hardware-specific code or shared build and test infrastructure
- Introduction of external dependencies
- Changes to debounce behaviour
- Destructive operations
- Each individual firmware flash. Never flash automatically.

When reporting completed work, include:

- A summary of changes
- Relevant technical decisions
- Modified files
- Compilation and test results
- Known limitations and unresolved questions

Be transparent about assumptions, uncertainty and incomplete validation.

## 9. Functional Specification

`NEO-E1.md` is the authoritative functional specification for this project.

Repository analysis and preparation may proceed while the specification is missing or incomplete. Ask for clarification before implementing unspecified or ambiguous behaviour. Never invent requirements.

Do not silently resolve conflicts between the specification and the implementation.

If a requirement cannot be implemented using the approved architecture, explain the limitation and propose alternatives before proceeding.

Do not change functional requirements merely to simplify implementation.

## 10. Reference Snapshots

Use reference snapshots only for temporary development analysis. Keep firmware builds and runtime independent of them. The finished firmware and project documentation must suffice for maintenance without the snapshots or temporary checks.

Fresh clones intentionally omit some snapshots. If a task needs a missing file, consult the README in its reference directory and ask the user to provide it. Never silently substitute versions or force-add ignored files.
