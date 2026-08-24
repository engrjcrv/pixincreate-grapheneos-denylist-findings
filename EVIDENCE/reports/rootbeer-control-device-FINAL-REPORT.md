# NBV3 FORCE_DENYLIST_UNMOUNT definitive control experiment

## A. Preflight

Evidence file: `preflight.txt`

- Exactly one ADB device: `<redacted-device-serial> device`
- Device: `shiba`
- Slot: `_b`
- Verified boot: `green`
- vbmeta state: `locked`
- Boot completed: `1`
- Magisk: `30800`, `381ded74:MAGISK:D`
- Magisk DB state: `denylist=0`, `zygisk=1`
- Shamiko unchanged: `v1.2.5 (414)`, unsupported description retained, no `disable` marker
- Control ZIP SHA256 verified: `2c2b78551703782dd4c00870f26fe2bc9f3b2eca131143820970f855f66470ac`

## B. Installation result

Evidence file: `install.txt`

Installed only:

```text
/data/local/tmp/nbv3-compat-control.zip
```

Magisk install output:

```text
- Extracting module files
- Done
```

## C. Whether reboot was required

Yes. Zygisk module activation required reboot.

Performed exactly one normal reboot.

Post-reboot evidence: `post-reboot.txt`

- Device remained `shiba`
- Slot remained `_b`
- Verified boot remained `green`
- vbmeta state remained `locked`
- root worked
- Magisk worked
- Zygisk remained `1`
- DenyList enforcement remained `0`

Active modules after reboot:

```text
nbv3_compat_control
zygisk_shamiko
```

## D. Fresh target PID

Evidence files: `fresh-launch.txt`, `rootbeer.pid`

Fresh RootBeerFresh PID:

```text
4251
```

## E. Control-module logs

Evidence file: `log-search.txt`

```text
08-24 19:46:37.750  4251  4251 I NBV3-COMPAT: [NBV3-COMPAT] TARGET MATCH
08-24 19:46:37.750  4251  4251 I NBV3-COMPAT: [NBV3-COMPAT] FORCE_DENYLIST_UNMOUNT REQUESTED
```

## F. Magisk DO_REVERT_UNMOUNT logs

Evidence file: `log-search.txt`

```text
08-24 19:46:37.750  4251  4251 I Magisk  : zygisk64: [NBV3-DIAG] setOption ENTER opt=0
08-24 19:46:37.750  4251  4251 I Magisk  : zygisk64: [NBV3-DIAG] FORCE_DENYLIST_UNMOUNT REQUESTED
08-24 19:46:37.750  4251  4251 I Magisk  : zygisk64: [NBV3-DIAG] DO_REVERT_UNMOUNT SET flags=0x16
```

Shamiko still requested only option 1 first:

```text
08-24 19:46:37.750  4251  4251 I Magisk  : zygisk64: [NBV3-DIAG] setOption ENTER opt=1
08-24 19:46:37.750  4251  4251 I Magisk  : zygisk64: [NBV3-DIAG] setOption OTHER opt=1
```

Then the control module requested option 0.

## G. revert_unmount logs

Evidence file: `log-search.txt`

```text
08-24 19:46:37.754  4251  4251 I Magisk  : zygisk64: [NBV3-DIAG] unshare CLONE_NEWNS flags=0x20000 ctx_flags=0x16
08-24 19:46:37.754  4251  4251 I Magisk  : zygisk64: [NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount BEGIN
08-24 19:46:37.766  4251  4251 I Magisk  : zygisk64: [NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount END
```

No `DO_REVERT_UNMOUNT NOT SET` line was present for the fresh target launch.

## H. Target mountinfo before/after

Evidence files:

- `rootbeer-4251-mountinfo.txt`
- `rootbeer-4251-mountinfo-after-ui.txt`
- `target-namespace-visibility.txt`
- `target-namespace-visibility-after-ui.txt`

Target mountinfo grep for these patterns returned no matches:

```text
magisk
zygisk
debug_ramdisk
system_ext/bin
libzygisk
```

This means the relevant Magisk tmpfs/bind mount entries disappeared from the RootBeerFresh mount namespace.

Note: `/proc/4251/maps` still showed `libzygisk_bridge.so` mappings because the library had already been mapped before/around specialization. This is not a mount visibility failure; namespace file-path visibility and mountinfo showed absence.

## I. Target file visibility before/after

Root/global namespace before app launch showed artifacts present:

Evidence file: `before-fresh-launch.txt`

```text
PRESENT /system_ext/bin/su
PRESENT /system_ext/bin/magisk
PRESENT /debug_ramdisk/magisk
PRESENT /system/lib64/libzygisk_bridge.so
PRESENT /system/lib64/libzygisk_impl.so
```

Inside RootBeerFresh PID `4251` mount namespace after FORCE_DENYLIST_UNMOUNT:

Evidence file: `target-namespace-visibility.txt`

```text
ABSENT /system_ext/bin/su
ABSENT /system_ext/bin/magisk
ABSENT /debug_ramdisk/magisk
ABSENT /system/lib64/libzygisk_bridge.so
ABSENT /system/lib64/libzygisk_impl.so
```

After RootBeerFresh UI checks, still absent:

Evidence file: `target-namespace-visibility-after-ui.txt`

```text
ABSENT /system_ext/bin/su
ABSENT /system_ext/bin/magisk
ABSENT /debug_ramdisk/magisk
ABSENT /system/lib64/libzygisk_bridge.so
ABSENT /system/lib64/libzygisk_impl.so
```

## J. RootBeerFresh individual results

Evidence files:

- `rootbeer-current.png`
- `rootbeer-current-scroll1.png`
- `rootbeer-current.xml`
- `rootbeer-scroll1.xml`
- `rootbeer-ui-text.txt`

Visible individual rows from screenshots:

```text
Root Management Apps: pass/check
Potentially Dangerous Apps: pass/check
Root Cloaking Apps: pass/check
TestKeys: pass/check
BusyBoxBinary: pass/check
SU Binary: pass/check
2nd SU Binary check: pass/check
For RW Paths: pass/check
Dangerous Props: pass/check
Root via native check: pass/check
SE linux Flag Is Enabled: fail/red X
Magisk specific checks: pass/check
Magisk UDS check: pass/check
```

Overall label remained `ROOTED*`, but this was not the primary criterion and appears attributable to non-mount artifact checks such as SELinux flag.

## K. EXACT ANSWER

```text
YES — FORCE_DENYLIST_UNMOUNT SUFFICIENT
```

All PASS criteria were met:

1. `[NBV3-COMPAT] FORCE_DENYLIST_UNMOUNT REQUESTED` occurred.
2. `[NBV3-DIAG] DO_REVERT_UNMOUNT SET` occurred.
3. `[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount BEGIN` occurred.
4. `[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount END` occurred.
5. Target namespace no longer exposed the relevant Magisk tmpfs/bind mounts or files.

Therefore:

```text
FORCE_DENYLIST_UNMOUNT alone is sufficient for the missing mount-hiding behavior
on the current Pixincreate Magisk + NBv3 + GrapheneOS environment.
```

This proves the missing request is sufficient to explain the RootBeerFresh mount visibility problem.

## L. Next branch based only on this answer

The next investigation branch is Shamiko option-selection/compatibility behavior, not Magisk unmount mechanics.

Specifically:

```text
Determine why Shamiko 414 requests only setOption(1) and not setOption(0)
on this Pixincreate environment.
```

Do not modify Magisk, NativeBridge, Zygisk core, or Shamiko as part of this completed control experiment.
