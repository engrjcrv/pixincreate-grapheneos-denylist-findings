# GrapheneOS + Pixincreate Magisk: DenyList Unmount Compatibility Findings

This package is a technical contribution bundle for `pixincreate/Magisk` maintainers. It is intended as a thank-you and as reproducible evidence from one GrapheneOS device. It is **not** an official Pixincreate solution and it does **not** claim to fix Shamiko.

Certainty labels used throughout:

- **DEVICE-PROVEN**: observed on the tested Pixel 8 / GrapheneOS device.
- **SOURCE-PROVEN**: directly visible in source or public API headers.
- **STRONGLY INFERRED**: consistent with public issue statements and our observations, but not proven internally.
- **UNKNOWN**: not proven.

## 1. Why this was investigated

The Pixincreate fork made it possible to run root + Zygisk on GrapheneOS in this test environment. The remaining issue was hiding Magisk/Zygisk mount artifacts from DenyList-selected root-detection apps while DenyList enforcement remained disabled.

## 2. Environment

**DEVICE-PROVEN**:

- Device: Pixel `shiba`
- OS: GrapheneOS
- Android: 17 / SDK 37
- Pixincreate Magisk: 30.8 / `30800`
- Magisk version string: `381ded74:MAGISK:D`
- Verified boot state: green
- Device state: locked
- Zygisk: enabled
- DenyList enforcement: disabled
- Runtime: custom NBv3 split Zygisk runtime
- Shamiko: 1.2.5 / 414 installed

## 3. Problem observed

**DEVICE-PROVEN**:

- Magisk root works.
- Zygisk works.
- NBv3 NativeBridge v3 works.
- Shamiko 1.2.5 / 414 loads.
- Shamiko `onLoad()` executes.
- Shamiko `valid() = TRUE`.
- Shamiko `preAppSpecialize()` executes.

But on this environment Shamiko requests:

```text
setOption(1) = DLCLOSE_MODULE_LIBRARY
```

and does not request:

```text
setOption(0) = FORCE_DENYLIST_UNMOUNT
```

Therefore Magisk/NBv3's DenyList unmount cleanup is not triggered by Shamiko.

## 4. What was proven

**DEVICE-PROVEN**:

The missing mechanism is option 0, not a failure of NBv3's unmount implementation. A minimal Zygisk control module calling only:

```cpp
api->setOption(zygisk::FORCE_DENYLIST_UNMOUNT);
```

caused:

```text
DO_REVERT_UNMOUNT SET
→ unshare(CLONE_NEWNS)
→ revert_unmount()
→ Magisk/Zygisk mounts absent from target app namespace
```

## 5. Definitive FORCE_DENYLIST_UNMOUNT control result

**DEVICE-PROVEN**:

For DenyList-selected normal apps:

```text
PROCESS_ON_DENYLIST
→ FORCE_DENYLIST_UNMOUNT requested
→ setOption ENTER opt=0
→ DO_REVERT_UNMOUNT SET
→ unshare(CLONE_NEWNS)
→ revert_unmount BEGIN/END
→ tested Magisk/Zygisk artifacts absent
```

Tested DenyList apps:

- RootBeerFresh
- Advanced Root Checker
- JoeyKrim Root Check

Negative control:

- A non-DenyList application logged `deny-target=false`, did not request option 0, and retained Magisk/Zygisk mounts.

## 6. General DenyList compatibility module

Artifact name:

```text
Experimental DenyList FORCE_DENYLIST_UNMOUNT compatibility module for Pixincreate Magisk / GrapheneOS
```

This is an experimental proof-of-concept, not an official Pixincreate module.

**SOURCE-PROVEN public Zygisk API details**:

```cpp
PROCESS_ON_DENYLIST = (1u << 1)
FORCE_DENYLIST_UNMOUNT = 0
```

The module targets only app processes where:

```cpp
api->getFlags() & zygisk::PROCESS_ON_DENYLIST
```

and also avoids:

