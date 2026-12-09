---
Type: Plan
Title: "Add the portable structs and enums to structures.h"
Parent: ../plan.md
Level: 2
Cursor: 5
Items:
  - Title: Add the length constants and the four list/interface structs
    Status: Atomic
    Content:
  - Title: Add the DevPropKey, driver and alternate-platform structs
    Status: Atomic
    Content:
  - Title: Add the device, interface, driver and registry-type enums
    Status: Atomic
    Content:
  - Title: Add the copy, INF, queue, log and disk-space enums
    Status: Atomic
    Content:
  - Title: Add the three install-params struct mirrors
    Status: Atomic
    Content:
---

## Goal

Add the portable structs, enums and length constants that design §2 routes to
`src/platform/os/windows/common/structures.h`, as five atomic edit-passes, so the `DeviceInfoList`
scaffold (parent item 3) can consume them.

## Resume

Cursor 5 - all five `Atomic` items executed (8 Dec 2026). `structures.h` now carries the four length
constants (`LineLen` 256, `MaxPathName` 260, `MaxMachineNameLen` 263, `MaxDevicePathLen` 512), the eight
simple structs (items 1-2), the 15 mirror enums (items 3-4), and the three install-params mirrors (item 5),
all inside `namespace qor{platform{win{`, with the `// doc:` line and the `guid.h` include wired at the top.

Two execution findings the parent must carry:

1. **The stop condition in every item body is vacuous.** None of `winqor_common`'s three TUs
   (`winq_common.cpp`, `handles/handle.cpp`, `stringconv.cpp`) includes `structures.h`, so "`winqor_common`
   builds clean" cannot detect an error in this file. The gates actually used: a standalone `cl /Zs`
   syntax-check TU that includes `structures.h`; a static-assert TU checking `sizeof`/`offsetof` against every
   SDK `_W`/`V2`/`V3` struct and every enumerator value against the SDK headers; and `winqor_console`, whose
   TUs do include `structures.h`. All three green.
2. **Enumerator prefixes resolved at build time, not from the plan's prose.** The `DeviceInterfaceFlags`
   `Default` (`SPINT_DEFAULT`) collided with `DeviceScanFlags::Default` (`DIGCF_DEFAULT`), so the whole
   `SPINT_*` family took the `Interface*` prefix (`InterfaceActive`/`InterfaceDefault`/`InterfaceRemoved`).
   `RegPropertyType` is fully `Reg*`-prefixed; the rest follow the D152 §1 families (`Create*`, `Open*`,
   `Copy*`, `QueueScan*`, `FileLog*`, `FindDups`, `NoAdd`).

Next in cursor order: the parent's item 2, `./PropertyKeysAndIconSizes/plan.md`.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the `structures.h` half of the parent's item 1
  (the shared vocabulary); it gates the parent's item 3 scaffold, whose signatures consume these enums
  and structs.
- Single named artifact: `src/platform/os/windows/common/structures.h` (namespace `qor{platform{win{`,
  closing near :595). All five items are one edit-pass against this one file, so each is `Atomic` per the
  gate; the child is terminal (all `Atomic`).
- Design §2 (lines 44-55) routes to `structures.h`: the eight simple structs (`DevPropKey` + the seven
  detail/data structs), the flag and registry-type enum mirrors, and the length constants their fixed
  `TCHAR` arrays need. D157 extends the struct set with the three install-params mirrors
  (`DeviceInstallParams`, `ClassInstallParams`, `DriverInstallParams`) the parent's item 6 wraps - they
  land here as item 5 so the parent's item 3 scaffold compiles. Composite `std`-library types
  (`RegProperty`, `FileQueueProgress`) go to
  `winqor_devices/types.h` (parent item 3), not here; the `DEVPKEY_Device_*` well-known keys and the D150
  icon sizes go to `constants.h` (parent item 2).
- File conventions (verified): includes only `compiler.h` + `rect.h` (:7-8); the `TCHAR`/`tstring` policy
  at :57-65 (`wchar_t`/`char` per `qor_pp_unicode`); unscoped enums with PascalCase enumerators
  (`FileInfoByHandleClass` :67); the file's own `GUID` typedef :103-109 (left untouched - new additions
  qualify `qor::GUID` per D152 §5); `FileTime` :140-144; the `constexpr int OFS_MaxPathName = 128`
  precedent :129; handles as `void*` (`FileSegmentElement` :51-55). No `constants.h` include, so the
  length constants are declared here.
