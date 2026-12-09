---
Type: Plan
Title: "Implement InfFile and InfLine"
Parent: ../plan.md
Level: 1
Cursor: 4
Items:
  - Title: Scaffold InfFile and InfLine
    Status: Atomic
    Content:
  - Title: Wrap the INF parse and reader families
    Status: Refined
    Content: ./ParsingAndReaders/plan.md
  - Title: Wrap the INF install and source-resolution families
    Status: Refined
    Content: ./InstallSourceResolution/plan.md
  - Title: Add the InfFile-taking reg-key overloads
    Status: Atomic
    Content:
---

## Goal

Wrap the 49 `SetupApi` members of the INF families behind the move-only `InfFile` RAII type and the
value-type `InfLine` cursor, per design §4.3/§4.4, with D151-legal read-path tests over a synthetic
temp-INF fixture (D158 §3).

## Resume

Cursor 4 - all four items executed 9 Dec 2026; this plan is complete and the parent's item 3 is closed.
Item 1 (the scaffold) executed 9 Dec 2026: the three files (`infline.h`, `inffile.h`, `inffile.cpp`) plus
the `structures.h` `InfContext` struct and the CMakeLists/purpose.md edits landed; `winqor_devices.dll`
builds exit 0 with zero errors. Its status is normalized to the planning state `Atomic` per PLAN-FORMAT
(Status stays planning state; the cursor records execution - the front matter previously read `Done`).
Item 2 executed via `./ParsingAndReaders/plan.md` (cursor 4 there): all four slices - the 25 member bodies
landed in commit `392060c3` and were reconciled after `winqor_devices` + `QORTestDevices` built exit 0 and
the suite passed (44/44 at reconciliation); four of the fifteen planned test cases did not land (`Append`,
`GetIntField`, `GetBinaryField`, `GetLineText` have no live tests - recorded in the child's Resume).
Item 3 executed via `./InstallSourceResolution/plan.md` (cursor 3 there): all three slices - the
`FileProgressThunk` bridge and 24 SDK members -> 12 portable methods; two empirical findings recorded in
the child's Resume (the source location/size queries are file-dependent readers on the synthetic fixture,
extending D158 section 3; `GetSourceInfo` does not validate source ids). Item 4 (the reg-key overloads)
executed 9 Dec 2026, closing the D155 section 2 deferral per D158 section 4 - with one recorded placement
deviation: this item and D158 section 4 named `deviceinfolist.h`/`.cpp` for both overloads, but the
interface-side wrapper (`DeviceInterface::CreateRegKey`) lives in `deviceinterface.h`/`.cpp` and an overload
must sit beside its wrapper, so the interface overload landed there (`CreateRegKey(samDesired, const
InfFile&, const std::wstring&)`) and the device overload in `deviceinfolist.h`/`.cpp` (`CreateDevRegKey(
device, scope, hwProfile, keyType, const InfFile&, const std::wstring&)`); both extract the native `::HINF`
through the scaffold's `nativeHandle()` and fold a null `InfFile` into a null `RegKey`. Follow-on: the
overloads make the bare address-taking compile probes ambiguous, so the three existing probes
(`test_deviceinterfaces.cpp`, `test_devregkeys.cpp` x2) now use typed casts, and a new
`infRegKeyOverloadsCompileVerification` case verifies both overload signatures; the overloads are never
executed (D151).

Phase totals: 49 of 49 members wrapped (25 parse/read + 24 install/source-resolution).
`winqor_devices.dll` and `QORTestDevices.exe` build exit 0 and the suite runs 50/50 passing with exit 0.
Next action: the root plan's item 4 (`../QueueAndDiskSpaceList/plan.md`).

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 3 - the second handle family
  (`HINF`) and the borrow pattern (`InfLine` over `INFCONTEXT`; phase 4's `FileQueue`/`DiskSpaceList`
  borrow `const InfFile&`).