- `PROCESS_GRANTED_ROOT`
- child zygote
- non-normal app UID ranges

Then it calls only:

```cpp
api->setOption(zygisk::FORCE_DENYLIST_UNMOUNT);
```

Known hashes:

```text
ZIP SHA256 3fb7d28b9eb997ab936d89ce0ac0b8eb712c4983f5eb95b0898f0443005e0e0e
ELF SHA256 7fe607f8e7c04acca178db0b2e684608531d91aed1a969298ea58a1d86a65c6a
```

Files:

```text
CONTROL-MODULE/
```

## 7. Shamiko limitation observed

**STRONGLY INFERRED**:

Public Pixincreate issue discussion says Shamiko does not work on forked builds because Shamiko developers enforce app signature checks and support Official Magisk / Magisk Alpha. Our device behavior is strongly consistent with that:

- Pixincreate APK certificate differs from Official and Alpha.
- Shamiko reports unsupported environment.
- Shamiko still loads and executes normally.
- Shamiko does not request `FORCE_DENYLIST_UNMOUNT`.

**UNKNOWN**:

We did **not** prove Shamiko's internal certificate or identity gate from its closed-source obfuscated binary. We did not recover the exact internal branch condition.

Final status:

```text
Pixincreate → Shamiko compatibility problem: STRONGLY CORROBORATED
Exact internal Shamiko certificate/identity gate: UNKNOWN
```

## 8. MagiskBoot compression finding

During reconstruction of our NBv3 diagnostic build, we found a packaging/compression mismatch.

**SOURCE-PROVEN** in our reconstructed source tree:

```rust
opt.set_check_sum_type(CheckType::Crc32);
```

Known-good historical Pixincreate/NBv3 payloads used:

```text
XZ check = None
stream flags = 0000
```

We changed:

```diff
- opt.set_check_sum_type(CheckType::Crc32);
+ opt.set_check_sum_type(CheckType::None);
```

Result:

- `XZ check = None`
- `stream flags = 0000`
- round-trip decompression PASS

Rebuilt `magiskboot` SHA256:

```text
351fd804890b2837c57ad811d7943de75f56e547a8b0466f880158e524ba3cb2
```

Important limitation: this should be treated as a packaging/compression mismatch discovered during reconstruction of our NBv3 diagnostic build, not as a confirmed upstream Pixincreate bug.

## 9. Reproduction steps

High-level reproduction:

1. Use GrapheneOS + Pixincreate Magisk 30800 with Zygisk enabled and DenyList enforcement disabled.
2. Select root-detection apps in Magisk DenyList.
3. Observe Shamiko 414 loads and calls option 1 but not option 0.
4. Install/run the experimental general DenyList compatibility module.
5. Fresh-launch DenyList apps.
6. Confirm logs show option 0 and `DO_REVERT_UNMOUNT SET`.
7. Inspect target app mount namespace for absence of:
   - `/system_ext/bin/su`
   - `/system_ext/bin/magisk`
   - `/debug_ramdisk/magisk`
   - `/system/lib64/libzygisk_bridge.so`
   - `/system/lib64/libzygisk_impl.so`
8. Fresh-launch a non-DenyList app and confirm `deny-target=false`, no option 0, and artifacts remain visible.

Detailed logs and reports are in `EVIDENCE/`.

## 10. Limitations

- This is one device/environment.
- This is not a Shamiko fix.
- Shamiko internal certificate/identity gate was not proven.
- The module is experimental and intentionally minimal.
- It should not be represented as an official Pixincreate solution.
- The MagiskBoot compression change was found during reconstruction and needs maintainer review before any upstream conclusion.

## 11. Suggested upstream considerations

Would it make sense for Pixincreate's GrapheneOS-compatible Magisk to expose or document a supported mechanism for DenyList-targeted processes to request `FORCE_DENYLIST_UNMOUNT` independently of Shamiko compatibility?

This package is shared in case it helps improve GrapheneOS support or gives other users a clearer debugging path.
