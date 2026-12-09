---
Type: Plan
Title: "Add property keys and icon sizes to constants.h"
Parent: ../plan.md
Level: 2
Cursor: 6
Items:
  - Title: Add the structures.h include and the DEVPKEY_Device_* keys
    Status: Atomic
    Content:
  - Title: Add the DEVPKEY_DeviceContainer_* keys
    Status: Atomic
    Content:
  - Title: Add the DEVPKEY_DeviceClass_* keys
    Status: Atomic
    Content:
  - Title: Add the DEVPKEY_DeviceInterface_* and DeviceInterfaceClass_* keys
    Status: Atomic
    Content:
  - Title: Add the remaining misc keys
    Status: Atomic
    Content:
  - Title: Add the icon-size constants
    Status: Atomic
    Content:
---

## Goal

Add the 201 well-known `DEVPROPKEY` property keys and the three icon-size constants that design §2
routes to `src/platform/os/windows/common/constants.h`, as six atomic edit-passes, so the phase-2
property/interface/class members and the phase-7 icon loaders can name keys portably.

## Resume

Cursor 6 - all six `Atomic` items executed 8 Dec 2026. `constants.h` now carries all 201 `devpkey.h` keys
as `static constexpr DevPropKey` rows plus the three icon sizes, inside `qor::platform::win`, with the
`structures.h` include wired at the top. The plan is terminal and executed; the parent item
(`../plan.md` item 2) is `Refined` and its next action is item 3 (the scaffold).

Execution findings the parent must carry:

1. **The plan's family counts were wrong.** Measured from `devpkey.h` (SDK 10.0.26100.0):
   `DEVPKEY_Device_*` 114, `DEVPKEY_DeviceContainer_*` 50, `DEVPKEY_DeviceClass_*` 20,
   `DEVPKEY_DeviceInterface_*` 7, `DEVPKEY_DeviceInterfaceClass_*` 2, misc 8 - total 201. The plan's
   "Container 52 / Class 18" split is off by two each way; the total 201 holds and the SDK file is
   authoritative.
2. **Three name collisions, disambiguated.** Flattening `DEVPKEY_Device_ContainerModelName`,
   `..._ContainerManufacturer` and `..._ContainerIcon` to PascalCase collides with
   `DEVPKEY_DeviceContainer_ModelName`, `..._Manufacturer`, `..._Icon`. Resolved by preserving the SDK
   underscore boundary on the three Device-family keys: `DevPropKeyDevice_ContainerModelName`,
   `DevPropKeyDevice_ContainerManufacturer`, `DevPropKeyDevice_ContainerIcon`. The plan's "no
   per-family disambiguation is needed" claim was wrong; the build gate would have caught it.