- Inputs (must be executed first): the sibling children `../../ApiRegistryAndRegKey/plan.md` (the
  `winqor_devices` target and the `test/devices` harness exist and build) and
  `../../VocabAndDeviceInfoList/plan.md` (vocabulary in `common/structures.h`/`common/constants.h`,
  `types.h` with `RegProperty`/`FileQueueProgress`, the `DeviceInfoList` scaffold, and the
  create-reg-key wrappers with NULL INF params - D155 §2). `io/devices/` is empty today; nothing here
  executes before those.
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026, re-verified at this
  refinement - D158 §6): actual models and section 6 (`:232-237`), INF file parsing 15 (`:258-272`),
  INF section install 8 (`:322-329`), file install 4 (`:333-336`), source file location/size/target 6
  (`:356-361`), directory id and source info 6 (`:387-392`), INF section enumeration and verification 4
  (`:394-397`). 6 + 15 + 8 + 4 + 6 + 6 + 4 = 49, every member owned exactly once (D147).
- Design §4.3 maps these to `InfFile` (Open/OpenMaster/Append, line search, field reads, EnumSections,
  the install verbs, source queries, `GetActualModelsSection`/`GetActualSectionToInstall(Ex)`,
  `SetDirectoryId(Ex)`, `GetSourceInfo`, `VerifyInfFile`); §4.4 maps `InfLine` to a non-owning cursor -
  landed as a value mirror (D158 §1).
- A/W note: the api_layer declares single (ANSI-form) signatures for the whole INF parsing family
  (`:258-272`) and A/W pairs elsewhere; the public interface stays wide-only (`std::wstring`) and the
  `.cpp` converts (root Context).
- Test policy (D151 + D158 §3): read-path members get live tests over a synthetic temp-INF fixture the
  test writes itself; mutating members and host-dependent readers are compile-verified and never
  executed.

## Decisions

- `docs/agent/decisions/D158.md` - the `InfLine` value mirror and `InfContext` placement, the nullable
  install params with the bridge wired now, the synthetic-fixture test policy, the D155 §2 closure, and
  the 4-item cut with its one recorded over-cap slice.
- `docs/agent/decisions/D151.md` - read-path-only tests; hard constraint.
- `docs/agent/decisions/D149.md` - owner-window parameters are nullable `ref_of<Window>::type`; the
  `winqor_gui` link.
- `docs/agent/decisions/D155.md` - the create-reg-key NULL-passing wrappers this plan's item 4 overloads.
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 12-member slice uses.

## Scaffold InfFile and InfLine

One pass creating three files and three wiring edits (6 units):

1. Edit `src/platform/os/windows/common/structures.h`: add the `InfContext` mirror of `INFCONTEXT`
   (`um/SetupAPI.h:126-131`, copied from the SDK at edit time) in `qor::platform::win`:
   `{ void* Inf; void* CurrentInf; unsigned long Section; unsigned long Line; }` - field types per the
   D157 mapping (`PVOID` -> `void*`, `UINT` -> `unsigned long`). Landed here, not in the vocabulary
   child (D158 §1).
2. `io/devices/infline.h` - `InfLine`: value type holding an `InfContext` by value; default-constructs
   zeroed; copyable; read-only `Section()`/`Line()` accessors plus a non-const `InfContext& context()`
   accessor - the SDK mutates contexts in place (`SetupInstallFile` takes `LPINFCONTEXT`) and three
   consumers pass the context by pointer (`GetActualModelsSection`, `SetupInstallFile`, phase 6's
   `WriteTextLogInfLine`); the field-for-field copy from the SDK `INFCONTEXT` retains its `Inf`/
   `CurrentInf` pointers, so `&context()` is a valid native context for the call that produced the
   line; no handle; the design §4.4 use
   restriction documented (a line may not outlive the call that produced it in a way the SDK does not
   already allow). License header + `// doc:` line.