- The SDK is the source of truth (Windows SDK 10.0.26100.0). The implementer copies every field set and
  flag value from `um/SetupAPI.h`, `um/winnt.h` and `shared/devpropdef.h` - never from memory or this
  plan's prose. Field-type mapping: `DWORD`->`unsigned long`; `GUID`->`qor::GUID`; `HANDLE`->`void*`;
  `ULONG_PTR`/`DWORDLONG`->`unsigned long long`; `FILETIME`->the existing `FileTime`; `CHAR[]`/`WCHAR[]`
  ->`TCHAR[]`; `ANYSIZE_ARRAY`->`TCHAR[MaxDevicePathLen]`; `WORD`->`unsigned short`; `BYTE`->`unsigned
  char`; `union DUMMYUNIONNAME`->an anonymous union. `cbSize` takes no default initializer (the portable
  layout matches only the `_W` variant; the `.cpp` sets it from `sizeof(SDK struct)`).
- Layering verified (D152 §5): `winqor_common` (`common/CMakeLists.txt`) links `qor_module qor_host
  qor_error qor_issue`, so `src/qor` is already on its include path, and `guid.h` is header-only (already
  included by full path across `src/framework`). Adding `#include "src/qor/essentials/datastructures/
  guid.h"` to `structures.h` is the first `src/qor` include in the platform tree but follows the normal
  platform -> essentials direction and adds no new link dependency.
- Stop condition of every item: `winqor_common` builds clean (exit 0, zero error lines) and a grep of
  `structures.h` prints every enumerated name present.

## Decisions

- `docs/agent/decisions/D152.md` - the vocabulary is pinned: enums carry their explicit SDK values
  (`constants.h` narrowed to `DEVPKEY_*` keys + icon sizes); `DevPropKey` mirrors the SDK;
  `DiskSpaceOperation` is a `Reserved = 0` placeholder with `DiskSpaceListFlags` separate; the design §2
  prefixes are corrected to the SDK; `qor::GUID` is qualified explicitly.
- `docs/agent/decisions/D157.md` - item 5 (added at the item-6 refinement): the three install-params
  struct mirrors land here as the fifth `Atomic` item so the parent's item 3 scaffold compiles;
  `DI_FUNCTION` passes through as `unsigned long`; the polymorphic class install-params derived-struct
  family stays out of scope.
- `docs/agent/decisions/D150.md` - the icon-size constants stay in `constants.h` (parent item 2), not here.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context for why these
  structs/enums exist).

## Add the length constants and the four list/interface structs

One pass against `src/platform/os/windows/common/structures.h`. First the header wiring (not a counted
unit): add `// doc: docs/src/platform/os/windows/common/structures.md` after the license header (AGENTS.md
rule; the doc file need not exist yet) and `#include "src/qor/essentials/datastructures/guid.h"` beside
the existing includes (:7-8). Then 8 units:

1. `LineLen` = 256 - `constexpr int` beside the structs (SDK `LINE_LEN`, `SetupAPI.h:96`; precedent
   `OFS_MaxPathName` :129).
2. `MaxPathName` = 260 - `constexpr int` (SDK `MAX_PATH`, `minwindef.h:60`; mirrors `constants.h`'s
   `MaxPath`, which `structures.h` cannot see, so it is declared locally).
3. `MaxMachineNameLen` = 263 - `constexpr int` (SDK `SP_MAX_MACHINENAME_LENGTH` = `MAX_PATH + 3`,
   `SetupAPI.h:115`).
4. `MaxDevicePathLen` = 512 - `constexpr int`, the cap for the `ANYSIZE_ARRAY` device/hardware-path arrays
   (design §2 "field set fixed at implementation time"; truncation documented; the `.cpp` buffer-retries
   against the real SDK struct, so nothing is lost at the boundary).
5. `DeviceInfoData` mirrors `SP_DEVINFO_DATA` (`SetupAPI.h:749-754`): `cbSize` unsigned long; `ClassGuid`
   qor::GUID; `DevInst` unsigned long; `Reserved` unsigned long long.
6. `DeviceInterfaceData` mirrors `SP_DEVICE_INTERFACE_DATA` (:761-766): `cbSize` unsigned long;
   `InterfaceClassGuid` qor::GUID; `Flags` unsigned long; `Reserved` unsigned long long.
7. `DeviceInfoListDetail` mirrors `SP_DEVINFO_LIST_DETAIL_DATA_A/W` (:824-836): `cbSize` unsigned long;
   `ClassGuid` qor::GUID; `RemoteMachineHandle` void*; `RemoteMachineName` TCHAR[MaxMachineNameLen].
8. `DeviceInterfaceDetail` mirrors `SP_DEVICE_INTERFACE_DETAIL_DATA_A/W` (:785-793): `cbSize` unsigned
   long; `DevicePath` TCHAR[MaxDevicePathLen].

