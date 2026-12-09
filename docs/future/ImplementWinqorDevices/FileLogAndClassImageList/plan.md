---
Type: Plan
Title: "Implement FileLog and ClassImageList"
Parent: ../plan.md
Level: 1
Cursor: 3
Items:
  - Title: Scaffold FileLog and ClassImageList
    Status: Atomic
    Content:
  - Title: Wrap the FileLog families
    Status: Atomic
    Content:
  - Title: Wrap the ClassImageList families
    Status: Atomic
    Content:
---

## Goal

Wrap the 15 `SetupApi` members of the file log (9) and class icon/image list (6) families behind the
`FileLog` and `ClassImageList` singletons, per design §4.7/§4.8, with the one D151-legal live test
(`TheClassImageList()` initialization; D160 §5).

## Resume

Cursor 3 - all three items executed 9 Dec 2026 (phase 5). Item 1 (scaffold `Atomic`) landed the `FileLogInfo`
enum mirror and the `SPFILELOG_OEMFILE` enumerator (appended to the phase-2 `FileLogFlags` as `FileLogOemFile`,
sharing the `0x00000001` value the SDK gives it) in `common/structures.h`, `filelog.h`/`classimagelist.h` (the
full design §4.7/§4.8 surfaces declared with the `SingletonInstancer` wiring and the `TheFileLog()`/
`TheClassImageList()` accessors), the `filelog.cpp`/`classimagelist.cpp` skeletons, and the
`io/devices/CMakeLists.txt` + `purpose.md` wiring; `winqor_devices` built exit 0 with zero error lines and the
two headers' includes portable (no system, no `winqor_api*` header). Item 2 (FileLog families, 9 members
`:433-441`) landed the hybrid `Initialize`/`Shutdown` (D160 §1 - the static `Initialize` fixes the parameters,
otherwise the constructor self-initializes with `qor_setupapi.log` under `std::filesystem::temp_directory_path()`
and flags 0), `WriteLog`, `RemoveEntry` and the two-pass `Query` in `filelog.cpp`; all compile-verified only
(D160 §5 - the writers write and `Query` needs an entry the D151 rule cannot create). Item 3 (ClassImageList
families, 6 members `:197-202`) landed the lazy `TheClassImageList()` init over `SetupDiGetClassImageList`,
`IndexOf` and `BitmapIndex` in `classimagelist.cpp` (the `SP_CLASSIMAGELIST_DATA` owned by the singleton but held
opaquely as `void*`; the Ex/Destroy members owned-not-exposed per D160 §2 - destroy is never called), plus the
D160 §5 live test `test/devices/test_classimagelist.cpp` (`TheClassImageList()` initializes without error, shape
assertion only) wired into `test/devices/CMakeLists.txt`.

Phase-5 member cut confirmed: 15 members, every member owned exactly once (D147). FileLog 9 and ClassImageList
6 (the family's two icon loaders `:195-196` remain with `DeviceManager` in phase 7). The one D151-legal live test
landed (ClassImageList init); everything else is compile-verified. `winqor_devices.dll` and
`QORTestDevices.exe` build exit 0 and the executable exits 0 with all 57 cases passing (56 carried + the new
ClassImageList init case). One naming deviation is recorded: design §4.7 names the write verb `LogFile`, the plan
names it `WriteLog`; the plan's name landed. The subtree below this node is terminal.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 5 - phase 5, the first singleton
  phase (`qor_pp_declare_instancer_of` + `SingletonInstancer`, `src/platform/platform.h:54-57`).
- Inputs (must be executed first): the sibling children `../../ApiRegistryAndRegKey/plan.md` (the
  `winqor_devices` target and the `test/devices` harness exist and build),
  `../../VocabAndDeviceInfoList/plan.md` (`FileLogFlags` landed in `common/structures.h` with
  `SPFILELOG_OEMFILE` deferred to this phase - `PortableStructsAndEnums` item 4), and
  `../../InfFileAndInfLine/plan.md` + `../../QueueAndDiskSpaceList/plan.md` (phases 3-4; nothing here
  consumes them, but the tree executes in cursor order). `io/devices/` holds the phase 1-4 files.
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): file log 9 (`:433-441` -
  `SetupInitializeFileLogA/W`, `SetupTerminateFileLog`, `SetupLogFileA/W`, `SetupRemoveFileLogEntryA/W`,
  `SetupQueryFileLogA/W`); class icon and image list 6 (`:197-202` - `SetupDiGetClassBitmapIndex`,
  `SetupDiGetClassImageList`, `SetupDiGetClassImageListExA/W`, `SetupDiGetClassImageIndex`,
  `SetupDiDestroyClassImageList`; the family's two icon loaders `:195-196` go to `DeviceManager` in
  phase 7). 9 + 6 = 15, every member owned exactly once (D147 partition; cut locked by D160 §4).
