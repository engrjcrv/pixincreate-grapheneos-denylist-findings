# Shamiko 1.2.5 / 414 final dynamic-tracing attempt

Target package: `com.kimchangyoun.rootbeerFresh.sample`

Constraints honored: no Shamiko patching, no source changes, no OTA, no Magisk/Zygisk/NativeBridge config changes, no DenyList/Shamiko config changes, no new tracer install, no forced option 0 from Shamiko. Existing `nbv3_compat_control` remained installed from the prior approved control experiment.

## A. tracer/tool used

Attempted available non-mutating runtime tools only:

- `/proc/<pid>/maps` + logcat/NBV3 diagnostics
- local `readelf` against the exact Shamiko ELF
- Android `simpleperf` uprobe attempt
- Android `simpleperf` branch-stack attempt
- Android `simpleperf` CoreSight ETM smoke test

Result: no usable instruction-flow tracer was available under constraints.

Hard stops:

- no device `gdbserver`, `lldb-server`, `frida`, or `strace`
- `simpleperf --uprobe`: `probe events isn't supported by the kernel`
- `simpleperf -j any,u`: `branch stack sampling is not supported on this device`
- `simpleperf -e cs-etm:u`: `Unknown event_type 'cs-etm'`

Evidence files:

- `tooling-preflight.txt`
- `runtime-address-analysis.txt`
- `uprobe-attempt.txt`
- `branch-etm-feasibility.txt`
- `etm-attempt.txt`

## B. target PID

Initial evidence launch:

- PID `4781`

Final transient uprobe/trace launch:

- PID `4937`

Both launches reproduced Shamiko `setOption(1)`.

## C. load bias

For PID `4781`, Shamiko was already dlclosed by the time maps were collected, so it was not present as a stable mapped file. Load bias was inferred from NBV3's logged `dlsym(zygisk_module_entry)` pointer and the local ELF symbol value:

```text
dlsym_ptr=0xd8a800b25178
zygisk_module_entry_st_value=0xc8178
inferred_load_bias=0xd8a800a5d000
candidate_0xd2054_runtime=0xd8a800b2f054
candidate_0xd2058_runtime=0xd8a800b2f058
```

For PID `4937`, NBV3 logged:

```text
module[0] dlsym zygisk_module_entry=FOUND ptr=0xd1509f90b178
```

Thus equivalent inferred load bias:

```text
0xd1509f843000
```

and candidate runtime addresses:

```text
0xd1509f915054  # 0xd2054
0xd1509f915058  # 0xd2058 mov w1,#1
```

## D. executed block sequence into option=1

Not recovered.

Runtime-proven outer sequence only:

```text
module[0]=zygisk_shamiko selected_fd=13 send_fd=13
module[0] dlopen SUCCESS
module[0] dlsym zygisk_module_entry=FOUND
module[0] zygisk_module_entry about_to_call
module[0] valid=TRUE
module[0] accepted
module[0] preAppSpecialize ENTER
setOption ENTER opt=1
setOption OTHER opt=1
module[0] preAppSpecialize RETURN
```

No instruction/basic-block trace inside Shamiko was obtained.

## E. first meaningful condition

Inside Shamiko: not recovered.

First meaningful runtime input before Shamiko execution, from NBV3/Magisk:

```text
uid=10202
process=com.kimchangyoun.rootbeerFresh.sample
arch=64
flags=0x00000002
deny_target=true
deny_enforced=false
magisk_app=false
granted_root=false
should_load=true
```

This proves Shamiko was loaded for a DenyList target while DenyList enforcement was disabled, but does not prove Shamiko's internal branch condition.

## F. runtime input values

Recovered runtime inputs visible outside Shamiko:

```text
process=com.kimchangyoun.rootbeerFresh.sample
uid=10202
arch=64
flags=0x00000002
deny_target=true
deny_enforced=false
magisk_app=false
granted_root=false
should_load=true
module_count=2
module[0]=zygisk_shamiko z32=VALID z64=VALID
module[1]=nbv3_compat_control z32=INVALID z64=VALID
Shamiko fd size=3775808
Shamiko zygisk_module_entry ptr PID4781=0xd8a800b25178
Shamiko zygisk_module_entry ptr PID4937=0xd1509f90b178
```

Shamiko internal decoded/runtime values: not recovered.

## G. whether unsupported state is connected

Not dynamically proven.

Known state remains:

- `module.prop` reports `[❌ Unsupported environment]`
- Shamiko requests `setOption(1)` and does not request option `0`

This trace did not recover the internal branch/data path connecting unsupported-state generation to option `1`.

## H. whether cert/identity is involved

No runtime evidence recovered that cert/identity is involved.

This trace did not observe Shamiko certificate, package-signature, app identity, or decoded identity values. Cert/identity involvement remains unproven by runtime evidence.

## I. exact certainty stop

Certainty stops at the NBV3 API boundary:

```text
module[0] preAppSpecialize ENTER
setOption ENTER opt=1
setOption OTHER opt=1
module[0] preAppSpecialize RETURN
```

We can prove Shamiko executed `preAppSpecialize()` and called `setOption(1)`. We cannot prove which Shamiko basic blocks or internal conditions led there, because all available non-mutating tracers failed or were absent:

```text
gdbserver/lldb-server/frida/strace absent
simpleperf uprobes rejected by kernel
simpleperf branch stack unsupported
simpleperf cs-etm unavailable
Shamiko dlclosed before post-launch maps capture
```

## J. classification

RED.

Reason: actual runtime execution-flow recovery inside Shamiko was not feasible under the strict no-install/no-patch/no-config-change constraints on this device. The final attempt strengthened the boundary evidence and computed candidate runtime addresses, but did not recover the branch path into `mov w1,#1` / `setOption(1)`.
