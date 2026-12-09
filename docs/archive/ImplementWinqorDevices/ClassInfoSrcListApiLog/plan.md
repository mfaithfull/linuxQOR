---
Type: Plan
Title: "Implement ClassInfo, SourceList and ApiLog"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Scaffold ClassInfo, SourceList and ApiLog
    Status: Atomic
    Content:
  - Title: Wrap the ClassInfo families
    Status: Refined
    Content: ./ClassInfoFamilies/plan.md
  - Title: Wrap the SourceList families
    Status: Atomic
    Content:
  - Title: Wrap the ApiLog families
    Status: Atomic
    Content:
---

## Goal

Wrap the 50 `SetupApi` members of the class-information, source-list, and API-log families behind the
stateless `ClassInfo`, `SourceList` and `ApiLog` types, per design §4.9-§4.11, with the D151-legal live
tests on the three always-succeeding members only (D161 §6).

## Resume

Cursor 4 - all four items executed 9 Dec 2026 (phase 6). Item 1 (scaffold) landed `InfClassInfo` in
`types.h` (with its `guid.h` include), the three headers (`classinfo.h`, `sourcelist.h`, `apilog.h`) with the
full design §4.9-§4.11 surfaces, the three `.cpp` skeletons, the `io/devices/CMakeLists.txt` sources and the
`purpose.md` file-table rows; `winqor_devices.dll` built exit 0 and the three headers' includes are portable
(no system, no `winqor_api*` header). Item 2 (ClassInfo families, 30 members) executed via the terminal child
`./ClassInfoFamilies/plan.md` (cursor 4 there) - all four `Atomic` slices closed; see that child's Resume for
the per-slice detail and the `PCWSTR` empirical finding. Item 3 (SourceList, 11 members `:363-374`) landed
`Set` (the `std::vector<std::wstring>` marshalled to the `PCWSTR*` array), `CancelTemporary`, `Add`, `Remove`
and `Query` over `SetupQuerySourceListW` + `SetupFreeSourceListW` folded into one RAII-in-cpp call via the
file-local `SourceListFreeGuard` (the free runs on every exit path, D161 §3), plus the D161 §6 live test
`test/devices/test_sourcelist.cpp` (`SourceList::Query` succeeds on any host; two consecutive queries report
the same count) wired into `test/devices/CMakeLists.txt`. Item 4 (ApiLog, 9 members `:445-469`) landed
`OpenLog`/`CloseLog`/`LogError` (the A/W pair collapsed to `SetupLogErrorW`), `ThreadLogToken`/
`SetThreadLogToken`, the two non-template formatted-writer hops `WriteTextLogFormatted`/
`WriteTextLogErrorFormatted` (the `std::format` templates in `apilog.h` forward here; the SDK writers are
ANSI-only and `kernel32.h` wraps no `WideCharToMultiByte`, so the wide message is narrowed per char with
`static_cast<char>` - a documented lossy boundary, D161 §4), and `WriteTextLogInfLine` borrowing
`const InfFile&` + `const InfLine&` through a field-for-field local `::INFCONTEXT` copy (inffile.cpp
FindNextLine precedent) and `inf.nativeHandle()`; plus the D161 §6 live test `test/devices/test_apilog.cpp`
(`ThreadLogToken()` returns without error; two consecutive reads report the same token) wired into
`test/devices/CMakeLists.txt`. One build fix landed with item 4: `setupapi.h:4901` defines the `LogSeverity`
macro as `DWORD`, which expanded the phase-2 `qor::platform::win::LogSeverity` enum in the `apilog.cpp`
bodies - fixed with `#undef LogSeverity` after the setup.h include (the `messagebox.cpp:33` precedent).

Phase-6 member cut confirmed: 50 members (30 + 11 + 9), every member owned exactly once (D147; D161 §5). The
three D161 §6 live tests landed (`BuildClassInfoList`, `SourceList::Query`, `ThreadLogToken()`); everything
else is compile-verified (D151). One empirical finding recorded: `SP_LOG_TOKEN` is `DWORDLONG`
(spapidef.h:28, 64-bit), contradicting design §4.10/D161 §4's "DWORD-sized" claim - the portable token stays
`std::uint32_t` per the locked decision (the defined `LOGTOKEN_*` values are small, so the carry is
lossless); the discrepancy is recorded here and in the `apilog.h`/`apilog.cpp` comments. `winqor_devices.dll`
and `QORTestDevices.exe` build exit 0 and the executable exits 0 with all 60 cases passing (57 carried + the
three new cases). The subtree below this node is terminal.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 6 - phase 6, the stateless
  phase (no new handles; everything here is a static class).