- Design §4.7 maps `FileLog` (singleton over `HSPFILELOG`): hybrid initialization (D160 §1 - an
  explicit static `Initialize` before the first `TheFileLog()` overrides, otherwise the singleton
  self-initializes once with a default `qor_setupapi.log` under `std::filesystem::temp_directory_path()`
  and flags 0), `WriteLog`, `RemoveEntry`, `Query`. Design §4.8 maps `ClassImageList` (singleton over
  the class image list data): lazy initialization over `SetupDiGetClassImageList`, `IndexOf`,
  `BitmapIndex`; the Ex and Destroy members are owned but not re-exposed (D160 §2 - destroy is
  caller-optional and never called).
- A/W note: A/W pairs collapse to one wide-only method; the `.cpp` selects W (root Context).
- Test policy (D151 hard constraint + D160 §5): live test only for `TheClassImageList()` initialization
  (read-path, host-independent; shape assertions only, never the presence of specific classes). Every
  FileLog member is compile-verified only: the writers write, and `SetupQueryFileLog` needs an entry the
  D151 rule cannot create; `IndexOf`/`BitmapIndex` are compile-verified only (results depend on the OS
  image-list content).

## Decisions

- `docs/agent/decisions/D160.md` - the five phase-5 decisions: the hybrid `FileLog` initialization (§1),
  the owned-not-exposed ClassImageList Ex/Destroy (§2), the phase-5 vocabulary under the scaffold (§3),
  the 3-item cut with the recorded over-cap FileLog slice (§4), and the test policy (§5).
- `docs/agent/decisions/D151.md` - read-path-only tests; hard constraint.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 9-member slice uses.
- `docs/agent/decisions/D152.md` - mirror enums carry their explicit SDK values (§1).
- `docs/agent/decisions/D159.md` - the owned-not-exposed precedent (§4) the ClassImageList ruling copies.

## Scaffold FileLog and ClassImageList

One pass creating four files, one shared-tree edit, and two wiring edits (7 units):

1. Edit `src/platform/os/windows/common/structures.h`: add the `FileLogInfo` enum mirror (the SDK
   `SetupFileLogInfo` enum - the `SetupQueryFileLog` `DesiredInfo` parameter; values copied from SDK
   10.0.26100.0 at edit time, explicit per D152 §1) and append the `SPFILELOG_OEMFILE` enumerator to
   the phase-2 `FileLogFlags` enum (the `SetupLogFile` flag `PortableStructsAndEnums` item 4 deferred
   to this phase). Both land in `qor::platform::win` (D160 §3; D159 §3 / D157 precedent).
2. `io/devices/filelog.h` - `FileLog`: singleton (declared `qor_pp_declare_instancer_of(devices::FileLog,
   SingletonInstancer)` with the `TheFileLog()` accessor under `qor_pp_module_interface(QOR_WINDOWSDEVICES)`
   - the `qor::platform::Platform` precedent, `src/platform/platform.h:54-57`); the design §4.7 surface
   declared (static `Initialize(path, flags)` + `Shutdown()` per D160 §1; instance `WriteLog`,
   `RemoveEntry`, `Query` over the `HSPFILELOG` held as `PrimitiveHandle`). No system or `winqor_api*`
   include. License header + `// doc:` line.