3. `io/devices/inffile.h` - `InfFile`: move-only RAII over the native `HINF` held as
   `qor::platform::win::PrimitiveHandle`; the full design §4.3 surface declared (Open/OpenMaster/Append;
   FindFirstLine/FindNextLine/FindNextMatchLine/GetLineByIndex/GetLineCount/GetLineText;
   FieldCount/GetStringField/GetIntField/GetMultiSzField/GetBinaryField; EnumSections; the install
   verbs; GetSourceFileLocation/GetSourceFileSize/GetTargetPath; GetActualModelsSection/
   GetActualSectionToInstall(Ex); SetDirectoryId(Ex); GetSourceInfo; VerifyInfFile), plus a portable
   `void*` native-handle accessor for cross-file `.cpp` use (item 4 and phase 4 consume it). Nullable
   params per D158 §2 where the SDK signature is nullable: `qor::ref_of<Window>::type owner = {}`,
   `RegKey* relativeKeyRoot = nullptr`, `const FileQueueProgress* progress = nullptr`. No system or
   `winqor_api*` include. License header + `// doc:` line.
4. `io/devices/inffile.cpp` - module-internal definition of the native-handle accessor and any
   file-local marshalling helpers; the family bodies land in the slices. License header + `// doc:` line.
5. Edit `io/devices/CMakeLists.txt`: add `inffile.cpp` to the sources and `winqor_gui` to the link set
   (D149 - `inffile.h` takes `ref_of<Window>::type`).
6. Edit `io/devices/purpose.md`: file-table rows for `infline.h`/`inffile.h`/`inffile.cpp`.

Inputs verified: sibling children executed (`winqor_devices` target, `test/devices` harness,
vocabulary, `types.h` `FileQueueProgress`, the create-reg-key wrappers exist); `INFCONTEXT` field set
copied from SDK 10.0.26100.0 at edit time, never from memory. Stop condition: building target
`winqor_devices` exits 0 with zero error lines; a grep of `infline.h` + `inffile.h` for `#include`
prints only `winqor_common`/`winqor_gui`/module-internal headers (no system, no `winqor_api*` header).

## Wrap the INF parse and reader families

Child: `./ParsingAndReaders/plan.md` (Level 2, terminal - four `Atomic` slices over 25 members: INF
lifecycle and line search 7, field reads + actual models section 7, line metadata + actual-section
resolution 7, section enumeration and verification 4). The `InfFile` open/find/read surface goes live
here over the synthetic-fixture tests (D158 §3); slice 1 lands the fixture helper the later slices
reuse.

## Wrap the INF install and source-resolution families

Child: `./InstallSourceResolution/plan.md` (Level 2, terminal - three `Atomic` slices over 24 members:
the install pair 12 (the one recorded over-cap slice, D158 §5), source file location/size/target 6,
directory id and source info 6). Lands the `FileQueueProgress` -> `PSP_FILE_CALLBACK_W` bridge and the
nullable `Window`/`RegKey` parameter wiring (D158 §2); all install members are compile-verified only
(D151).

## Add the InfFile-taking reg-key overloads

Closes the D155 §2 deferral (D158 §4). One pass over `deviceinfolist.h`/`.cpp` plus one compile
verification (3 units):

1. `io/devices/deviceinfolist.h` - `InfFile`-taking overloads of the two create-reg-key wrappers
   (`SetupDiCreateDeviceInterfaceRegKey`, `SetupDiCreateDevRegKey`): the overloads take `const
   InfFile&` + the INF section name in place of the dropped INF parameters; the existing NULL-passing
   wrappers stay unchanged for their callers.
2. `io/devices/deviceinfolist.cpp` - overload bodies: extract the native handle through the `InfFile`
   accessor from the scaffold (item 1) and pass it to `SetupApi`; creating is mutating ->
   compile-verified only, never executed (D151).
3. Compile-verification pass per the D151 rule (the overloads referenced from the build).

Inputs verified: item 1 above built green (`InfFile` + the native-handle accessor exist); the item-5
child's wrappers exist as executed (D155 §2 NULL-passing forms). Stop condition: building target
`winqor_devices` exits 0 with zero error lines.