---
Type: Plan
Title: "Wrap the ClassInfo families"
Parent: ../plan.md
Level: 2
Cursor: 0
Items:
  - Title: Wrap the class information and Ex families
    Status: Atomic
    Content:
  - Title: Wrap the INF class lookup and class information list
    Status: Atomic
    Content:
  - Title: Wrap the class property families
    Status: Atomic
    Content:
  - Title: Wrap the class reg keys and registry property
    Status: Atomic
    Content:
---

## Goal

Wrap the 30 `SetupApi` members of the class-information families (information 6, INF lookup and class
info list 5, Ex 6, class property 6, class reg keys 3, class registry property 4) behind the `ClassInfo`
surface scaffolded by the parent's item 1, in four family slices, with the machine-qualified Ex variants
folded per D161 §1 and the live `BuildClassInfoList` test landing in slice 2 (D161 §6).

## Resume

Cursor 0 - all four items `Atomic`, none executed. This plan is terminal; the parent item is `Refined`.
Execute in cursor order: slice 1 (the three folded lookups), slice 2 (the INF lookup + the live test),
slices 3-4 (compile-verified only).

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 2 - the `ClassInfo` half of
  phase 6; it is the first consumer of the D161 §1 Ex-fold pattern and of the `InfClassInfo` value.
- Inputs (must be executed first): the parent's item 1 scaffold (`classinfo.h` exists and builds;
  `InfClassInfo` is in `types.h`).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): class information 6
  (`:131-136` - `SetupDiClassNameFromGuidA/W`, `SetupDiClassGuidsFromNameA/W`,
  `SetupDiGetClassDescriptionA/W`) + class information Ex 6 (`:148-153` -
  `SetupDiGetClassDescriptionExA/W`, `SetupDiClassNameFromGuidExA/W`,
  `SetupDiClassGuidsFromNameExA/W`) folded per D161 §1 into three portable methods with a trailing
  optional `const std::wstring* machineName` (the SDK `Reserved` parameters dropped) - one 12-member
  recorded over-cap slice (D156 §2); INF class lookup and class information list 5 (`:140-144` -
  `SetupDiGetINFClassA/W`, `SetupDiBuildClassInfoList`, `SetupDiBuildClassInfoListExA/W`); class
  property 6 (`:167-172` - `SetupDiGetClassPropertyKeys` + ExW, `SetupDiGetClassPropertyW` + ExW,
  `SetupDiSetClassPropertyW` + ExW); class reg keys 3 (`:161-163` - `SetupDiOpenClassRegKey`,
  `SetupDiOpenClassRegKeyExA/W`) + class registry property 4 (`:176-179` -
  `SetupDiGetClassRegistryPropertyA/W`, `SetupDiSetClassRegistryPropertyA/W`) grouped as one 7-member
  slice. 12 + 5 + 6 + 7 = 30, every member owned exactly once (D147 partition; cut locked by D161 §5).
  The family's four class install actions (`:157-160`) go to `DeviceManager` in phase 7 and the custom
  device property pair (`:180-181`) is owned by phase 2 - neither is wrapped here.
- A/W note: A/W pairs collapse to one wide-only method; the `.cpp` selects W. The Ex fold runs the
  machine-qualified call only when `machineName` is non-null, else the base call (D161 §1 - the
  wide-only boundary makes the fold lossless).
- Test policy (D151 hard constraint + D161 §6): live shape test only for `BuildClassInfoList` (+Ex
  fold) on the local machine (shape asserted, emptiness tolerated). The name/description/GUID lookups
  are host-dependent (the D158 §3 classification), `GetINFClass` is INF-file dependent, and the
  Set/property writers mutate -> compile-verified only.

## Decisions

- `docs/agent/decisions/D161.md` - the slice cut (four family slices, enumerated above), the Ex-variant
  fold (§1), the `InfClassInfo` return (§2), and the test policy (§6).
- `docs/agent/decisions/D151.md` - read-path-only tests; mutating members compile-verified.
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).
- `docs/agent/decisions/D156.md` - the recorded-deviation mechanism the 12-member slice uses.
- `docs/agent/decisions/D148.md` - `RegKey` is the close-handle RAII `OpenClassRegKey` returns.
- `docs/agent/decisions/D152.md` - mirror enums carry their explicit SDK values (context for the
  property-type parameters, which pass through as the phase-2 types).

