---
Type: Plan
Title: "Wrap the device info set family"
Parent: "../plan.md"
Level: 1
Cursor: 7
Items:
  - Title: Wrap the device info list and selected device/driver group
    Status: Refined
    Content: ./DeviceInfoListSelectedDrv/plan.md
  - Title: Wrap the class info and class name/GUID group
    Status: Refined
    Content: ./WrapClassInfoClassGUID/plan.md
  - Title: Wrap the class installer and device install/state group
    Status: Refined
    Content: ./WrapClassInstallerDeviceInstall/plan.md
  - Title: Wrap the class install and registry key group
    Status: Refined
    Content: ./WrapClassInstallRegKeys/plan.md
  - Title: Wrap the property group
    Status: Refined
    Content: ./WrapPropertyGroup/plan.md
  - Title: Wrap the hardware profile, icon and image list group
    Status: Refined
    Content: ./HwProfileIconImageList/plan.md
  - Title: Wrap the install params, OEM and actual sections group
    Status: Refined
    Content: ./InstallParamsOemActualSections/plan.md
---

## Goal

The 102 in-scope `SetupDi*` declarations of the DeviceInfoSet census category become stateless, verbatim-signature `SetupApi` members in `winqor_api_setup`, cut into seven sub-family groups, each group refined into Atomic leaves of at most 10 census rows.

## Resume

Cursor 0 - all seven items refined and terminal. Item 7 "Wrap the install params, OEM and actual sections group" refined into `./InstallParamsOemActualSections/plan.md` (Level 2, terminal - five Atomic leaves, 2 + 2 + 2 + 2 + 6 rows: the 2 device install params rows, 2 class install params rows, 2 driver install params rows, 2 OEM disk/driver rows and 6 actual models/section rows, all in `devinfo.cpp`; all 20 return `BOOL` per SDK 10.0.26100.0, the ten A/W pairs bind separate members with explicit `_A`/`_W` names, the two OEM rows are single exports, stem macros exist for every A/W pair and are never bound, no deferred row falls in this sub-family, no new source file). The six siblings refined earlier: item 1 into `./DeviceInfoListSelectedDrv/plan.md` (11 rows), item 2 into `./WrapClassInfoClassGUID/plan.md` (11 rows), item 3 into `./WrapClassInstallerDeviceInstall/plan.md` (12 rows + 1 deferred), item 4 into `./WrapClassInstallRegKeys/plan.md` (15 rows), item 5 into `./WrapPropertyGroup/plan.md` (18 rows + 2 deferred), item 6 into `./HwProfileIconImageList/plan.md` (15 rows + 1 deferred). Next: return to the root; the DeviceInfoSet group is complete, so the root item "Wrap the device info set family" closes and the root cursor advances to "Wrap the queue and install families".

Execution state (7 Dec 2026): item 1's subtree `./DeviceInfoListSelectedDrv/plan.md` is fully executed and closed (leaf 1: the 5 device info list / element rows, census DeviceInfoSet 106 -> 101; leaf 2: the 6 selected driver/device rows, 101 -> 95; build green at each step, 95 exports after leaf 2). Item 2 `./WrapClassInfoClassGUID/plan.md` is fully executed and closed too (both leaves, census DeviceInfoSet 95 -> 84, build green, zero uncatalogued). Item 3 `./WrapClassInstallerDeviceInstall/plan.md` is fully executed and closed too (both leaves, census DeviceInfoSet 84 -> 72, build green after one fixed compile error, zero uncatalogued). Item 4 `./WrapClassInstallRegKeys/plan.md` is fully executed and closed too (three leaves, census DeviceInfoSet 72 -> 57, build green, zero uncatalogued, first `HKEY`-returning members bound with `CheckNonZero< HKEY >`). Item 5 `./WrapPropertyGroup/plan.md` is fully executed and closed too (three leaves, census DeviceInfoSet 57 -> 39, build green, zero uncatalogued). Item 6 `./HwProfileIconImageList/plan.md` is fully executed and closed too (three leaves in one census/build pass: 7 hardware profile rows in `devinfo.cpp` under `//Hardware profile`, 8 icon and image list rows in `classdriver.cpp` under `//Class icon and image list`; census DeviceInfoSet 39 -> 24, total remaining 172, zero uncatalogued; build green, zero `error`/`warning`/`LNK` lines). Item 7 `./InstallParamsOemActualSections/plan.md` is fully executed and closed (five leaves in one census/build pass, all in `devinfo.cpp` under `//Device install params`, `//Class install params`, `//Driver install params`, `//OEM disk and driver`, `//Actual models and section`; the child's leaf cut was corrected mid-execution to own all 20 parent rows - the three param leaves extended from getter-only to get+set pairs; census DeviceInfoSet 24 -> 4, the 4 being exactly the deferred deprecated rows, total remaining 152, wrapped 182, zero uncatalogued; build green; 186 export names, all 20 new members present). All seven items are closed - this plan is complete, all 102 in-scope DeviceInfoSet rows are wrapped, and the root item "Wrap the device info set family" closes with it. The root Cursor advances to 2 - next open root item is item 3 "Wrap the queue and install families" (`./WrapQueueInstallFamilies/plan.md`, Level 1, seven Atomic leaves).

