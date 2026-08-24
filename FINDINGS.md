# Technical findings

## Certainty summary

### DEVICE-PROVEN

- Pixel `shiba` running GrapheneOS / Android 17 SDK 37.
- Pixincreate Magisk 30800 root works.
- Zygisk works.
- NBv3 NativeBridge v3 works.
- Shamiko 1.2.5 / 414 loads, is accepted, and executes `preAppSpecialize()`.
- Shamiko requests `setOption(1)`.
- Shamiko does not request `setOption(0)` in tested target launches.
- A minimal module requesting `FORCE_DENYLIST_UNMOUNT` triggers NBv3's unmount cleanup.
- The generalized module applies only to DenyList targets and not to a non-DenyList control app.

### SOURCE-PROVEN

- Public Zygisk API exposes `Api::getFlags()`.
- Public Zygisk API defines `PROCESS_ON_DENYLIST = (1u << 1)`.
- Public Zygisk API defines `FORCE_DENYLIST_UNMOUNT = 0`.
- The experimental module calls only `setOption(FORCE_DENYLIST_UNMOUNT)` as its functional action.
- The compression patch is exactly `CheckType::Crc32` → `CheckType::None` in `native/src/boot/compress.rs`.

### STRONGLY INFERRED

- Shamiko's unsupported/degraded behavior is consistent with public statements that Shamiko supports Official Magisk / Magisk Alpha signatures but not this forked environment.

### UNKNOWN

- The exact internal Shamiko certificate/identity gate.
- Whether Shamiko developers would consider supporting this environment.
- Whether the compression mismatch reflects an upstream Pixincreate issue or only this reconstructed diagnostic build.

## Runtime sequence observed

For DenyList target apps with the generalized module:

```text
[NBV3-GENERAL] deny-target=true
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT REQUESTED
[NBV3-DIAG] setOption ENTER opt=0
[NBV3-DIAG] FORCE_DENYLIST_UNMOUNT REQUESTED
[NBV3-DIAG] DO_REVERT_UNMOUNT SET flags=0x16
[NBV3-DIAG] unshare CLONE_NEWNS flags=0x20000 ctx_flags=0x16
[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount BEGIN
[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount END
```

For non-DenyList control app:

```text
[NBV3-GENERAL] deny-target=false
[NBV3-DIAG] DO_REVERT_UNMOUNT NOT SET
```

## RootBeerFresh result

Before requesting option 0, RootBeerFresh could see Magisk/Zygisk mount artifacts:

- `/system_ext/bin/su`
- `/system_ext/bin/magisk`
- `/debug_ramdisk/magisk`
- `/system/lib64/libzygisk_bridge.so`
- `/system/lib64/libzygisk_impl.so`

After `FORCE_DENYLIST_UNMOUNT`, those artifacts were absent from RootBeerFresh's target mount namespace.

Related checks became green, including SU binary checks, native root check, Magisk-specific checks, and Magisk UDS check. One separate check remained red: `SE linux Flag Is Enabled`. We do not claim the module makes RootBeerFresh fully green.

## NBv3 reconstruction note

The NBv3 split runtime reconstruction included:

- NativeBridge v3 bridge
- separate `zygisk_bridge`
- separate `zygisk_impl`
- bridge-owned unload
- stale/fail-closed cleanup

Deployment was device-proven: bridge loads, impl loads, Shamiko module delivery works, and NativeBridge v3 works. This is not presented as an official upstream Pixincreate patch.