3. `io/devices/classimagelist.h` - `ClassImageList`: singleton (`TheClassImageList()` accessor); the
   design §4.8 surface declared (`IndexOf(const qor::GUID&)`, `BitmapIndex(const qor::GUID&)`); owns the
   `SP_CLASSIMAGELIST_DATA` state; the Ex and Destroy members are owned but not re-exposed (D160 §2).
   License header + `// doc:` line.
4. `io/devices/filelog.cpp` + `io/devices/classimagelist.cpp` - skeletons (includes, the accessor
   definitions, module-internal helpers only; the member bodies land in the slices). License header +
   `// doc:` line.
5. Edit `io/devices/CMakeLists.txt`: add `filelog.cpp` and `classimagelist.cpp` to the sources.
6. Edit `io/devices/purpose.md`: file-table rows for `filelog.h`/`classimagelist.h`/`filelog.cpp`/
   `classimagelist.cpp`.

Inputs verified: sibling children executed (`winqor_devices` target, `test/devices` harness,
`FileLogFlags` in `structures.h` exist); the `SetupFileLogInfo` value set copied from SDK 10.0.26100.0
at edit time, never from memory. Stop condition: building target `winqor_devices` exits 0 with zero
error lines; a grep of `filelog.h` + `classimagelist.h` for `#include` prints only
`winqor_common`/module-internal headers (no system, no `winqor_api*` header).

## Wrap the FileLog families

One pass over `filelog.cpp` plus one compile-verification pass (2 units; 9 SDK members - recorded
over-cap slice per D156 §2 / D160 §4: one cohesive `setup.h` family block, one file pass):

1. `filelog.cpp` - `Initialize` over `SetupInitializeFileLogW` (`:434`): the hybrid per D160 §1 - a
   static call before the first `TheFileLog()` fixes the parameters; otherwise `TheFileLog()`
   self-initializes once with a default log file named `qor_setupapi.log` under
   `std::filesystem::temp_directory_path()` (standard library - no direct Win32 call) and flags 0.
   `Shutdown` over `SetupTerminateFileLog` (`:435`). `WriteLog` over `SetupLogFileW` (`:437`, the
   phase-5 `FileLogFlags` now carrying `SPFILELOG_OEMFILE`); `RemoveEntry` over
   `SetupRemoveFileLogEntryW` (`:439`); `Query` over `SetupQueryFileLogW` (`:441`, the phase-5
   `FileLogInfo` `DesiredInfo`, buffer/`RequiredSize` retry). All writers write and `Query` needs an
   entry the D151 rule cannot create -> compile-verified only (D160 §5).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: the scaffold item above built green (`filelog.h` exists). Stop condition:
`winqor_devices` builds exit 0 with zero error lines.

## Wrap the ClassImageList families

One pass over `classimagelist.cpp` plus one test file and one wiring edit (3 units; 6 SDK members):

1. `classimagelist.cpp` - `TheClassImageList()` lazy initialization over `SetupDiGetClassImageList`
   (`:198`, the `SP_CLASSIMAGELIST_DATA` owned by the singleton); `IndexOf` over
   `SetupDiGetClassImageIndex` (`:201`); `BitmapIndex` over `SetupDiGetClassBitmapIndex` (`:197`).
   `SetupDiGetClassImageListExA/W` (`:199-200`) and `SetupDiDestroyClassImageList` (`:202`) stay owned
   but not re-exposed (D160 §2; destroy is documented caller-optional and never called). `IndexOf`/
   `BitmapIndex` are compile-verified only (D160 §5).
2. `test/devices/test_classimagelist.cpp` - the D160 §5 live case: `TheClassImageList()` initializes
   without error on any host (shape assertion only - never the presence of specific classes).
3. Edit `test/devices/CMakeLists.txt`: add `test_classimagelist.cpp` to the `QORTestDevices` sources.

Inputs verified: the FileLog slice above built green (`classimagelist.h` exists). Stop condition:
`winqor_devices` and `QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all
cases passing.