## Context

Parent goal (root `## Goal`): complete the `winqor_api_setup` library by wrapping the 246 in-scope `setupapi.h` declarations the census shows unwrapped (254 minus the 8 deprecated excluded), in the same stateless, verbatim-signature style as the 80 already wrapped.

Locked decisions inherited from the root `## Decisions`: A/W binding spelling follows `docs/agent/decisions/D13.md`; the build is x64-only per `docs/agent/decisions/D17.md`; `returncheck.h` gains a check type only when no existing check binds; scope is all 254 census declarations minus the 8 deprecated = 246 in scope, with each excluded entry marked `Deferred` in whichever child plan owns its census rows and never sliced into a leaf.

Siblings (the other root items): Confirm the scope with the user (closed); Wrap the queue and install families; Wrap the source, dialog and directory families; Wrap the space and log families; Integrate the build and verify the exports.

House pattern (the 80 wrapped declarations / 68 `setup.h` members): each wrapper opens `qor_pp_fcontext;` then `Win32ErrorHandler _;` then binds with `qor_pp_useswinapi(setupapi, Name)` / `qor_pp_useswinapiAW(setupapi, Name)` (GetModuleHandle + GetProcAddress, no import library, no `SETUPAPI.DLL` import), then checks with `CheckReturn<BOOL, BoolCheck>::TType` for `BOOL`, `CheckReturn<HDEVINFO, CheckNonZero<HDEVINFO>>::TType` for handle returns, `TCheckFailureValue` for sentinel returns, `Library::voidCall` for `VOID`. `HDEVINFO`/structure out-params are caller-allocated; the caller sets `cbSize` per the SDK contract. A new `.cpp` source carries a `// doc: docs/src/platform/os/windows/api_layer/setup/<name>.md` line and an entry in `setup/CMakeLists.txt`; wiring the build and verifying the exports is root item 6, not this plan.

Census authority: `../census.md`, regenerated by `../census.ps1`, lists 254 remaining declarations over 16 categories; the DeviceInfoSet category is 106, of which 102 are in scope. Every row owned below is stamped with its `setupapi.h` line. A declaration counts as wrapped when `setup.h` declares it verbatim, so each leaf's stop condition is a `../census.ps1` re-run printing the reduced remaining count.

## Decisions

- A/W binding for the new wrappers: **separate members.** Each A/W pair in this family wraps as two `setup.h` members with explicit `_A`/`_W` names, each bound with the bare `qor_pp_useswinapi(setupapi, <explicit name>)` - the dominant house pattern (`purpose.md` "A/W strategy"; the INF-query batch, 6 Dec 2026). This is D13-safe: D13's failure classes (a Stem macro-expanding to `StemW` under UNICODE, `#undef`-ed stems) apply to bare Stem bindings; explicit `_A`/`_W` names are never macro-expanded and are real `setupapi.dll` exports, so the bare spelling resolves literally. Linked: `docs/agent/decisions/D13.md`.
- Single exports (no A/W variant) bind the bare single name; the wide-only `...W` property APIs bind the explicit `...W`. The AW-stem route (one stem-named member via `qor_pp_useswinapiAW`) stays reserved for the already-wrapped string-parameter macro exports (`SetupDiGetClassDevs/Ex`, `SetupDiCreateDeviceInfoListEx`) and the INF-parsing batch; it is not extended to new pairs without a user decision. Note: `purpose.md`'s claim that the separate-wrapped pairs "have no macro" is imprecise (`setupapi.h` defines stem macros for most of them), but the recorded wrapping choice - separate members - is what this plan follows.
- The four deprecated DeviceInfoSet entries are out of scope (root scope decision) and are recorded `Deferred` in the group that owns their census rows, never sliced into a leaf: `SetupDiGetWizardPage` (7266) in the class installer group; `SetupDiGetClassDevPropertySheetsA/W` (7012/7024) in the property group; `SetupDiDrawMiniIcon` (6928) in the hardware profile/icon group.
- Cut rule: the 106 DeviceInfoSet rows are owned by exactly one group each (102 in scope + 4 deferred = 106); the group cut is fixed below and re-checked by the census re-run, not by prose.

