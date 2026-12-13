# Neo-E1 reference snapshots

Snapshots are temporary development material. Firmware builds and runtime must
remain independent of them. The finished firmware, functional specification and
tests must suffice for maintenance.

Fresh clones intentionally omit five files with unresolved redistribution
permissions. Only request them for analysis that needs them. See the
[Neo2](neo2/README.md) and [Windows E1](e1-windows/README.md) guides for
sources and expected hashes.

Use the Neo specification to determine intended behaviour. Use implementation
references to interpret or cross-check it, and exported tables to predict host
output. Record disagreements for review before changing expectations. The
project requirements belong in `NEO-E1.md`.

## Neo2 target

Both UTF-8 files come from the official Neo project. Their exact upstream
revisions and redistribution permissions remain unverified. Keep both local.

- `neo2/neo20.txt` is the authoritative functional specification for Neo2.
  Its diagrams and prose define the six layers, keypad, modifier combinations,
  locks, dead keys and distinctions between visually similar characters.
- `neo2/XCompose` supplements the specification with keysym sequences and
  output strings. Preserve escapes and multi-character results. Successful
  sequences alone do not define cancellation, invalid input or timing.

Parsing each rule as a sequence of keysym tokens and a quoted output yielded
8,836 unique sequences in 8,836 rules, with one to six input tokens and no
strict prefix conflicts. This checks the data structure only. It does not
establish that a Compose engine accepts every rule or that every rule is
mandatory for Neo2.

## XKB implementation reference

These supplementary machine-readable files come from **xkeyboard-config**,
Ubuntu package `xkb-data` version `2.41-2ubuntu1.1`. The six XKB paths below
are relative to `/usr/share/X11/xkb/`. All six snapshots and the package
copyright file matched their installed copies byte for byte during review.
This selection is incomplete as a standalone XKB installation.

