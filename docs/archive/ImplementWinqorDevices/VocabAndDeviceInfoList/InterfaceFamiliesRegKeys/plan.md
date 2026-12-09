---
Type: Plan
Title: "Wrap the interface families and the device reg keys"
Parent: ../plan.md
Level: 2
Cursor: 4
Items:
  - Title: Wrap the interface management reads
    Status: Atomic
    Content:
  - Title: Wrap the interface management mutations
    Status: Atomic
    Content:
  - Title: Wrap the interface registry keys family
    Status: Atomic
    Content:
  - Title: Wrap the device registry keys family
    Status: Atomic
    Content:
---

## Goal

Wrap the 22 `SetupApi` members of the interface management (11), interface registry keys (7) and device
registry keys (4) families behind the `DeviceInterface` descriptor and the `DeviceInfoList` verbs
scaffolded by the parent's item 3, in four family slices (cut pinned by D155), with D151-legal read-path
tests.

## Resume

Cursor 4 - all four family slices executed; this plan is terminal and complete. Slice 1 (the interface
management reads, `setup.h:69-73`) and slice 2 (the interface management mutations, `:74-79`) executed 9 Dec
2026; slice 3 (the interface registry keys, `:83-89`) and slice 4 (the device registry keys, `:124-127`)
executed 9 Dec 2026. `winqor_devices.dll` and `QORTestDevices.exe` build exit 0 and the executable exits 0
with all 28 cases passing. The parent item (`../plan.md` item 5) is now complete.

Slice 1 landed the three portable read methods over `setup.h:69-73`: `DeviceInfoList::OpenInterface` over
`SetupDiOpenDeviceInterfaceW` (A/W collapsed to wide-only, root Context), `DeviceInterface::GetDetail` over
`SetupDiGetDeviceInterfaceDetailW` and `DeviceInterface::Alias` over `SetupDiGetDeviceInterfaceAlias`. The
descriptor gained `m_interfaceClassGuid` (unit 6 - the scaffold left the interface class open), so
`DeviceInterface` now carries `(list, deviceIndex, interfaceIndex, interfaceClassGuid)` and can re-enumerate
its own native struct. `SP_DEVICE_INTERFACE_DATA` carries no device handle to match on, so `OpenInterface`
resolves the (device, interface) index pair by re-enumerating the list's own handle and comparing each
interface's `SetupDiGetDeviceInterfaceDetailW` path against the path opened.

Two deviations from unit 5's file plan, both deliberate: the descriptor bodies live in a new
`deviceinterface.cpp` (added to the `winqor_devices` sources) rather than `deviceinfolist.cpp`, mirroring the
`deviceinfo.h`/`.cpp` pair and keeping the §4.2 surface in its own translation unit; and `EnumInterfaceAt`
plus a new file-local `InterfacePathAt` carry the enumeration stop and the two-pass detail read. Every
two-pass sizing probe pushes item 4's slice-3 `ExpectedBufferLengthHandler`.

`test/devices/test_deviceinterfaces.cpp` adds seven D151-legal cases: negative open (absent path folds to a
null descriptor), round-trip detail path, `InterfaceClass`, absent alias, absent property, null-descriptor
reads, and mutating-member compile verification. `winqor_devices.dll` and `QORTestDevices.exe` build exit 0
and the executable exits 0 with all 22 cases passing.

Slice 3's six descriptor bodies (`CreateRegKey`, `OpenRegKey`, `DeleteRegKey`, `GetPropertyKeys`,
`GetProperty`, `SetProperty`) were landed in the one-pass `deviceinterface.cpp` write ahead of its cursor, so
slice 3 added only `test/devices/test_devregkeys.cpp` and its CMakeLists entry. Slice 2 landed the four
`DeviceInfoList` mutations (`CreateInterface`, `RemoveInterface`, `DeleteInterfaceData`,
`InstallDeviceInterfaces`); slice 4 landed the three device reg-key verbs (`CreateDevRegKey`,
`OpenDevRegKey`, `DeleteDevRegKey`) and appended `openDevRegKeyReadShape` plus a compile-verification case to
`test_devregkeys.cpp`. Carried finding: the parameter name `interface` collided with a Windows-header macro
(`__STRUCT__`), so the two descriptor-argument verbs (`RemoveInterface`, `DeleteInterfaceData`) take
`descriptor` instead - never name a parameter `interface` in a TU that includes a Windows header.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the parent's item 5 - the interface families and
  the device reg keys - and is the last consumer of the `DeviceInterface` descriptor surface before the
  driver/params/installer/OEM families (item 6).