Inputs verified: `structures.h` read (TCHAR policy, enum style, GUID typedef, `OFS_MaxPathName` precedent,
include block); the four SDK struct bodies read at the cited lines; the `winqor_common` link set confirmed
(`common/CMakeLists.txt`). Stop condition: `winqor_common` builds exit 0; a grep of `structures.h` prints
`LineLen`, `MaxPathName`, `MaxMachineNameLen`, `MaxDevicePathLen`, `DeviceInfoData`,
`DeviceInterfaceData`, `DeviceInfoListDetail`, `DeviceInterfaceDetail`, and the `// doc:` + `guid.h` lines.

## Add the DevPropKey, driver and alternate-platform structs

One pass against `structures.h` adding 4 structs:

1. `DevPropKey` mirrors `DEVPROPKEY` (`shared/devpropdef.h:107-110`): `FmtId` qor::GUID; `Pid` unsigned
   long (D152 §2 - the SDK is `GUID` + `ULONG`, not design §2's `unsigned short Pid`).
2. `DriverInfoData` mirrors `SP_DRVINFO_DATA_V2_A/W` (`SetupAPI.h:1456-1476`): `cbSize` unsigned long;
   `DriverType` unsigned long; `Reserved` unsigned long long; `Description` TCHAR[LineLen]; `MfgName`
   TCHAR[LineLen]; `ProviderName` TCHAR[LineLen]; `DriverDate` FileTime; `DriverVersion` unsigned long
   long.
3. `DriverInfoDetail` mirrors `SP_DRVINFO_DETAIL_DATA_A/W` (:1536-1546): `cbSize` unsigned long; `InfDate`
   FileTime; `CompatIDsOffset` unsigned long; `CompatIDsLength` unsigned long; `Reserved` unsigned long
   long; `SectionName` TCHAR[LineLen]; `InfFileName` TCHAR[MaxPathName]; `DrvDescription` TCHAR[LineLen];
   `HardwareID` TCHAR[MaxDevicePathLen].
4. `AlternatePlatformInfo` mirrors `SP_ALTPLATFORM_INFO_V3` (:146-213): `cbSize` unsigned long; `Platform`
   unsigned long; `MajorVersion` unsigned long; `MinorVersion` unsigned long; `ProcessorArchitecture`
   unsigned short; an anonymous union `{ Reserved` unsigned short`; Flags` unsigned short`; }` (the SDK
   `DUMMYUNIONNAME`, :164-167); `FirstValidatedMajorVersion` unsigned long; `FirstValidatedMinorVersion`
   unsigned long; `ProductType` unsigned char; `SuiteMask` unsigned short; `BuildNumber` unsigned long.

Inputs verified: item 1 above built green (the length constants and the `guid.h` include are present); the
four SDK struct bodies read at the cited lines. Stop condition: `winqor_common` builds exit 0; a grep
prints `DevPropKey`, `DriverInfoData`, `DriverInfoDetail`, `AlternatePlatformInfo`.

## Add the device, interface, driver and registry-type enums

One pass against `structures.h` adding 8 mirror enums. Each enumerator carries its explicit SDK value
(D152 §1); enumerator names are PascalCase and unique within `qor::platform::win` (the enums are unscoped
and their enumerators leak into the namespace, so colliding SDK names are prefixed per family - `DICD_
INHERIT_CLASSDRVS` and `DIOD_INHERIT_CLASSDRVS` both read "InheritClassDrvs" and must be given distinct
prefixed names). Every value is copied from the SDK, never from memory (8 units):

1. `RegPropertyType` - the `REG_*` registry-property types (`um/winnt.h`, `REG_NONE`..`REG_QWORD`):
   None, Sz, ExpandSz, Binary, Dword, DwordBigEndian, Link, MultiSz, ResourceList,
   FullResourceDescriptor, ResourceRequirementsList, Qword (the `Reg*` prefix per D152 §1).
2. `DeviceScanFlags` - `DIGCF_*` (`SetupAPI.h:5677-5686`, `SetupDiGetClassDevs`): Default 0x1, Present
   0x2, AllClasses 0x4, Profile 0x8, DeviceInterface 0x10 (the `DIGCF_INTERFACEDEVICE` alias is skipped).
3. `DeviceCreateFlags` - `DICD_*` (:5155-5156, `SetupDiCreateDeviceInfo`): GenerateId 0x1,
   InheritClassDrvs 0x2 (prefixed to avoid the `DIOD_*` collision).
4. `DeviceOpenFlags` - `DIOD_*` (:5194-5195): InheritClassDrvs 0x2, CancelRemove 0x4 (prefixed).
5. `DeviceInterfaceOpenFlags` - `DIODI_*` (:5344, `SetupDiOpenDeviceInterface`): NoAdd 0x1.
6. `DeviceRegisterFlags` - `SPRDI_*` (:5512, `SetupDiRegisterDeviceInfo`): FindDups 0x1.
7. `DeviceInterfaceFlags` - `SPINT_*` (:771-773, the `SP_DEVICE_INTERFACE_DATA.Flags` state bits): Active
   0x1, Default 0x2, Removed 0x4.
8. `DriverType` - `SPDIT_*` (:5532-5534): NoDriver 0, ClassDriver 1, CompatDriver 2 (D152 §4 - the design's
   `DIT_*` prefix is wrong).

Inputs verified: the SDK flag families read at the cited lines; the `DICD_*`/`DIOD_*`
`INHERIT_CLASSDRVS` collision noted (the build gate is what catches any residual enumerator collision).
Stop condition: `winqor_common` builds exit 0; a grep prints all eight enum names.

## Add the copy, INF, queue, log and disk-space enums

One pass against `structures.h` adding 7 mirror enums (value-carrying per D152 §1; enumerator names unique
within the namespace, prefixed per family on collision) (7 units):

1. `CopyStyle` - `COPYFLG_*` (`SetupAPI.h:470-485`, the file-queue copy flags).
2. `InfStyle` - `INF_STYLE_*` (:294-305): None 0, OldNt 0x1, Win4 0x2, CacheEnable 0x10, CacheDisable
   0x20, CacheIgnore 0x40.
3. `FileQueueScanFlags` - `SPQ_SCAN_*` (:3622-3647, the `SetupScanFileQueue` flags).
4. `FileLogFlags` - `SPFILELOG_SYSTEMLOG`/`FORCENEW`/`QUERYONLY` (:4774-4776, `SetupInitializeFileLog`).
   `SPFILELOG_OEMFILE` (:4826) belongs to `SetupLogFile` and is deferred to phase 5, not landed here.
5. `LogSeverity` - the `LogSev*` family (:4901-4906): Information 0x0, Warning 0x1, Error 0x2,
   FatalError 0x3, Maximum 0x4.
6. `DiskSpaceOperation` - a placeholder: the single enumerator `Reserved = 0`. The SDK defines no `DS_*`
   values for `SetupAddToDiskSpaceList`'s `Operation` parameter (D152 §3), so the enum matches the design
   table's shape and the `Operation` argument stays a plain unsigned at the boundary.
7. `DiskSpaceListFlags` - `SPDSL_*` (:3840-3841): IgnoreDisk 0x1, DisallowNegativeAdjust 0x2 (D152 §3).

Inputs verified: the SDK families read at the cited lines; the D152 §3 placeholder decision; the
`SPFILELOG_OEMFILE` deferral to phase 5. Stop condition: `winqor_common` builds exit 0; a grep prints all
seven enum names.

## Add the three install-params struct mirrors

One pass against `structures.h` adding 3 structs (D157 - the mirrors the parent's item 6 params families
wrap; landed here so the parent's item 3 scaffold, whose `deviceinfo.h`/`driverinfo.h` declarations name
them, compiles) (3 units):

1. `DeviceInstallParams` mirrors `SP_DEVINSTALL_PARAMS_W` (`SetupAPI.h:919-930`): `cbSize` unsigned
   long; `Flags` unsigned long; `FlagsEx` unsigned long; `hwndParent` void*; `InstallMsgHandler` void*;
   `InstallMsgHandlerContext` void*; `FileQueue` void*; `ClassInstallReserved` unsigned long long;
   `Reserved` unsigned long; `DriverPath` TCHAR[MaxPathName]. (`HWND`/`PSP_FILE_CALLBACK`/`PVOID`/
   `HSPFILEQ` -> `void*` follows the `FileSegmentElement` precedent; `ULONG_PTR` -> `unsigned long
   long` per the Context mapping table.)
2. `ClassInstallParams` mirrors `SP_CLASSINSTALL_HEADER` (`:1098-1101`): `cbSize` unsigned long;
   `InstallFunction` unsigned long (the SDK `DI_FUNCTION` is a `UINT` typedef, `:898` - D157 §2 passes it
   through; the polymorphic derived-struct family stays out of scope, D157 §2).
3. `DriverInstallParams` mirrors `SP_DRVINSTALL_PARAMS` (`:1573-1579`): `cbSize` unsigned long; `Rank`
   unsigned long; `Flags` unsigned long; `PrivateData` unsigned long long (`DWORD_PTR`, pointer-width on
   the x64 target - the same rule as `ULONG_PTR`); `Reserved` unsigned long.

`cbSize` takes no default initializer in any of the three (the `.cpp` sets it from `sizeof(SDK struct)`,
per this plan's Context). The portable layouts must match the SDK `_W` variant field-for-field on x64 -
verified at edit time against the cited SDK lines, never from memory.

Inputs verified: item 1 above built green (`MaxPathName` and the `guid.h` include present); the three SDK
struct bodies read at the cited lines. Stop condition: `winqor_common` builds exit 0; a grep of
`structures.h` prints `DeviceInstallParams`, `ClassInstallParams`, `DriverInstallParams`.