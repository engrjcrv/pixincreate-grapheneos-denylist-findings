# NBV3 generalized FORCE_DENYLIST_UNMOUNT deployment test

Module:

```text
./CONTROL-MODULE/out/nbv3-compat-general.zip
SHA256 3fb7d28b9eb997ab936d89ce0ac0b8eb712c4983f5eb95b0898f0443005e0e0e
```

Evidence directory:

```text
./EVIDENCE/device-test
```

No Magisk source, NativeBridge, Zygisk core, Shamiko, SELinux, properties, OTA, or DenyList membership changes were made. DenyList enforcement remained OFF.

## A. Preflight

Evidence:

```text
artifact-precheck.txt
preflight.txt
preflight-safe.txt
```

Preflight verified:

```text
ADB devices: exactly one
serial: <redacted-device-serial>
device: shiba
Android: 17
SDK: 37
verifiedbootstate: green
vbmeta.device_state: locked
root: uid=0(root) context=u:r:magisk:s0
SELinux: Enforcing
Magisk versionCode: 30800
Magisk version: 381ded74:MAGISK:D
zygisk=1
denylist=0
Shamiko: v1.2.5 (414), installed
```

Current DenyList entries recorded:

```text
com.anu.developers3k.rootchecker|com.anu.developers3k.rootchecker
com.joeykrim.rootcheck|com.joeykrim.rootcheck
com.kimchangyoun.rootbeerFresh.sample|com.kimchangyoun.rootbeerFresh.sample
```

Pre-existing module note:

```text
nbv3_compat_control was already installed from the prior RootBeerFresh-only control experiment.
```

It was not removed or modified. This contaminates RootBeerFresh as a clean general-only sample, but the other two DenyList apps are clean evidence for generalized targeting.

## B. Install/reboot result

Evidence:

```text
install.txt
reboot.txt
```

Installed only:

```text
nbv3-compat-general.zip
```

Device-side ZIP hash matched expected:

```text
3fb7d28b9eb997ab936d89ce0ac0b8eb712c4983f5eb95b0898f0443005e0e0e
```

Install completed:

```text
- Extracting module files
- Done
```

Performed exactly one normal reboot for Zygisk module activation. Boot completed successfully.

## C. Active modules

Evidence:

```text
postboot.txt
postboot-settings-safe.txt
```

Postboot state:

```text
device: shiba
Android: 17 / SDK 37
verifiedbootstate: green
vbmeta.device_state: locked
boot_completed=1
root works
Magisk: 30800 / 381ded74:MAGISK:D
zygisk=1
denylist=0
```

Active modules included:

```text
nbv3_compat_general
zygisk_shamiko
```

Also still active from the previous approved control experiment:

```text
nbv3_compat_control
```

## D. Apps tested

Evidence:

```text
app-selection.txt
```

DenyList-targeted apps tested:

1. `com.kimchangyoun.rootbeerFresh.sample` — RootBeerFresh
2. `com.anu.developers3k.rootchecker` — Advanced Root Checker
3. `com.joeykrim.rootcheck` — Root Checker Basic

Negative control, not on DenyList:

4. `com.jcrv.idinspector`

## E. Per-app deny-target result

### RootBeerFresh

```text
PID=4363
[NBV3-GENERAL] package=com.kimchangyoun.rootbeerFresh.sample
[NBV3-GENERAL] deny-target=true
```

### Advanced Root Checker

```text
PID=4487
[NBV3-GENERAL] package=com.anu.developers3k.rootchecker
[NBV3-GENERAL] deny-target=true
```

### Root Checker Basic

```text
PID=4738
[NBV3-GENERAL] package=com.joeykrim.rootcheck
[NBV3-GENERAL] deny-target=true
```

### Negative control: Identifier Inspector

```text
PID=5081
[NBV3-GENERAL] package=com.jcrv.idinspector
[NBV3-GENERAL] deny-target=false
```

## F. Per-app option-0 logs

### RootBeerFresh

General module requested option 0, but prior `nbv3_compat_control` also requested option 0 for this same hardcoded app:

```text
[NBV3-COMPAT] TARGET MATCH
[NBV3-DIAG] setOption ENTER opt=0
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT REQUESTED
[NBV3-DIAG] setOption ENTER opt=0
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT COMPLETE
```

### Advanced Root Checker

Clean generalized-module request:

```text
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT REQUESTED
[NBV3-DIAG] setOption ENTER opt=0
[NBV3-DIAG] FORCE_DENYLIST_UNMOUNT REQUESTED
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT COMPLETE
```

### Root Checker Basic

Clean generalized-module request:

```text
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT REQUESTED
[NBV3-DIAG] setOption ENTER opt=0
[NBV3-DIAG] FORCE_DENYLIST_UNMOUNT REQUESTED
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT COMPLETE
```

### Negative control

No option 0 request from the generalized module:

```text
[NBV3-GENERAL] deny-target=false
```

No `setOption ENTER opt=0` appeared for `com.jcrv.idinspector`.

## G. Per-app revert_unmount logs

### RootBeerFresh

```text
[NBV3-DIAG] DO_REVERT_UNMOUNT SET flags=0x16
[NBV3-DIAG] unshare CLONE_NEWNS flags=0x20000 ctx_flags=0x16
[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount BEGIN
[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount END
```

### Advanced Root Checker