- Inputs (must be executed first): the sibling children `../../ApiRegistryAndRegKey/plan.md` (the
  `winqor_devices` target and the `test/devices` harness exist and build),
  `../../VocabAndDeviceInfoList/plan.md` (`RegProperty`, `DevPropKey`, `RegPropertyType`, `LogSeverity`
  landed - no new `structures.h` vocabulary is needed this phase, D161 §5), and
  `../../InfFileAndInfLine/plan.md` (`InfFile` landed with the native-handle/context accessor -
  `WriteTextLogInfLine` borrows `const InfFile&` + `const InfLine&`, D161 §4). Phase 5
  (`../../FileLogAndClassImageList/plan.md`) executes before this one in cursor order but nothing here
  consumes it.
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): class information 6
  (`:131-136`), INF class lookup and class information list 5 (`:140-144`), class information Ex 6
  (`:148-153`), class reg keys 3 (`:161-163` - the family's four install actions `:157-160` go to
  `DeviceManager` in phase 7), class property 6 (`:167-172`), class registry property 4 (`:176-179` -
  the family's custom device property pair `:180-181` is owned by phase 2), source list set/cancel/
  add/remove 7 (`:363-369`), source list query/free 4 (`:371-374` - `SetupPromptForDiskA/W` `:375-376`
  go to phase 7), API log and thread text log 9 (`:445-469` - the measured count; the design §5 row's
  6 is wrong). 30 + 11 + 9 = 50, every member owned exactly once (D147 partition; cut locked by D161
  §5).
- Design §4.11 maps `ClassInfo` (statics): the name/description/GUID lookups, `GetINFClass` returning
  the `InfClassInfo` value (D161 §2), `BuildClassInfoList`, the class property and class reg-key
  surface. The machine-qualified Ex variants fold into the base wide-only methods as a trailing
  optional `const std::wstring* machineName` parameter; the SDK `Reserved` parameters are dropped
  (D161 §1 - the wide-only boundary makes the fold lossless). Design §4.9 maps `SourceList`: `Set`,
  `CancelTemporary`, `Add`, `Remove`, and `Query` folding Query + Free into one RAII-in-cpp call
  returning `std::vector<std::wstring>` (D161 §3 - the raw `PCWSTR**` never crosses the boundary).
  Design §4.10 maps `ApiLog`: the log open/error/close, the thread log token, and the text-log writers
  as `std::format` templates whose formatted-writer hop lives in `apilog.cpp` (D161 §4 - no
  `winqor_api*` header crosses the boundary in the template body).
- A/W note: A/W pairs collapse to one wide-only method; the `.cpp` selects W (root Context).
- Test policy (D151 hard constraint + D161 §6): live shape tests only where the call always succeeds
  on any host - `BuildClassInfoList` (+Ex fold), `SourceList::Query` (the vector may be empty), and
  `ApiLog::ThreadLogToken()`. Everything else is compile-verified only: the class name/description/GUID
  lookups are host-dependent, `GetINFClass` is INF-file dependent, and the Set/Add/Remove/Cancel/Free,
  Open/Close/LogError and text-log members mutate process-global state or write the log.

## Decisions

- `docs/agent/decisions/D161.md` - the six phase-6 decisions: the Ex-variant fold (§1), the
  `InfClassInfo` return (§2), the Query + Free fold (§3), the `std::format` template boundary (§4), the
  4-item cut with the recorded over-cap slices (§5), and the test policy (§6).
- `docs/agent/decisions/D151.md` - read-path-only tests; hard constraint.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 11- and 9-member slices use.
- `docs/agent/decisions/D158.md` - the phase-3 `InfFile`/`InfLine` accessors `WriteTextLogInfLine`
  borrows through.

## Scaffold ClassInfo, SourceList and ApiLog

One pass creating six files, one `types.h` edit, and two wiring edits (9 units):

1. Edit `io/devices/types.h`: add `InfClassInfo { qor::GUID ClassGuid; std::wstring ClassName; }` - a
   composite `std`-library type per design §2 (`structures.h` holds plain no-function structs only),
   landed with its first consumer (D161 §2; D159 §3 precedent).
2. `io/devices/classinfo.h` - `ClassInfo`: static class (stateless); the full design §4.11 surface
   declared (the three lookups + `BuildClassInfoList` with the optional `machineName` fold, `GetINFClass`
   returning `InfClassInfo` by value, the class property and class reg-key/registry-property surface).
   No system or `winqor_api*` include. License header + `// doc:` line.
3. `io/devices/sourcelist.h` - `SourceList`: static class; `Set`, `CancelTemporary`, `Add`, `Remove`,
   `Query` -> `std::vector<std::wstring>` (D161 §3). License header + `// doc:` line.
4. `io/devices/apilog.h` - `ApiLog`: static class; `OpenLog`/`LogError`/`CloseLog`,
   `ThreadLogToken()`/`SetThreadLogToken` carrying `std::uint32_t` (design §4.10 - `SP_LOG_TOKEN` is
   DWORD-sized), the `WriteTextLog`/`WriteTextLogError` `std::format` templates (D161 §4), the
   non-template formatted-writer hop declared here and defined in `apilog.cpp`, and
   `WriteTextLogInfLine` taking `const InfFile&` + `const InfLine&`. License header + `// doc:` line.
5. `io/devices/classinfo.cpp` + `io/devices/sourcelist.cpp` + `io/devices/apilog.cpp` - skeletons
   (includes and module-internal helpers only; the member bodies land in the slices). License header +
   `// doc:` line.
6. Edit `io/devices/CMakeLists.txt`: add the three `.cpp` files to the sources.
7. Edit `io/devices/purpose.md`: file-table rows for the six new files.

Inputs verified: sibling children executed (`winqor_devices` target, `test/devices` harness, the
phase-2 vocabulary, `InfFile` + accessor exist). Stop condition: building target `winqor_devices` exits
0 with zero error lines; a grep of `classinfo.h` + `sourcelist.h` + `apilog.h` for `#include` prints
only `winqor_common`/module-internal headers (no system, no `winqor_api*` header).

## Wrap the ClassInfo families

Child: `./ClassInfoFamilies/plan.md` (Level 2, terminal - four `Atomic` slices over 30 members: class
information 6 + Ex 6 folded per D161 §1 as one 12-member recorded over-cap slice, INF class lookup and
class information list 5, class property 6, class reg keys 3 + class registry property 4 grouped as one
7-member slice). Slice 2 lands the D161-allow-listed live test (`BuildClassInfoList` +Ex fold, shape
asserted, emptiness tolerated); slices 1, 3, 4 are compile-verified only (host-dependent lookups or
mutating members, D161 §6).

## Wrap the SourceList families

One pass over `sourcelist.cpp` plus one test file and one wiring edit (3 units; 11 SDK members
`:363-374` - recorded over-cap slice per D156 §2 / D161 §5):

1. `sourcelist.cpp` - `Set` over `SetupSetSourceListW` (`:364`, the `std::vector<std::wstring>`
   marshalled to the `PCWSTR*` array), `CancelTemporary` over `SetupCancelTemporarySourceList`
   (`:365`), `Add` over `SetupAddToSourceListW` (`:367`), `Remove` over
   `SetupRemoveFromSourceListW` (`:369`); `Query` over `SetupQuerySourceListW` (`:372`) +
   `SetupFreeSourceListW` (`:374`) folded into one RAII-in-cpp call returning
   `std::vector<std::wstring>` (D161 §3 - the free runs on every exit path). `SetupPromptForDiskA/W`
   (`:375-376`) go to `DeviceManager` in phase 7.
2. `test/devices/test_sourcelist.cpp` - the D161 §6 live case: `SourceList::Query` succeeds on any
   host (shape asserted; the vector may be empty). `Set`/`Add`/`Remove`/`CancelTemporary` mutate the
   process-global source list -> compile-verified only (D151).
3. Edit `test/devices/CMakeLists.txt`: add `test_sourcelist.cpp` to the `QORTestDevices` sources.

Inputs verified: the ClassInfo child above built green (`sourcelist.h` exists). Stop condition:
`winqor_devices` and `QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all
cases passing.

## Wrap the ApiLog families

One pass over `apilog.cpp` plus one test file and one wiring edit (3 units; 9 SDK members `:445-469` -
the measured count, the design's 6 is wrong; recorded over-cap slice per D156 §2 / D161 §5):

1. `apilog.cpp` - the non-template formatted-writer hop declared in `apilog.h` and defined here
   (D161 §4): the `WriteTextLog`/`WriteTextLogError` templates format to a `std::wstring` and forward
   to this hop; it calls the `setup.h` variadic member (`:456`, `:463`) with the finished string and an
   empty varargs tail, so no `winqor_api*` header appears in the template body. `OpenLog` over
   `SetupOpenLog` (`:445`), `LogError` over `SetupLogErrorW` (`:447`, the phase-2 `LogSeverity`),
   `CloseLog` over `SetupCloseLog` (`:448`), `ThreadLogToken`/`SetThreadLogToken` over `:449-450`
   (`std::uint32_t`); `WriteTextLogInfLine` (`:469`) borrows `const InfFile&` + `const InfLine&`
   through the phase-3 native-handle/context accessor.
2. `test/devices/test_apilog.cpp` - the D161 §6 live case: `ApiLog::ThreadLogToken()` returns without
   error. Everything else mutates process-global state or writes the log -> compile-verified only
   (D151).
3. Edit `test/devices/CMakeLists.txt`: add `test_apilog.cpp` to the `QORTestDevices` sources.

Inputs verified: the SourceList slice above built green (`apilog.h` exists). Stop condition:
`winqor_devices` and `QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all
cases passing.