3. **`DEVPKEY_NAME` -> `DevPropKeyName`** (PascalCase per the plan's example, not all-caps); the `DHP`
   acronym in `DEVPKEY_Device_DHP_Rebalance_Policy` stays uppercase.
4. **The build gate is real for `constants.h`** (unlike `structures.h`): `winqor_common` compiles
   `handles/handle.cpp`, which includes `constants.h`, so `msbuild winqor_common.vcxproj` is a genuine
   gate. Green after every item.
5. **Fidelity verified:** a script re-derived all 201 rows from `devpkey.h` and diffed them against the
   landed rows - 201/201 match, zero mismatches.

## Context

- Parent goal (`../plan.md`): implement `winqor_devices` over all 314 `SetupApi` members per
  `docs/future/winqor_devicesDesign.md`. This plan is the `constants.h` half of the parent's item 2;
  the sibling child `../PortableStructsAndEnums/plan.md` lays the `structures.h` half.
- Single named artifact: `src/platform/os/windows/common/constants.h` (namespace
  `qor{platform{win{` opened at :35, closed at :430; `// doc:` line already present at :3). All six
  items are one edit-pass against this one file, so each is `Atomic` per the gate; the child is
  terminal (all `Atomic`).
- Scope pinned by D153 (user decision, 7 Dec 2026): **all 201** `DEFINE_DEVPROPKEY` keys in
  `shared/devpkey.h` (SDK 10.0.26100.0), measured by family: `DEVPKEY_Device_*` 114,
  `DEVPKEY_DeviceContainer_*` 52, `DEVPKEY_DeviceClass_*` 18, `DEVPKEY_DeviceInterface_*` 7,
  `DEVPKEY_DeviceInterfaceClass_*` 2, misc 8 (`DEVPKEY_NAME`, `DEVPKEY_DrvPkg_*` 6,
  `DEVPKEY_DevQuery_ObjectType`). The full set lands, not the device-family subset - the property
  members take a `DevPropKey` from the caller, so these constants are caller conveniences and the
  mirror is complete.
- Portable form (D153 §2): one `static constexpr DevPropKey` row per key, inside the existing
  `qor::platform::win` namespace block. `DevPropKey` (`common/structures.h`, laid by sibling child
  item 2, D152 §2) is `{qor::GUID FmtId; unsigned long Pid;}` - an aggregate of an aggregate, so each
  row initialises `{ { Data1, Data2, Data3, { b0..b7 } }, pid }` field-by-field from the SDK's
  `DEFINE_DEVPROPKEY(name, fmtid..., pid)` argument list. `qor::GUID` is a plain aggregate
  (`src/qor/essentials/datastructures/guid.h:12-44`, `constexpr null_guid` precedent at :46), so the
  rows are `constexpr`-legal. Values are copied from `devpkey.h`, never from memory or this plan's
  prose.
- Naming: portable name = `DevPropKey` + family + name, PascalCase, `DEVPKEY_` prefix dropped
  (`DEVPKEY_Device_InstanceId` -> `DevPropKeyDeviceInstanceId`, `DEVPKEY_NAME` -> `DevPropKeyName`).
  All 201 names are distinct after the prefix drop (verified against the family counts above), so no
  per-family disambiguation is needed; the build gate catches any residual collision.
- File conventions (verified): the file has no includes today; the common-folder include style is the
  full repo path (`structures.h:7-8`: `#include "src/platform/compiler/compiler.h"`), so the new
  include is `#include "src/platform/os/windows/common/structures.h"` at the top. No include cycle:
  `structures.h` includes only `compiler.h`, `rect.h` and (after its own plan's item 1) `guid.h`.
  `constexpr` rows inside the namespace are the file's dominant style (:59 onward); the macro block at
  the top is for C-linkage names and stays untouched.
- Input dependency: item 1's include and every row need `DevPropKey` from
  `common/structures.h`, which sibling child `../PortableStructsAndEnums/plan.md` item 2 lays. The
  parent's cursor executes item 1's subtree before this one, so the input is present by the time this
  plan runs.
- Stop condition of every item: `winqor_common` builds clean (exit 0, zero error lines) and a grep of
  `constants.h` prints every enumerated name present.

## Decisions

- `docs/agent/decisions/D153.md` - scope pinned: all 201 `devpkey.h` keys mirrored as
  `constexpr DevPropKey` rows; icon sizes land as `IconSizeSmall` 16 / `IconSizeLarge` 32 /
  `IconSizeJumbo` 256.
- `docs/agent/decisions/D152.md` - `constants.h` holds only the `DEVPKEY_*` keys, the icon sizes and
  non-flag constants (flag values live on the `structures.h` enums); `DevPropKey` mirrors the SDK
  (`{GUID; ULONG}`); `qor::GUID` is qualified explicitly.
- `docs/agent/decisions/D150.md` - the icon-size constants land here, not deferred (completes the
  "add now" half with the D153 values).
- `docs/agent/decisions/D147.md` - the family partition is authoritative (context for why these
  constants exist).

## Add the structures.h include and the DEVPKEY_Device_* keys

One pass against `src/platform/os/windows/common/constants.h`. First the header wiring (not a counted
unit): add `#include "src/platform/os/windows/common/structures.h"` above the include guard region
(the file's first line is the license header; the include goes after it, before
`#ifndef QOR_PP_H_OS_WINDOWS_COMMON_CONSTANTS`). Then 114 units: one `static constexpr DevPropKey` row
per `DEVPKEY_Device_*` key in `shared/devpkey.h`, inside the `qor::platform::win` namespace, each
named `DevPropKey` + name-without-prefix + PascalCase (`DEVPKEY_Device_DeviceDesc` ->
`DevPropKeyDeviceDeviceDesc`, `DEVPKEY_Device_InstanceId` -> `DevPropKeyDeviceInstanceId`), each
initialised field-by-field from the SDK `DEFINE_DEVPROPKEY` argument list. Group the rows under a
`// DEVPKEY_Device_* keys` comment.

Inputs verified: sibling child item 2 landed (`DevPropKey` present in `structures.h`); the
`DEVPKEY_Device_*` block of `devpkey.h` read at source. Stop condition: `winqor_common` builds exit 0;
a grep counts 114 `DevPropKeyDevice` rows plus the include line.

## Add the DEVPKEY_DeviceContainer_* keys

One pass adding 52 units: one `static constexpr DevPropKey` row per `DEVPKEY_DeviceContainer_*` key
(`DEVPKEY_DeviceContainer_Address` -> `DevPropKeyDeviceContainerAddress` and so on), same form and
placement as item 1, grouped under a `// DEVPKEY_DeviceContainer_* keys` comment.

Inputs verified: item 1 built green. Stop condition: `winqor_common` builds exit 0; a grep counts 52
`DevPropKeyDeviceContainer` rows.

## Add the DEVPKEY_DeviceClass_* keys

One pass adding 18 units: one row per `DEVPKEY_DeviceClass_*` key
(`DEVPKEY_DeviceClass_ClassName` -> `DevPropKeyDeviceClassClassName` and so on), grouped under a
`// DEVPKEY_DeviceClass_* keys` comment.

Inputs verified: items 1-2 built green. Stop condition: `winqor_common` builds exit 0; a grep counts
18 `DevPropKeyDeviceClass` rows.

## Add the DEVPKEY_DeviceInterface_* and DeviceInterfaceClass_* keys

One pass adding 9 units: 7 rows for `DEVPKEY_DeviceInterface_*`
(`DEVPKEY_DeviceInterface_FriendlyName` -> `DevPropKeyDeviceInterfaceFriendlyName` and so on) and 2
for `DEVPKEY_DeviceInterfaceClass_*` (`DEVPKEY_DeviceInterfaceClass_DefaultInterface` ->
`DevPropKeyDeviceInterfaceClassDefaultInterface`, `..._Name` -> `...ClassName`), grouped under a
`// DEVPKEY_DeviceInterface_* keys` comment.

Inputs verified: items 1-3 built green. Stop condition: `winqor_common` builds exit 0; a grep counts 9
`DevPropKeyDeviceInterface` rows.

## Add the remaining misc keys

One pass adding 8 units: `DEVPKEY_NAME` -> `DevPropKeyName`; the six `DEVPKEY_DrvPkg_*` keys
(`DEVPKEY_DrvPkg_Model` -> `DevPropKeyDrvPkgModel` and so on); `DEVPKEY_DevQuery_ObjectType` ->
`DevPropKeyDevQueryObjectType` - grouped under a `// Other well-known keys` comment. This completes
the 201-key mirror (114 + 52 + 18 + 9 + 8 = 201).

Inputs verified: items 1-4 built green. Stop condition: `winqor_common` builds exit 0; a grep of
`constants.h` counts exactly 201 `static constexpr DevPropKey` rows.

## Add the icon-size constants

One pass adding 3 units: `constexpr int IconSizeSmall = 16;`, `constexpr int IconSizeLarge = 32;`,
`constexpr int IconSizeJumbo = 256;` (D153 §3 - the shell's conventional small/large/jumbo icon
sizes for `SetupDiLoadDeviceIcon`'s `cxIcon`/`cyIcon`; the SDK defines no enum here), inside the
`qor::platform::win` namespace under a `// Icon sizing (SetupDiLoadDeviceIcon)` comment. The existing
`SMCX*`/`SMCY*` metric-index rows are unrelated and untouched.

Inputs verified: items 1-5 built green. Stop condition: `winqor_common` builds exit 0; a grep prints
`IconSizeSmall`, `IconSizeLarge`, `IconSizeJumbo`.