```text
[NBV3-DIAG] DO_REVERT_UNMOUNT SET flags=0x16
[NBV3-DIAG] unshare CLONE_NEWNS flags=0x20000 ctx_flags=0x16
[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount BEGIN
[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount END
```

### Root Checker Basic

```text
[NBV3-DIAG] DO_REVERT_UNMOUNT SET flags=0x16
[NBV3-DIAG] unshare CLONE_NEWNS flags=0x20000 ctx_flags=0x16
[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount BEGIN
[NBV3-DIAG] DO_REVERT_UNMOUNT -> revert_unmount END
```

### Negative control

```text
[NBV3-DIAG] unshare CLONE_NEWNS flags=0x20000 ctx_flags=0x6
[NBV3-DIAG] DO_REVERT_UNMOUNT NOT SET
```

Additional safety evidence: isolated Vanadium WebView sandbox child processes spawned by root-check apps logged `deny-target=false` and `DO_REVERT_UNMOUNT NOT SET`.

## H. Per-app mountinfo/artifact visibility

Evidence files per app:

```text
app-*/mountinfo-retry.txt
app-*/mount-search-final.txt
app-*/artifact-visibility-final.txt
```

### RootBeerFresh

```text
ABSENT /system_ext/bin/su
ABSENT /system_ext/bin/magisk
ABSENT /debug_ramdisk/magisk
ABSENT /system/lib64/libzygisk_bridge.so
ABSENT /system/lib64/libzygisk_impl.so
mount-search-final.txt lines: 0
```

### Advanced Root Checker

```text
ABSENT /system_ext/bin/su
ABSENT /system_ext/bin/magisk
ABSENT /debug_ramdisk/magisk
ABSENT /system/lib64/libzygisk_bridge.so
ABSENT /system/lib64/libzygisk_impl.so
mount-search-final.txt lines: 0
```

### Root Checker Basic

```text
ABSENT /system_ext/bin/su
ABSENT /system_ext/bin/magisk
ABSENT /debug_ramdisk/magisk
ABSENT /system/lib64/libzygisk_bridge.so
ABSENT /system/lib64/libzygisk_impl.so
mount-search-final.txt lines: 0
```

### Negative control

```text
PRESENT /system_ext/bin/su
PRESENT /system_ext/bin/magisk
PRESENT /debug_ramdisk/magisk
PRESENT /system/lib64/libzygisk_bridge.so
PRESENT /system/lib64/libzygisk_impl.so
```

Negative-control mountinfo still showed Magisk/Zygisk mounts, including:

```text
/system_ext/bin/magisk
/debug_ramdisk
/system/lib64/libzygisk_bridge.so
/system/lib64/libzygisk_impl.so
```

## I. Per-app root-check/UI results, secondary evidence only

Evidence:

```text
app-*/ui-text.txt
app-*/screen.png
```

### RootBeerFresh

UI still reported:

```text
ROOTED*
```

But Magisk/Zygisk namespace artifacts were absent. This means remaining RootBeerFresh positives are not explained by those tested Magisk/Zygisk mount artifacts.

### Advanced Root Checker

UI reported:

```text
Your Pixel 8 is NOT Rooted
Root Management Apps: Not detected
SuperUser Binary: Not detected
Root Native: Not detected
Root Cloaking Apps: Not detected
```

### Root Checker Basic

UI reported:

```text
Sorry! Root access is not properly installed on this device.
```

### Identifier Inspector negative control

UI reported ordinary app/root status:

```text
ROOT ACCESS: NO
```

It retained Magisk/Zygisk namespace artifacts because it was not DenyList-targeted.

## J. Negative-control result

Negative control `com.jcrv.idinspector` passed:

```text
[NBV3-GENERAL] deny-target=false
no FORCE_DENYLIST_UNMOUNT REQUESTED
no setOption ENTER opt=0
DO_REVERT_UNMOUNT NOT SET
Magisk/Zygisk artifacts PRESENT
```

This verifies the generalized module is not globally hiding root from every app.

## K. Whether the generalized module works across DenyList targets

YES.

For all three currently selected DenyList apps:

```text
PROCESS_ON_DENYLIST / deny-target=true
→ NBV3-GENERAL requests FORCE_DENYLIST_UNMOUNT
→ NBV3-DIAG setOption ENTER opt=0
→ DO_REVERT_UNMOUNT SET
→ unshare(CLONE_NEWNS)
→ revert_unmount BEGIN/END
→ tested Magisk/Zygisk namespace artifacts absent
```

The strongest clean generalized-module evidence is from:

```text
com.anu.developers3k.rootchecker
com.joeykrim.rootcheck
```

RootBeerFresh also showed generalized-module `deny-target=true` and option-0 request, but it is contaminated by the already-installed old RootBeer-only `nbv3_compat_control` module.

## L. Unexpected side effects

No new unexpected side effects observed during this test.

Known caveat:

- `nbv3_compat_control` was already installed before this request and remained active. It duplicated option-0 requests only for RootBeerFresh. It did not affect the two other DenyList apps or the negative control.
- Shamiko still requested `setOption(1)` for tested app processes; this was expected and unchanged.
- Isolated WebView sandbox child processes remained `deny-target=false` and did not trigger forced unmount, matching the module safety gates.

## Final classification

GREEN — generalized DenyList targeting works.