- Inputs (guaranteed by cursor order - parent items 1-4 execute before this plan): vocabulary in
  `common/structures.h`/`common/constants.h` (items 1-2), the `DeviceInfoList`/`DeviceInterface`
  scaffold + `types.h` + the file-local marshalling helpers in `deviceinfolist.cpp` (item 3), the
  `winqor_devices` target, `RegKey` and the `test/devices` harness with `QORTestDevices` (sibling child
  `../../ApiRegistryAndRegKey/plan.md`), and item 4's list core (`EnumInterface`, the USB-class
  `GetClassDevs` test pattern), element management and property families (`RegProperty` buffer +
  `DevPropKey` marshalling helpers, the `winqor_gui` link).
- Member assignments (measured from `api_layer/setup/setup.h`, 7 Dec 2026): interface management 11
  (`:69-79` - `SetupDiGetDeviceInterfaceDetailA/W` `:69-70`, `SetupDiGetDeviceInterfaceAlias` `:71`,
  `SetupDiOpenDeviceInterfaceA/W` `:72-73`, `SetupDiCreateDeviceInterfaceA/W` `:74-75`,
  `SetupDiRemoveDeviceInterface` `:76`, `SetupDiDeleteDeviceInterfaceData` `:77`,
  `SetupDiInstallDeviceInterfaces` `:78`, `SetupDiSetDeviceInterfaceDefault` `:79`), interface registry
  keys 7 (`:83-89` - `SetupDiCreateDeviceInterfaceRegKeyA/W` `:83-84`, `SetupDiOpenDeviceInterfaceRegKey`
  `:85`, `SetupDiDeleteDeviceInterfaceRegKey` `:86`, `SetupDiGetDeviceInterfacePropertyKeys` `:87`,
  `SetupDiGetDeviceInterfacePropertyW` `:88`, `SetupDiSetDeviceInterfacePropertyW` `:89`), device
  registry keys 4 (`:124-127` - `SetupDiCreateDevRegKeyA/W` `:124-125`, `SetupDiOpenDevRegKey` `:126`,
  `SetupDiDeleteDevRegKey` `:127`).
- Slice cut (D155 §1): reads 5 / mutations 6 / interface reg keys 7 / device reg keys 4 = 22, every
  member owned exactly once (D147); both reg-key families stay whole. A/W pairs collapse to wide-only
  public methods (root Context), so 22 SDK members map to 17 portable methods (3 + 5 + 6 + 3).
- Design mapping: §4.1 list verbs - `OpenInterface`, `CreateInterface`, `RemoveInterface`,
  `DeleteInterfaceData`, `InstallDeviceInterfaces`, `CreateDevRegKey`/`OpenDevRegKey`/`DeleteDevRegKey`
  (the list is the actor; the descriptor is the argument) - and the §4.2 `DeviceInterface` surface -
  `GetDetail`, `Alias`, `SetDefault`, reg key `Create/Open/Delete`, property get/set/keys. The scaffold
  (parent item 3, unit 5) declares the §4.2 surface in `deviceinterface.h` as pure declarations; these
  items supply the bodies and align any declaration that drifted.
- INF rule (D155 §2): the create-reg-key wrappers omit `InfHandle`/`InfSectionName` from their
  signatures and pass `NULL` for both internally - SDK-legal for existing interfaces and devices;
  `InfFile` only lands in root-phase 3 and `PrimitiveHandle` must not borrow an `HINF`. Root-phase 3 may
  add `InfFile`-taking overloads then; not pre-committed here.