## Wrap the class information and Ex families

One pass over `classinfo.cpp` plus one compile-verification pass (2 units; 12 SDK members - recorded
over-cap slice, D161 §5):

1. `classinfo.cpp` - the three folded lookups, each over the W form + its Ex W form with the
   buffer/`RequiredSize` retry: `ClassNameFromGuid(guid, machineName*)` over
   `SetupDiClassNameFromGuidW` (`:132`) + `SetupDiClassNameFromGuidExW` (`:151`); `ClassGuidsFromName`
   (name, machineName*) over `SetupDiClassGuidsFromNameW` (`:134`) +
   `SetupDiClassGuidsFromNameExW` (`:153`); `GetClassDescription(guid, machineName*)` over
   `SetupDiGetClassDescriptionW` (`:136`) + `SetupDiGetClassDescriptionExW` (`:149`). The Ex call runs
   only when `machineName` is non-null (D161 §1). All host-dependent -> compile-verified only
   (D161 §6).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: the parent scaffold built green (`classinfo.h` exists). Stop condition: `winqor_devices`
builds exit 0 with zero error lines.

## Wrap the INF class lookup and class information list

One pass over `classinfo.cpp` plus one test file and one wiring edit (3 units; 5 SDK members):

1. `classinfo.cpp` - `GetINFClass(infName)` over `SetupDiGetINFClassW` (`:141`): the two-pass
   `RequiredSize` retry returns the `InfClassInfo` value by value (D161 §2). `BuildClassInfoList(flags,
   machineName*)` over `SetupDiBuildClassInfoListW` (`:142`) / `SetupDiBuildClassInfoListExW` (`:144`,
   the Ex call only when `machineName` is non-null) returning `std::vector<qor::GUID>` with the
   buffer/`RequiredSize` retry.
2. `test/devices/test_classinfo.cpp` - the D161 §6 live case: `BuildClassInfoList` succeeds on the
   local machine (shape asserted, emptiness tolerated); the Ex fold compiles. `GetINFClass` is
   INF-file dependent -> compile-verified only.
3. Edit `test/devices/CMakeLists.txt`: add `test_classinfo.cpp` to the `QORTestDevices` sources.

Inputs verified: slice 1 above built green. Stop condition: `winqor_devices` and `QORTestDevices` build
exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the class property families

One pass over `classinfo.cpp` plus one compile-verification pass (2 units; 6 SDK members):

1. `classinfo.cpp` - `GetClassPropertyKeys(guid, machineName*)` over `SetupDiGetClassPropertyKeys`
   (`:167`) + `SetupDiGetClassPropertyKeysExW` (`:168`, Ex only when `machineName` is non-null)
   returning the phase-2 `DevPropKey` vector; `GetClassProperty(guid, key, machineName*)` over
    `SetupDiGetClassPropertyW` (`:169`) + ExW (`:170`) returning the phase-2 `RegProperty` tagged value
    (the type travels inside it);
   `SetClassProperty(guid, key, type, buffer, machineName*)` over `SetupDiSetClassPropertyW` (`:171`) +
   ExW (`:172`). All mutating or host-dependent -> compile-verified only (D151 + D161 §6).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: slice 2 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.

## Wrap the class reg keys and registry property

One pass over `classinfo.cpp` plus one compile-verification pass (2 units; 7 SDK members):

1. `classinfo.cpp` - `OpenClassRegKey(guid, samDesired, machineName*)` over `SetupDiOpenClassRegKey`
   (`:161`) + `SetupDiOpenClassRegKeyExA/W` (`:162-163`, the Ex call only when `machineName` is
   non-null) returning the phase-1 `RegKey` close-handle RAII (D148); `GetClassRegistryProperty` over
   `SetupDiGetClassRegistryPropertyW` (`:177`, machine-qualified in its only form -> the same optional
   `machineName`, D161 §1) with the buffer/`RequiredSize` retry; `SetClassRegistryProperty` over
   `SetupDiSetClassRegistryPropertyW` (`:179`, mutating -> compile-verified). Both readers are
   host-dependent -> compile-verified only (D161 §6).
2. Compile-verification pass per the D151 rule (the members referenced from the build; never executed).

Inputs verified: slice 3 above built green. Stop condition: `winqor_devices` builds exit 0 with zero
error lines.