## Wrap the device info list and selected device/driver group

Sub-family: device info set list queries, element registration, driver-info search cancel, and the selected device/driver. 11 in-scope census rows (`setupapi.h` line + declaration):

5124 SetupDiGetDeviceInfoListClass, 5132 SetupDiGetDeviceInfoListDetailA, 5140 SetupDiGetDeviceInfoListDetailW, 5517 SetupDiRegisterDeviceInfo, 5549 SetupDiCancelDriverInfoSearch, 5586 SetupDiGetSelectedDriverA, 5595 SetupDiGetSelectedDriverW, 5611 SetupDiSetSelectedDriverA, 5620 SetupDiSetSelectedDriverW, 7278 SetupDiGetSelectedDevice, 7287 SetupDiSetSelectedDevice.

Over the 10-unit leaf budget, so it refines into a child plan splitting these rows into Atomic leaves of at most 10, each leaf following the house pattern and the separate-member A/W decision above. Stop condition for the group: the census re-run prints the DeviceInfoSet remaining count reduced by these 11. Refined 6 Dec 2026 into `./DeviceInfoListSelectedDrv/plan.md` (Level 2, terminal): leaf 1 owns the 5 list/element rows (5124, 5132, 5140, 5517, 5549), leaf 2 owns the 6 selected driver/device rows (5586, 5595, 5611, 5620, 7278, 7287); all 11 land in `devinfo.cpp` with declarations in `setup.h`, so no new source file, `// doc:` line, or `CMakeLists.txt` entry comes from this group.

## Wrap the class info and class name/GUID group

Sub-family: INF class lookup, class info list build, class description (Ex), class name from GUID (Ex), class GUIDs from name (Ex). 11 in-scope census rows:

5756 SetupDiGetINFClassA, 5767 SetupDiGetINFClassW, 5793 SetupDiBuildClassInfoList, 5804 SetupDiBuildClassInfoListExA, 5817 SetupDiBuildClassInfoListExW, 5863 SetupDiGetClassDescriptionExA, 5875 SetupDiGetClassDescriptionExW, 7106 SetupDiClassNameFromGuidExA, 7118 SetupDiClassNameFromGuidExW, 7166 SetupDiClassGuidsFromNameExA, 7179 SetupDiClassGuidsFromNameExW.

Over the 10-unit leaf budget, so it refines into a child plan splitting these rows into Atomic leaves of at most 10. Stop condition: the census re-run prints the DeviceInfoSet remaining count reduced by these 11. Refined 6 Dec 2026 into `./WrapClassInfoClassGUID/plan.md` (Level 2, terminal): leaf 1 owns the 5 INF class lookup / class info list rows (5756, 5767, 5793, 5804, 5817), leaf 2 owns the 6 class description / class name-GUID Ex rows (5863, 5875, 7106, 7118, 7166, 7179); all 11 land in `classdriver.cpp` - where the non-Ex siblings (`SetupDiClassNameFromGuidA/W`, `SetupDiClassGuidsFromNameA/W`, `SetupDiGetClassDescriptionA/W`) already live - with declarations in `setup.h`, so no new source file, `// doc:` line, or `CMakeLists.txt` entry comes from this group.

## Wrap the class installer and device install/state group

Sub-family: class installer call, device interface install/default, device select, device install/driver-files/co-installer registration/remove/unremove/restart/change-state. 12 in-scope census rows:

5479 SetupDiInstallDeviceInterfaces, 5495 SetupDiSetDeviceInterfaceDefault, 5894 SetupDiCallClassInstaller, 5907 SetupDiSelectDevice, 5919 SetupDiSelectBestCompatDrv, 5931 SetupDiInstallDevice, 5943 SetupDiInstallDriverFiles, 5955 SetupDiRegisterCoDeviceInstallers, 5967 SetupDiRemoveDevice, 5979 SetupDiUnremoveDevice, 5989 SetupDiRestartDevices, 6002 SetupDiChangeState.