- Constants (D155 §1): `REGSAM` access and the device-reg-key scope/hw-profile/key-type parameters pass
  through as `unsigned long` (no mirrored enum; precedent: item 4's slice 3 `SPDRP_*` as
  `unsigned long property`); interface `Flags` parameters whose SDK family has no phase-2 mirrored enum
  (`DIFF_*` on `SetupDiCreateDeviceInterface`/`SetupDiSetDeviceInterfaceDefault`) also pass through as
  `unsigned long`; the mirrored `DeviceInterfaceOpenFlags` (`DIODI_*`) and `DeviceInterfaceFlags`
  (`SPINT_*`) enums are used where the vocabulary already has them. Every SDK constant value is copied
  from the SDK at edit time, never from memory.
- Error folding (item 4 precedent): the api_layer's `CheckReturn` reports a continuable error and still
  returns the raw value (`api_layer/returncheck.h`; the `HKEY` pattern is
  `CheckReturn<HKEY, CheckNonZero<HKEY>>`, `api_layer/setup/classdriver.cpp:306-313`), so each wrapper
  checks the returned `BOOL`/`HKEY` itself and folds a failure into a null `DeviceInterface`, a null
  `RegKey`, an empty `RegProperty` or `false` - never letting it escape as an error, never throwing.
- Test policy (D151, hard constraint): read-path members get `QORTestDevices` cases asserting shape, not
  the presence of specific devices, interfaces or keys - every case tolerates zero interfaces and passes
  vacuously when the machine has none; mutating members are compile-verified (their definitions compile
  as part of the `winqor_devices` build) and never executed.
- Doc rule: the `src/` edits touch files whose `// doc:` lines name existing docs - read each doc before
  editing and update it in the same change if the contract it records changes.

## Decisions

- `docs/agent/decisions/D155.md` - the four-family slice cut (5/6/7/4 = 22, 17 portable methods) and the
  INF-parameter omission rule for the create-reg-key wrappers.
- `docs/agent/decisions/D151.md` - read-path-only tests; shape-not-device assertions; reg-key opens with
  `KEY_READ` count as D151-legal reads.
- `docs/agent/decisions/D154.md` - the <= 7-member slice cap and the A/W-collapse precedent this cut
  follows (context).
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context).

## Wrap the interface management reads

One pass over `deviceinfolist.h`/`.cpp` and `deviceinterface.h` plus one test file (5 SDK members -> 3
portable methods) (8 units):

1. `deviceinfolist.h` - `DeviceInterface OpenInterface(const std::wstring& devicePath,
   DeviceInterfaceOpenFlags flags)` over `SetupDiOpenDeviceInterfaceA/W` (`:72-73`, design §4.1).
2. `deviceinfolist.cpp` - body: A/W selection on `devicePath` (wide call), `cbSize` init, a failed
   `BOOL` folded into a null `DeviceInterface` (no throw).
3. `deviceinterface.h` - `DeviceInterfaceDetail GetDetail()` over `SetupDiGetDeviceInterfaceDetailA/W`
   (`:69-70`, design §4.2); if the scaffold already declared it, align the declaration in this pass.
4. `deviceinterface.h` - `DeviceInterface Alias(const qor::GUID& aliasClassGuid)` over
   `SetupDiGetDeviceInterfaceAlias` (`:71`, design §4.2); same align-if-declared rule.
