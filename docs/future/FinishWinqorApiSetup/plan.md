---
Type: Plan
Title: "Finish winqor_api_setup"
Parent:
Level: 0
Cursor: 6
Items:
  - Title: Confirm the scope with the user
    Status: Atomic
    Content:
  - Title: Wrap the device info set family
    Status: Refined
    Content: ./WrapDeviceInfoSetFamily/plan.md
  - Title: Wrap the queue and install families
    Status: Refined
    Content: ./WrapQueueInstallFamilies/plan.md
  - Title: Wrap the source, dialog and directory families
    Status: Refined
    Content: ./WrapSourceDialogFamilies/plan.md
  - Title: Wrap the space and log families
    Status: Refined
    Content: ./WrapSpaceLogFamilies/plan.md
  - Title: Integrate the build and verify the exports
    Status: Atomic
    Content:
---

## Goal

Complete the winqor_api_setup library by wrapping the 246 in-scope setupapi.h declarations the census shows unwrapped (254 minus the 8 deprecated excluded in ## Decisions), in the same stateless, verbatim-signature style as the 80 already wrapped.

## Resume

Cursor 6 - PLAN COMPLETE: all six items closed. Item 6 "Integrate the build and verify the exports" closed 7 Dec 2026 (all six units executed: the eleven new sources wired into setup/CMakeLists.txt - apilog, backuprestore, diskspace, errdialogs, filelog, filequeue, infsection, infsource, infutils, oemcabinet, sourcelist - cmake re-configured, winqor_api_setup built exit 0 with zero error/warning/LNK lines (tmp/_tmp_setup_item6_build.log, 18 objects, 1,784,320-byte DLL); dumpbin /exports measured 328 names = 312 SetupApi members + 16 non-SetupApi symbols (tmp/_tmp_setup_item6_exports.log) - the census-driven 330 minus exactly the two header-inline variadic template members (SetupWriteTextLog, SetupWriteTextLogError) that are uninstantiated and emit no export symbol, the wsprintfT precedent, spot-checked; purpose.md updated - surface 314 entry points, seventeen-file table plus the two setup.h inline variadic members, scope paragraph rewritten to the full census surface with the 8 deferred rows named, A/W-strategy paragraph superseded by the separate-member batch decision - and a 7 Dec 2026 Verification section appended; entry appended to docs/agent/verification.md; final census.ps1 re-run prints units=8, declared = 334 - wrapped 326 + remaining 8 + uncatalogued 0 - the 8 remaining are the deferred rows only (DeviceInfoSet 4, InfSectionInstall 2, InfUtilities 2), closing the every-census-row-owned loop). Items 1-5 closed as recorded below. Item 1 closed first (scope answer recorded in ## Decisions, 6 Dec 2026); item 2 "Wrap the device info set family" is fully executed and closed 7 Dec 2026 (all seven Level 2 children executed; census DeviceInfoSet 106 -> 4 - the deferred deprecated rows only; total remaining 152, wrapped 182, zero uncatalogued; build green; 186 export names); its subtree was refined into: ./WrapDeviceInfoSetFamily/plan.md (Level 1) holds seven sub-family groups, each refined into a Level 2 terminal child of Atomic leaves - DeviceInfoListSelectedDrv (11 rows), WrapClassInfoClassGUID (11), WrapClassInstallerDeviceInstall (12 + 1 deferred), WrapClassInstallRegKeys (15), WrapPropertyGroup (18 + 2 deferred), HwProfileIconImageList (15 + 1 deferred), InstallParamsOemActualSections (20, refined 6 Dec 2026) - covering all 102 in-scope DeviceInfoSet rows plus the 4 deferred deprecated rows; item 3 "Wrap the queue and install families" is fully executed and closed 7 Dec 2026 (all seven leaves; census FileQueue 34 -> 0, FileInstall 4 -> 0, OemInf 5 -> 0, CabinetReboot 3 -> 0, InfSectionInstall 10 -> 2 - the deferred InstallHinfSectionA/W rows only; total remaining 98, wrapped 236, zero uncatalogued; build green after a cmake reconfigure - the first pass compiled nothing new; 240 export names, 186 + 54; the three new sources' build wiring stays item 6), its subtree terminal: ./WrapQueueInstallFamilies/plan.md (Level 1, refined 6 Dec 2026) holds seven Atomic leaves - queue lifecycle and platform (9), queue copy (8), queue delete and rename (8), queue commit/scan/callbacks (9), INF section install (8 + 2 deferred), file install (4), OEM INF/cabinet/reboot (8) - covering all 54 in-scope queue/install rows plus the 2 deferred InstallHinfSectionA/W rows, landing in three new sources (filequeue.cpp, infsection.cpp, oemcabinet.cpp) whose build wiring stays item 6; item 4 "Wrap the source, dialog and directory families" is fully executed and closed 7 Dec 2026 (all seven leaves; census InfSourceFiles 12 -> 0, SourceList 13 -> 0, ErrorDialogs 8 -> 0, DirectoryAndSourceInfo 6 -> 0, InfUtilities 6 -> 2 - the deferred SetupConfigureWmiFromInfSectionA/W rows only; total remaining 55, wrapped 279, zero uncatalogued; build green after a cmake reconfigure; 229 export names in the item-4-only pass, 186 + 43, the item 3 sources verified in their own batch at 240; the four new sources' build wiring stays item 6; SDK signatures matched the plan's binding notes exactly, no discrepancies), its subtree terminal: ./WrapSourceDialogFamilies/plan.md (Level 1, refined 6 Dec 2026) holds seven Atomic leaves - compression info and decompress-or-copy (6), source file location/size/target (6), source list set/cancel/add/remove (7), source list query/free/prompt (6), error dialogs (8), directory ids and source info (6), INF section enumeration and verification (4 + 2 deferred) - covering all 43 in-scope source/dialog/directory rows plus the 2 deferred SetupConfigureWmiFromInfSectionA/W rows, landing in four new sources (infsource.cpp, sourcelist.cpp, errdialogs.cpp, infutils.cpp) whose build wiring stays item 6; item 5 "Wrap the space and log families" is fully executed and closed 7 Dec 2026 (all six leaves; census DiskSpace 23 -> 0, FileLog 9 -> 0, ApiLog 9 -> 0, BackupRestore 4 -> 0, NonInteractive 2 -> 0; total remaining 8 - the deferred rows only - wrapped 326, zero uncatalogued; build green after a cmake reconfigure; the item-5 pass exports 231 names, 186 + 45, because the two header-inline variadic members are uninstantiated and emit no export symbol per D20 - measured, the built winqor_api_user.dll likewise does not export wsprintfT - this is the 330-or-328 variadic difference item 6 records; the four new sources' build wiring stays item 6), its subtree terminal: ./WrapSpaceLogFamilies/plan.md (Level 1, refined 6 Dec 2026) holds six Atomic leaves - disk space lifecycle and queries (9), disk space adjust and add (8), disk space remove (6), file log (9), API log and thread text log (9), backup and non-interactive (6) - covering all 47 in-scope space/log rows, landing in four new sources (diskspace.cpp, filelog.cpp, apilog.cpp, backuprestore.cpp). The tree is terminal - every item is Refined or Atomic, and every leaf of every child plan is Atomic - so no planning step remains; items 1-5 are closed and item 6 has since closed too, so the plan is fully executed - nothing remains to run; the census prints 8 remaining (the deferred rows only) and the DLL exports 328 names with the variadic difference explained. Item 6 was reviewed and tightened 7 Dec 2026 (user answers recorded in ## Decisions): measure-and-record export count (330 or 328, the variadic difference explained), eleven new sources enumerated in the item body, final census re-run (remaining = 8) and widened purpose.md step added; item 1 confirmed genuinely atomic and closed. See ## Handoff.

## Context

- The library lives at `src/platform/os/windows/api_layer/setup`, built as `winqor_api_setup.dll`; its `purpose.md` records the policy: one stateless wrapper per entry point, SDK parameter types verbatim, no argument rewriting, no QOR-side semantics.
- Bindings resolve at call time through `qor_pp_useswinapi` / `qor_pp_useswinapiAW(setupapi, Name)` (GetModuleHandle + GetProcAddress): no import library, no SETUPAPI.DLL import; every call site runs under `Win32ErrorHandler` (winqor_api_kernel); a null pointer raises "Missing library function." before the call.
- The 80 wrapped declarations (68 `setup.h` members) fix the house pattern: `CheckReturn<BOOL, BoolCheck>`, `CheckNonZero` for handle-shaped returns, `TCheckFailureValue` for sentinel returns, caller-allocated buffers, A/W pairs wrapped separately except where the SDK offers a stem macro export (AW-bound, D13).
- The census (`./census.md`, regenerated by `./census.ps1`) is the authority: 254 remaining declarations over 16 categories, every line stamped with its `setupapi.h` line number. Every wrapper this tree writes must trace to exactly one census line, and every census line must be owned by exactly one leaf.
- Known residual carried by the setup `purpose.md`: the nine AW-bound INF parsing members bind the `*W` export while declaring `PCSTR`/`PSTR` parameters (D13/D21 precedent). New AW-bound wrappers inherit the same recorded shape rather than inventing a conditional typedef.
- New `.cpp` sources need a `// doc: docs/src/platform/os/windows/api_layer/setup/<name>.md` line (the doc may not exist yet) and an entry in `setup/CMakeLists.txt`.

## Decisions

- A/W binding spelling follows `docs/agent/decisions/D13.md`; the build is x64-only per `docs/agent/decisions/D17.md`.
- `returncheck.h` gains a check type only when no existing check binds (precedent: the INF parsing batch in the setup `purpose.md`); the last two batches needed none.
- Scope (6 Dec 2026, user answer to item 1): wrap **all 254 census declarations minus the 8 deprecated/legacy ones = 246 in scope**. Excluded, and to be marked `Deferred` in whichever child plan owns their census rows, never sliced into a leaf: `InstallHinfSectionA/W` (InfSectionInstall), `SetupDiDrawMiniIcon`, `SetupDiGetWizardPage`, `SetupDiGetClassDevPropertySheetsA/W` (DeviceInfoSet), `SetupConfigureWmiFromInfSectionA/W` (InfUtilities). The wide-only property API stays in scope. Cut arithmetic: 102 (DeviceInfoSet) + 54 (queue/install) + 43 (source/dialog/directory) + 47 (space/log) = 246 in scope, + 8 excluded = 254 = census claimed.
- Item 6 export check (7 Dec 2026, plan review, user answer): the expected `dumpbin /exports` count is **measure-and-record**, not pinned - 84 existing + 246 new = 330, or 328 if the two header-inline variadic template members (`SetupWriteTextLog`, `SetupWriteTextLogError`, `WrapSpaceLogFamilies` D20) are not exported; the measured number and the explained difference go into `purpose.md` and `docs/agent/verification.md`. The same review tightened item 6: the eleven new sources are enumerated in its body, a final `census.ps1` re-run (remaining = 8 deferred rows) joined the stop condition, and the purpose.md step widened to the stale scope and A/W-strategy paragraphs.

## Confirm the scope with the user

The census lists 254 remaining declarations over 16 categories (`./census.md`). Ask the user which categories this effort wraps and which it leaves out. Candidates to raise for exclusion: the deprecated or legacy families - `InstallHinfSectionA/W`, `SetupDiDrawMiniIcon`, `SetupDiGetWizardPage`, `SetupDiGetClassDevPropertySheetsA/W`, `SetupConfigureWmiFromInfSectionA/W` - and whether the wide-only property API (`SetupDiGet/SetDevicePropertyW`, `SetupDiGet/SetDeviceInterfacePropertyW`, `SetupDiGet/SetClassProperty(Ex)W`, `SetupDiGetClassPropertyKeys(Ex)W`) is in or out. Single question, no refinement. Stop condition: the answer is written into ## Decisions with each census category marked in or out, and Cursor advances past this item.

## Wrap the device info set family

The 106 remaining `SetupDi*` declarations, census category DeviceInfoSet, of which 102 are in scope (excluded per the scope decision: `SetupDiDrawMiniIcon`, `SetupDiGetWizardPage`, `SetupDiGetClassDevPropertySheetsA/W`): registry key access (class/dev/interface reg keys), the wide-only property API, install params (device/class/driver), class installer and device install/remove/restart/change-state, icons and class image lists, hardware profiles, selected device/driver, actual sections, INF section enumeration and verification. Over the 10-unit leaf budget, so it refines into a child plan (candidate slug `WrapDeviceInfoSetFamily`) cut by sub-family, each leaf enumerated by census line and within the budget, following the house pattern and D13.

## Wrap the queue and install families

Census categories FileQueue (34), InfSectionInstall (10), FileInstall (4), OemInf (5), CabinetReboot (3) - 56 declarations, of which 54 are in scope (excluded per the scope decision: `InstallHinfSectionA/W`): file queue lifecycle (open, Queue* copy/delete/rename, commit, scan, default queue callbacks), INF-section-driven installs (from-inf-section, files, services), `SetupInstallFile(Ex)`, OEM INF copy/uninstall, cabinet iteration, reboot prompt. Over budget, refines into a child plan (candidate slug `WrapQueueAndInstallFamilies`).

## Wrap the source, dialog and directory families

Census categories InfSourceFiles (12), SourceList (13), ErrorDialogs (8), DirectoryAndSourceInfo (6), InfUtilities (6) - 45 declarations, of which 43 are in scope (excluded per the scope decision: `SetupConfigureWmiFromInfSectionA/W`): compression info, decompress-or-copy, source file location/size/target path, the source list set/add/remove/query/free and `SetupPromptForDisk`, the four error dialogs (copy/rename/delete/backup), directory ids and source info, INF section enumeration, INF verification. Over budget, refines into a child plan (candidate slug `WrapSourceDialogDirectoryFamilies`).

## Wrap the space and log families

Census categories DiskSpace (23), FileLog (9), ApiLog (9), BackupRestore (4), NonInteractive (2) - 47 declarations: disk space list lifecycle and queries, file log init/log/query/remove, API log open/close/error and the thread text log, backup information and restore queue, non-interactive mode. Over budget, refines into a child plan (candidate slug `WrapSpaceAndLogFamilies`).

## Integrate the build and verify the exports

One action over six enumerated units: (1) add every new `.cpp` under `src/platform/os/windows/api_layer/setup/` to its `CMakeLists.txt` - the eleven sources the child plans record, no others: `filequeue.cpp`, `infsection.cpp`, `oemcabinet.cpp` (WrapQueueInstallFamilies), `infsource.cpp`, `sourcelist.cpp`, `errdialogs.cpp`, `infutils.cpp` (WrapSourceDialogFamilies), `diskspace.cpp`, `filelog.cpp`, `apilog.cpp`, `backuprestore.cpp` (WrapSpaceLogFamilies) - each source carrying its `// doc:` line, which its creating leaf already wrote; (2) re-configure cmake and build `winqor_api_setup`; (3) `dumpbin /exports` the DLL, record the actual name count, and verify it against the census-driven total: 84 existing exports (68 `SetupApi` members plus 16 non-`SetupApi` symbols, `purpose.md` Verification) plus the 246 new wrappers = 330, or 328 if the two header-inline variadic template members (`SetupWriteTextLog`, `SetupWriteTextLogError`, declared and defined in `setup.h` per `WrapSpaceLogFamilies` D20, uninstantiated in the DLL - the `wsprintfT` precedent) are not exported; the measured number is recorded with the difference explained, never guessed in advance (7 Dec 2026 user decision); (4) update the setup `purpose.md`: the surface table and file/count table, plus the two paragraphs this effort makes stale - the scope paragraph ("the other Setup API categories ... remain out of scope") and the A/W strategy decision paragraph; (5) append the verified entry to `docs/agent/verification.md`; (6) re-run `./census.ps1` and confirm the remaining count prints 8 - the deferred rows only - closing the every-census-row-owned loop. Inputs are verified by items 2-5 having closed (their stop conditions printed). Stop condition: the build log prints zero `error`/`warning`/`LNK` lines; the `dumpbin /exports` name count is recorded and equals 330 or 328 with the variadic-member difference explained; and the census re-run prints 8 remaining.

## Handoff

COMPLETE (7 Dec 2026): every item of this tree is closed - items 1-5 (the four family batches and the scope
confirmation) and item 6 (build integration and export verification). The census prints 8 remaining (the
deferred deprecated rows only), zero uncatalogued; `winqor_api_setup.dll` builds clean and exports 328 names
(330 census-driven minus the two uninstantiated header-inline variadic members). Verified in
`docs/agent/verification.md` (2026-12-07 entry) and the setup `purpose.md`. Nothing remains to execute; the
tree can be archived like the completed plans under `docs/archive/`.
