# Local Windows E1 exports

Fresh clones intentionally omit the three exports below because redistribution
permissions remain unverified. Only analysis that relies on these exports needs them.

The originally selected [kbdlayout.info page](https://kbdlayout.info/KBDGRE1/10.0.27686.1000)
lists version `10.0.27686.1000`. The KLC reports `kbdgre1.dll` version
`10.0.29667.1000`. Both XML source versions remain unverified. Ask the user
for the original exports and check their SHA256 hashes before using them here.

```text
c13eee454b2ba0ad24b54be9438e41af1ed242379658710e465ecb3ff5e5d908  kbdgre1-internal.xml
1c0542a16d581d80a03388362c3046ce37d3582cc38e7863a76cc6f7f240953d  kbdgre1.klc
aa5166d661951b9b6161a815403614326c0355d0a791c32191ee3e932f1b1b34  kbdgre1.xml
```

## Observed Windows installation

The user's work laptop reported native Windows E1 (`kbdgre1.dll`) version
`10.0.26100.2454`. The full SHA256 hash of the installed DLL was not recorded.
Compatibility with the reference exports above still requires practical validation
on that installation.