5. `deviceinfolist.cpp` - both bodies: the two-pass buffer/`RequiredSize` retry for `GetDetail` (the
   pattern item 4's slice 3 proved), `SP_DEVICE_INTERFACE_DETAIL_DATA_W` <-> `DeviceInterfaceDetail`
   marshalling, and `SP_DEVICE_INTERFACE_DATA` -> `DeviceInterfaceData` for the alias result (the alias
   descriptor holds the returned native data plus the list back-reference; it carries no list index).
6. Descriptor plumbing: verify against the scaffold's `deviceinterface.h` that the native
   `SP_DEVICE_INTERFACE_DATA` + list back-reference it needs are present (design §4.2 - state kept by the
   list's `.cpp`); extend only if the scaffold left it open.
7. `test/devices/test_deviceinterfaces.cpp` - D151-legal cases: (a) `OpenInterface` with a nonexistent
   device path returns a null `DeviceInterface` without throwing (negative read); (b) round-trip - for
   each device of the USB-class list (item 4's slice 1 `GetClassDevs` + `At`), `EnumInterface` with the
   `GUID_DEVINTERFACE_USB_DEVICE` value copied from `um/devguid.h` at edit time tolerates zero
   interfaces machine-wide (vacuous pass); for each interface found, `GetDetail()` carries a sane
   `cbSize` and a non-empty `DevicePath`, `OpenInterface` on that path returns a descriptor whose
   `InterfaceClass()` equals the queried one, and `Alias` with the interface's own class guid returns a
   descriptor whose `InterfaceClass()` matches (shape only).
8. Edit `test/devices/CMakeLists.txt`: add `test_deviceinterfaces.cpp` to the `QORTestDevices` sources.

Inputs verified: parent items 1-4 executed (vocabulary, scaffold, `EnumInterface`, marshalling helpers);
`setup.h:69-79` re-read at edit time. Stop condition: `winqor_devices` and `QORTestDevices` build exit 0
and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the interface management mutations

One pass over `deviceinfolist.h`/`.cpp` and `deviceinterface.h` (6 SDK members -> 5 portable methods)
(5 units):

1. `deviceinfolist.h` - `DeviceInterface CreateInterface(const DeviceInfo& device, const qor::GUID&
   interfaceClassGuid, const std::wstring& referenceString, unsigned long flags)` over
   `SetupDiCreateDeviceInterfaceA/W` (`:74-75`, collapsed to W; the `DIFF_*` flags family has no phase-2
   mirrored enum so `flags` passes through as `unsigned long`, D155 §1 - the exact family is verified
   against the SDK at edit time).
2. `deviceinfolist.h` - `bool RemoveInterface(const DeviceInterface&)`, `bool DeleteInterfaceData(const
   DeviceInterface&)`, `bool InstallDeviceInterfaces(const DeviceInfo&)` over `:76-78`.
3. `deviceinterface.h` - `bool SetDefault(unsigned long flags)` over `SetupDiSetDeviceInterfaceDefault`
   (`:79`, design §4.2; the flags family is verified against the SDK at edit time and passes through per
   D155 §1 - no mirrored enum exists for it).
4. `deviceinfolist.cpp` - all five bodies; a failed `BOOL` folded into `false`/a null `DeviceInterface`
   (no throw).
5. D151 compile verification: the five definitions compile as part of the `winqor_devices` build; no
   test calls any of them (mutating members, never executed).

Inputs verified: slice 1 above built green and its tests pass. Stop condition: `winqor_devices` builds
exit 0 (the five definitions compile) and `QORTestDevices` still exits 0 (no new cases - every member in
this slice is mutating).

## Wrap the interface registry keys family

One pass over `deviceinterface.h`/`deviceinfolist.cpp` plus one test file (7 SDK members -> 6 portable
methods) (7 units):

1. `deviceinterface.h` - `RegKey CreateRegKey(unsigned long access)` over
   `SetupDiCreateDeviceInterfaceRegKeyA/W` (`:83-84`, collapsed to W; `Reserved` 0; the INF handle and
   section name are omitted from the signature and passed `NULL` internally, D155 §2).
2. `deviceinterface.h` - `RegKey OpenRegKey(unsigned long access)` over `SetupDiOpenDeviceInterfaceRegKey`
   (`:85`; `Reserved` 0; a D151-legal read with `KEY_READ`).
3. `deviceinterface.h` - `bool DeleteRegKey()` over `SetupDiDeleteDeviceInterfaceRegKey` (`:86`;
   `Reserved` 0).
4. `deviceinterface.h` - `std::vector<DevPropKey> GetPropertyKeys()`, `RegProperty GetProperty(const
   DevPropKey& key)`, `void SetProperty(const DevPropKey& key, const RegProperty& value, unsigned long
   flags)` over `:87-89` (design §4.2; the two readers are D151-legal reads, the setter is
   compile-verified; the property `Flags` parameters pass 0 internally, mirroring item 4's slice 3).
5. `deviceinfolist.cpp` - all six bodies: each `RegKey` is constructed from the returned non-null `HKEY`
   (the api_layer `CheckReturn<HKEY, CheckNonZero<HKEY>>` pattern, `classdriver.cpp:306-313`), a null
   handle folds into a null `RegKey`; `GetPropertyKeys` is two-pass (count, then fill, with the
   `RequiredPropertyKeyCount` retry); item 4's slice 3 `RegProperty` buffer + `DevPropKey` marshalling
   helpers (file-local in `deviceinfolist.cpp`) are reused, extended only if left open.
6. `test/devices/test_devregkeys.cpp` - D151-legal cases: (a) `OpenRegKey` with `KEY_READ` on an
   interface - the interface itself is tolerated as absent (vacuous pass); when found, the result is
   null or non-null without throwing and a non-null key closes through the `RegKey` destructor (shape
   only); (b) `GetPropertyKeys()` on an existing interface returns a vector whose size equals the count
   the two-pass call reports (vacuous when no interfaces); (c) `GetProperty` with a known-absent key
   returns an empty `RegProperty` without throwing. `CreateRegKey`/`DeleteRegKey`/`SetProperty` are
   compile-verified (library build), never executed.
7. Edit `test/devices/CMakeLists.txt`: add `test_devregkeys.cpp` to the `QORTestDevices` sources.

Inputs verified: slice 2 above built green. Stop condition: `winqor_devices` and `QORTestDevices` build
exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.

## Wrap the device registry keys family

One pass over `deviceinfolist.h`/`.cpp` plus a test append (4 SDK members -> 3 portable methods)
(5 units):

1. `deviceinfolist.h` - `RegKey CreateDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned
   long hwProfile, unsigned long keyType)` over `SetupDiCreateDevRegKeyA/W` (`:124-125`, collapsed to W;
   the INF handle and section name are omitted and passed `NULL` internally, D155 §2; the scope/
   hw-profile/key-type values are the SDK `DIOCR_*`/`DIREG_*` constants passed through as `unsigned
   long`, D155 §1).
2. `deviceinfolist.h` - `RegKey OpenDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned
   long hwProfile, unsigned long keyType, unsigned long access)` over `SetupDiOpenDevRegKey` (`:126`; a
   D151-legal read with `KEY_READ`).
3. `deviceinfolist.h` - `bool DeleteDevRegKey(const DeviceInfo& device, unsigned long scope, unsigned
   long hwProfile, unsigned long keyType)` over `SetupDiDeleteDevRegKey` (`:127`).
4. `deviceinfolist.cpp` - all three bodies; each `RegKey` from the returned non-null `HKEY` (the same
   `CheckReturn<HKEY, CheckNonZero<HKEY>>` pattern slice 3 used), a null handle folding into a null
   `RegKey`.
5. `test/devices/test_devregkeys.cpp` - append the D151-legal case: `OpenDevRegKey` with `KEY_READ` and
   the SDK `DIREG_DEV` value (copied from `SetupAPI.h` at edit time, never from memory) on the first
   enumerated device of the USB-class list (item 4's slice 1) does not throw; the result is null
   (absent key) or non-null and closes through the `RegKey` destructor (shape only).
   `CreateDevRegKey`/`DeleteDevRegKey` are compile-verified (library build), never executed.

Inputs verified: slice 3 above built green and its tests pass. Stop condition: `winqor_devices` and
`QORTestDevices` build exit 0 and the `QORTestDevices` executable exits 0 with all cases passing.