This group also owns one deferred row, recorded `Deferred` and never sliced: 7266 SetupDiGetWizardPage (deprecated, root scope decision). Over the 10-unit leaf budget on its 12 in-scope rows, so it refines into a child plan splitting those into Atomic leaves of at most 10. Stop condition: the census re-run prints the DeviceInfoSet remaining count reduced by these 12. Refined 6 Dec 2026 into `./WrapClassInstallerDeviceInstall/plan.md` (Level 2, terminal): leaf 1 owns the 2 device interface rows (5479, 5495) landing in `devinterface.cpp`, leaf 2 owns the 10 class installer / device selection / install-state rows (5894, 5907, 5919, 5931, 5943, 5955, 5967, 5979, 5989, 6002) landing in `devinfo.cpp`; all 12 are `BOOL`-returning single exports with declarations in `setup.h`, so no new source file, `// doc:` line, or `CMakeLists.txt` entry comes from this group.

## Wrap the class install and registry key group

Sub-family: class install (Ex), and the class/device/interface registry key open/create/delete. 15 in-scope census rows:

6011 SetupDiInstallClassA, 6021 SetupDiInstallClassW, 6038 SetupDiInstallClassExA, 6051 SetupDiInstallClassExW, 6072 SetupDiOpenClassRegKey, 6088 SetupDiOpenClassRegKeyExA, 6100 SetupDiOpenClassRegKeyExW, 6119 SetupDiCreateDeviceInterfaceRegKeyA, 6132 SetupDiCreateDeviceInterfaceRegKeyW, 6163 SetupDiOpenDeviceInterfaceRegKey, 6179 SetupDiDeleteDeviceInterfaceRegKey, 6203 SetupDiCreateDevRegKeyA, 6217 SetupDiCreateDevRegKeyW, 6238 SetupDiOpenDevRegKey, 6251 SetupDiDeleteDevRegKey.

Over the 10-unit leaf budget, so it refines into a child plan splitting these rows into Atomic leaves of at most 10. Stop condition: the census re-run prints the DeviceInfoSet remaining count reduced by these 15. Refined 6 Dec 2026 into `./WrapClassInstallRegKeys/plan.md` (Level 2, terminal): leaf 1 owns the 7 class install / class registry key rows (6011, 6021, 6038, 6051, 6072, 6088, 6100) landing in `classdriver.cpp`, leaf 2 owns the 4 device interface registry key rows (6119, 6132, 6163, 6179) landing in `devinterface.cpp`, leaf 3 owns the 4 device registry key rows (6203, 6217, 6238, 6251) landing in `devinfo.cpp`; nine rows return `HKEY` per SDK 10.0.26100.0 (including the two `SetupDiCreateDeviceInterfaceRegKey` and two `SetupDiCreateDevRegKey` rows, verified in the header) and bind `CheckReturn< HKEY, CheckNonZero< HKEY > >::TType` - the library's first `HKEY` member, no new check type - while the six `BOOL` rows bind `BoolCheck`; all declarations go in `setup.h`, so no new source file, `// doc:` line, or `CMakeLists.txt` entry comes from this group.

## Wrap the property group

Sub-family: the device/interface/class property API (Keys + W getters/setters), class registry property, and custom device property. 18 in-scope census rows:

6307 SetupDiGetDevicePropertyKeys, 6323 SetupDiGetDevicePropertyW, 6341 SetupDiSetDevicePropertyW, 6358 SetupDiGetDeviceInterfacePropertyKeys, 6374 SetupDiGetDeviceInterfacePropertyW, 6392 SetupDiSetDeviceInterfacePropertyW, 6416 SetupDiGetClassPropertyKeys, 6427 SetupDiGetClassPropertyKeysExW, 6448 SetupDiGetClassPropertyW, 6469 SetupDiGetClassPropertyExW, 6488 SetupDiSetClassPropertyW, 6504 SetupDiSetClassPropertyExW, 6635 SetupDiGetClassRegistryPropertyA, 6650 SetupDiGetClassRegistryPropertyW, 6702 SetupDiSetClassRegistryPropertyA, 6714 SetupDiSetClassRegistryPropertyW, 7559 SetupDiGetCustomDevicePropertyA, 7574 SetupDiGetCustomDevicePropertyW.

