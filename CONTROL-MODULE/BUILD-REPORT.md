# NBV3 DenyList FORCE_DENYLIST_UNMOUNT general module

## A. Public Zygisk DenyList membership access

YES.

The bundled public Zygisk API header exposes:

```cpp
uint32_t zygisk::Api::getFlags();

enum StateFlag : uint32_t {
    PROCESS_GRANTED_ROOT = (1u << 0),
    PROCESS_ON_DENYLIST = (1u << 1),
};
```

So DenyList membership is accessible through public Zygisk API as:

```cpp
(api->getFlags() & zygisk::PROCESS_ON_DENYLIST) != 0
```

No Magisk private internals are required for the targeting decision.

## B. Exact targeting logic

Executed only in `preAppSpecialize()`.

The module requests `FORCE_DENYLIST_UNMOUNT` only if all are true:

```cpp
deny_target  = (api_->getFlags() & zygisk::PROCESS_ON_DENYLIST) != 0;
granted_root = (api_->getFlags() & zygisk::PROCESS_GRANTED_ROOT) != 0;
child_zygote = args->is_child_zygote != nullptr && *args->is_child_zygote;
normal_app   = (uid % 100000) >= 10000 && (uid % 100000) < 99000;

if (deny_target && !granted_root && !child_zygote && normal_app) {
    api_->setOption(zygisk::FORCE_DENYLIST_UNMOUNT);
}
```

Package/process name is logged from public `args->nice_name`; it is not used as a hardcoded allow/deny list.

## C. Source files

```text
./CONTROL-MODULE/src/nbv3_general.cpp
./CONTROL-MODULE/src/zygisk.hpp
./CONTROL-MODULE/module/module.prop
./CONTROL-MODULE/module/customize.sh
./CONTROL-MODULE/build.sh
```

## D. Build result

Build command:

```bash
bash ./CONTROL-MODULE/build.sh
```

Artifacts:

```text
./CONTROL-MODULE/module/zygisk/arm64-v8a.so
./CONTROL-MODULE/out/nbv3-compat-general.zip
```

Build output confirms:

```text
ELF 64-bit LSB shared object, ARM aarch64, dynamically linked, for Android 35, stripped
```

## E. ELF SHA256

```text
7fe607f8e7c04acca178db0b2e684608531d91aed1a969298ea58a1d86a65c6a
```

## F. ZIP SHA256

```text
3fb7d28b9eb997ab936d89ce0ac0b8eb712c4983f5eb95b0898f0443005e0e0e
```

## G. Static safety audit

Audit file:

```text
./CONTROL-MODULE/out/STATIC-AUDIT.txt
```

Passes:

- AArch64 shared ELF: yes
- normal Zygisk entrypoint `zygisk_module_entry`: yes
- public Zygisk API only: yes
- no private Magisk symbols: yes
- no Shamiko dependency: yes
- no NativeBridge dependency: yes
- no hardcoded RootBeerFresh package: yes
- no libc/filesystem hooks: yes
- no mount/umount/unshare/ptrace imports or strings: yes, excluding required `FORCE_DENYLIST_UNMOUNT` log token
- no `setOption(1)` call in disassembly: yes
- `setOption(FORCE_DENYLIST_UNMOUNT)` encoded as `mov w1, wzr` before public API call: yes

Dynamic imports are only CRT/runtime boilerplate plus logging:

```text
__cxa_finalize
__cxa_atexit
__register_atfork
__cxa_guard_acquire
__cxa_guard_release
__android_log_print
```

Note: `src/zygisk.hpp` contains the public enum name `DLCLOSE_MODULE_LIBRARY = 1` because it is the upstream public header. The compiled ELF/ZIP does not contain a `DLCLOSE` string and the module source does not call that option.

## H. Exact device test procedure

Do not enable DenyList enforcement; keep:

```text
zygisk=1
denylist=0
```

After explicit approval to install:

1. Install ZIP:

```bash
adb push ./CONTROL-MODULE/out/nbv3-compat-general.zip /data/local/tmp/
adb shell su -c 'magisk --install-module /data/local/tmp/nbv3-compat-general.zip'
```

2. Reboot only if required for Zygisk module activation:

```bash
adb reboot
adb wait-for-device
```

3. Confirm Magisk state remains:

```bash
adb shell su -c 'magisk --sqlite "select * from settings where key in (\"zygisk\",\"denylist\")"'
```

Expected:

```text
zygisk=1
denylist=0
```

4. Identify currently installed DenyList-selected test apps. Use the existing Magisk UI/DenyList selection as source of truth; do not add a second module whitelist. Test at least:

- RootBeerFresh
- Advanced Root Checker
- one additional currently installed root-detection app, if selected in DenyList

5. For each package `$PKG`:

```bash
adb logcat -c
adb shell am force-stop "$PKG"
adb shell monkey -p "$PKG" -c android.intent.category.LAUNCHER 1
sleep 2
PID=$(adb shell pidof "$PKG" | tr -d '\r')
adb logcat -d > "${PKG}.logcat.txt"
adb shell su -c "cat /proc/$PID/mountinfo" > "${PKG}.mountinfo.txt"
adb shell su -c "nsenter -t $PID -m sh -c 'for p in /system_ext/bin/su /system_ext/bin/magisk /debug_ramdisk/magisk /system/lib64/libzygisk_bridge.so /system/lib64/libzygisk_impl.so; do if [ -e \"$p\" ]; then echo PRESENT \"$p\"; else echo ABSENT \"$p\"; fi; done'" > "${PKG}.artifact-visibility.txt"
```

6. Required evidence per app:

Module logs:

```text
[NBV3-GENERAL] preAppSpecialize
[NBV3-GENERAL] package=<package/process>
[NBV3-GENERAL] deny-target=true
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT REQUESTED
[NBV3-GENERAL] FORCE_DENYLIST_UNMOUNT COMPLETE
```

Magisk/NBV3 diagnostic logs:

```text
setOption ENTER opt=0
FORCE_DENYLIST_UNMOUNT REQUESTED
DO_REVERT_UNMOUNT SET
unshare CLONE_NEWNS
DO_REVERT_UNMOUNT -> revert_unmount BEGIN
DO_REVERT_UNMOUNT -> revert_unmount END
```

Namespace artifact visibility:

```text
ABSENT /system_ext/bin/su
ABSENT /system_ext/bin/magisk
ABSENT /debug_ramdisk/magisk
ABSENT /system/lib64/libzygisk_bridge.so
ABSENT /system/lib64/libzygisk_impl.so
```

Do not judge success from an app's overall rooted/not-rooted label; judge actual namespace/artifact visibility.

## I. Limitations

- Public Zygisk exposes `PROCESS_ON_DENYLIST`, so DenyList membership targeting is supported.
- Public `AppSpecializeArgs`/`getFlags()` do not expose a dedicated `magisk_app` boolean like NBV3's private diagnostic logs. This module therefore avoids private internals and uses only public safety gates: app-specialize lifecycle, DenyList flag, non-root-granted flag, non-child-zygote, and normal app UID range.
- If a future Magisk version changes `getFlags()` semantics, targeting must be revalidated.
- This pass intentionally stopped after build; no phone installation or runtime module test was performed.

## Final classification

GREEN — general DenyList-targeted compatibility module built.