| Snapshot under `neo2/xkb/` | Purpose |
| --- | --- |
| [symbols/de](neo2/xkb/symbols/de#L374-L532) | `de(neo_base)` defines the keys. `de(neo)` includes it and selects modifier and lock definitions. |
| [symbols/level3](neo2/xkb/symbols/level3) | Neo Mod3 selectors on Caps and Backslash positions |
| [symbols/level5](neo2/xkb/symbols/level5) | Neo Mod4 selectors and locking on LSGT and Right Alt |
| [symbols/shift](neo2/xkb/symbols/shift) | Both-Shift Caps Lock behaviour |
| [types/level5](neo2/xkb/types/level5#L93-L188) | Modifier combinations, level selection, locks and preserved Shift |
| [compat/level5](neo2/xkb/compat/level5) | Interpretation of LevelFive actions |
| [COPYRIGHT](neo2/xkb/COPYRIGHT) | Package copyright and licence notices from `/usr/share/doc/xkb-data/copyright` |

Retain the package notices and consult the applicable terms for each file.
They do not establish permissions for the separate Neo or Windows exports.

### XKB levels and Neo2 layers

The [column legend](neo2/xkb/symbols/de#L388-L392) uses XKB LevelThree for
Neo Mod3 and LevelFive for Neo Mod4. The table shows unlocked selectors.
Consult each key's type and symbols for lock and Shift handling.

| XKB level | Neo selector | Neo2 layer |
| --- | --- | --- |
| 1 | None | 1 |
| 2 | Shift | 2 |
| 3 | Mod3 | 3 |
| 4 | Shift + Mod3 | 5 |
| 5 | Mod4 | 4 |
| 6 | Shift + Mod4 | Pseudo-layer (Shift with layer 4) |
| 7 | Mod3 + Mod4 | 6 |
| 8 | Shift + Mod3 + Mod4 | No numbered Neo2 layer assigned in the legend |

These numbers describe XKB symbol columns only. They impose no firmware layer numbering.

## Windows E1 host

The authoritative host implementation is native Windows **German Extended
(E1)**, `kbdgre1.dll`. The files below are local exports from kbdlayout.info.
The [originally selected download page](https://kbdlayout.info/KBDGRE1/10.0.27686.1000)
identifies **10.0.27686.1000**, while the KLC header reports **10.0.29667.1000**.
The discrepancy remains unresolved. Neither XML file establishes its source DLL
version. Verify the installed DLL version and SHA256 separately before runtime validation.

| Local file under `e1-windows/` | Use |
| --- | --- |
| `kbdgre1-internal.xml` | Primary structural export. ASCII XML containing scan-code tables, virtual keys, modifier masks, character assignments and dead-key state transitions. Table version 1 is internal metadata. |
| `kbdgre1.xml` | Primary behavioural export. UTF-8 XML with physical keys, modifiers, lock conditions and nested dead-key tables. Read both `Text` and `TextCodepoints`. |
| `kbdgre1.klc` | Supplementary cross-check and DLL provenance. UTF-16LE with BOM, KLC version 1.0, locale `de-DE`, 50 layout rows and six shift states (0, 1, 2, 3, 6, 7). |

The KLC carries “© Microsoft Corporation. All rights reserved.” Redistribution
permissions for all three exports remain unverified. Keep the three exports local.

### Structural validation

- Both XML files parsed directly from their original bytes. Linux `file`
  reports `data` for `kbdgre1.xml`, which starts with `<KeyboardLayout` and
  contains a literal U+007F at byte offset 23041 (zero-based). Preserve it.
- Both XML exports contain the same 153 assigned scan codes after excluding
  unassigned base entries and including E0/E1 prefixes. The KLC covers a subset.
- All three exports agree on 1,508 distinct transitions across 92 dead-key
  states. Compare current state, input, result and continuation flag after
  collapsing repeated nested tables. Of these transitions, 1,399 produce
  terminal output and 109 enter another dead-key state.

These checks establish agreement among the exported tables. They cannot verify
the installed DLL, Windows input handling, application behaviour or actual HID output.

## Snapshot integrity

SHA256 covers original bytes, including BOMs and line endings. Paths are relative
to this directory. The manifest includes local-only files that a fresh checkout
will lack. Git ignores those files and disables line-ending conversion for
snapshots. Hashes identify copies without authenticating their origin.

```text
c1963a44fc8ffa12ed8467ece0e0fa2a215768f9f6db0015da85fdcaeadea3b5  neo2/neo20.txt
445facbeb1b88dbea735f87673332b62cc5ab432c5819963cf0972a9228378a9  neo2/XCompose
648621d1a2180678818eb393565849bbc8b332cc521c21e009d948ea5541b3c3  neo2/xkb/COPYRIGHT
e07406a8982fa3fc94c9bbedbd6a3e3a0159d3e7426960e3b60d7f5bcb8bba1a  neo2/xkb/compat/level5
54f76dbf6d4366838ba646262407cefab390763e371c8ab46db59607468e384a  neo2/xkb/symbols/de
5163e13327fb49de204683b8bd0e4fe21cbf66193e51ca7132bd777d1e26fd13  neo2/xkb/symbols/level3
d5a6af25714fa768177862b3ffbc5e38d9ec22784aae962f4a4e43f60221036d  neo2/xkb/symbols/level5
8bd3a36b2e5e0c246613cd00af5600b6d2cc5c9a02f490be5c8d8a7790240c6b  neo2/xkb/symbols/shift
faabfcdb7c1324c3787846fb82e03746a0644d58e671907bd4e8ede308a4e652  neo2/xkb/types/level5
c13eee454b2ba0ad24b54be9438e41af1ed242379658710e465ecb3ff5e5d908  e1-windows/kbdgre1-internal.xml
1c0542a16d581d80a03388362c3046ce37d3582cc38e7863a76cc6f7f240953d  e1-windows/kbdgre1.klc
aa5166d661951b9b6161a815403614326c0355d0a791c32191ee3e932f1b1b34  e1-windows/kbdgre1.xml
```