This group also owns two deferred rows, recorded `Deferred` and never sliced: 7012 SetupDiGetClassDevPropertySheetsA, 7024 SetupDiGetClassDevPropertySheetsW (deprecated, root scope decision). The property API is wide-only except the class-registry and custom-property pairs: the `...W`-only rows bind the explicit `...W`, the A/W pairs wrap as separate members. Over the 10-unit leaf budget on its 18 in-scope rows, so it refines into a child plan splitting those into Atomic leaves of at most 10. Stop condition: the census re-run prints the DeviceInfoSet remaining count reduced by these 18. Refined 6 Dec 2026 into `./WrapPropertyGroup/plan.md` (Level 2, three Atomic leaves): leaf 1 owns the 6 device/device-interface property rows (6307, 6323, 6341 in `devprop.cpp` + 6358, 6374, 6392 in `devinterface.cpp`), leaf 2 owns the 6 class property rows (6416, 6427, 6448, 6469, 6488, 6504 in `classdriver.cpp`), leaf 3 owns the 6 class registry / custom device property rows (6635, 6650, 6702, 6714, 7559, 7574 in `devprop.cpp`); all 18 return `BOOL` per SDK 10.0.26100.0 and bind `BoolCheck`, the wide-only `...W` rows bind the explicit name, the four A/W pairs bind separate members, no new source file, `// doc:` line, or `CMakeLists.txt` entry comes from this group.

## Wrap the hardware profile, icon and image list group

Sub-family: hardware profile list and friendly name, class/device icon load, class bitmap index, and the class image list lifecycle. 15 in-scope census rows:

6263 SetupDiGetHwProfileList, 6274 SetupDiGetHwProfileListExA, 6287 SetupDiGetHwProfileListExW, 7198 SetupDiGetHwProfileFriendlyNameA, 7208 SetupDiGetHwProfileFriendlyNameW, 7225 SetupDiGetHwProfileFriendlyNameExA, 7237 SetupDiGetHwProfileFriendlyNameExW, 6895 SetupDiLoadClassIcon, 6906 SetupDiLoadDeviceIcon, 6939 SetupDiGetClassBitmapIndex, 6948 SetupDiGetClassImageList, 6956 SetupDiGetClassImageListExA, 6965 SetupDiGetClassImageListExW, 6981 SetupDiGetClassImageIndex, 6991 SetupDiDestroyClassImageList.

This group also owns one deferred row, recorded `Deferred` and never sliced: 6928 SetupDiDrawMiniIcon (deprecated, root scope decision). Over the 10-unit leaf budget, so it refines into a child plan splitting these rows into Atomic leaves of at most 10. Stop condition: the census re-run prints the DeviceInfoSet remaining count reduced by these 15. Refined 6 Dec 2026 into `./HwProfileIconImageList/plan.md` (Level 2, terminal): leaf 1 owns the 7 hardware profile list / friendly name rows (6263, 6274, 6287, 7198, 7208, 7225, 7237) landing in `devinfo.cpp`, leaf 2 owns the 3 icon load / class bitmap index rows (6895, 6906, 6939) landing in `classdriver.cpp`, leaf 3 owns the 5 class image list lifecycle rows (6948, 6956, 6965, 6981, 6991) landing in `classdriver.cpp`; all 15 are `BOOL`-returning per SDK 10.0.26100.0, the four A/W pairs bind separate members, `SetupDiGetHwProfileList` is verified a real single export (declared directly in the header, exact symbol in `setupapi.lib`) rather than a stem macro, no new source file, `// doc:` line, or `CMakeLists.txt` entry comes from this group.

## Wrap the install params, OEM and actual sections group

Sub-family: device/class/driver install params get/set, OEM disk/driver prompts, and the actual models/section resolution. 20 in-scope census rows:

6734 SetupDiGetDeviceInstallParamsA, 6743 SetupDiGetDeviceInstallParamsW, 6759 SetupDiGetClassInstallParamsA, 6771 SetupDiGetClassInstallParamsW, 6789 SetupDiSetDeviceInstallParamsA, 6798 SetupDiSetDeviceInstallParamsW, 6814 SetupDiSetClassInstallParamsA, 6824 SetupDiSetClassInstallParamsW, 6841 SetupDiGetDriverInstallParamsA, 6851 SetupDiGetDriverInstallParamsW, 6868 SetupDiSetDriverInstallParamsA, 6878 SetupDiSetDriverInstallParamsW, 7060 SetupDiAskForOEMDisk, 7069 SetupDiSelectOEMDrv, 7298 SetupDiGetActualModelsSectionA, 7310 SetupDiGetActualModelsSectionW, 7331 SetupDiGetActualSectionToInstallA, 7343 SetupDiGetActualSectionToInstallW, 7364 SetupDiGetActualSectionToInstallExA, 7378 SetupDiGetActualSectionToInstallExW.

Over the 10-unit leaf budget, so it refines into a child plan splitting these rows into Atomic leaves of at most 10. Stop condition: the census re-run prints the DeviceInfoSet remaining count reduced by these 20.