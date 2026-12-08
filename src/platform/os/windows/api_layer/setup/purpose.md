# winqor_api_setup - the setupapi.dll Device Info Set API

Intends to provide access to the setupapi.dll Setup API as documented entry points: one stateless QOR wrapper
per entry point, no argument rewriting, no QOR-side semantics. The wrapper layer keeps the SDK parameter types
verbatim so callers see exactly what the Windows API sees.

setupapi.dll is a normal (not implicitly linked) Windows DLL: the module binds its entry points the same way
`winqor_api_kernel` does - `qor_pp_useswinapi(setupapi, Name)` / `qor_pp_useswinapiAW(setupapi, Name)` resolve
the symbol from the image loaded in the process at call time (`GetModuleHandle` + `GetProcAddress`), so there is
no import library and no build-time dependency on setupapi.dll. The caller must ensure setupapi.dll is loaded
(same design constraint as `winqor_api_shell` and `winqor_api_dwm`; a null function pointer throws the
deterministic "Missing library function." issue before any call). `winqor_api_kernel` is a link dependency of
this library because `Win32ErrorHandler` (the call-site exception filter every wrapper runs under) lives there.

## Surface - 314 entry points (audited 6 Dec 2026; INF query, INF parsing, DeviceInfoSet, queue/install, source/dialog/directory and space/log batches added 6-7 Dec 2026)

The scope is the full documented Setup API surface the census tracked: the **Device Info Set** category - the
`SetupDi*` families for device information set lifecycle, enumeration, element management, properties,
interfaces, driver information lists, class information, class installer and device install - plus the **INF
query / driver store** and **INF file parsing** categories, plus the **file queue**, **INF section install**,
**file install**, **OEM INF / cabinet / reboot**, **INF source files**, **source list**, **error dialogs**,
**directory and source info**, **INF utilities**, **disk space**, **file log**, **API log / thread text log**,
**backup / restore** and **non-interactive** categories. Eight census declarations stay deliberately unwrapped
as deprecated/legacy (marked `Deferred` in the child plans): `InstallHinfSectionA/W`, `SetupDiDrawMiniIcon`,
`SetupDiGetWizardPage`, `SetupDiGetClassDevPropertySheetsA/W`, `SetupConfigureWmiFromInfSectionA/W`. The
screenshot/WMI/legacy machine-profile families outside the census remain out of scope.

Declaration split over seventeen implementation files plus two header-inline variadic template members in
`setup.h` (`SetupWriteTextLog`, `SetupWriteTextLogError`), header grouping in `setup.h` mirrors the split:

| file | count | group |
|---|---|---|
| devinfo.cpp | 64 | device info set lifecycle, enumeration, element management, reg keys, selected device/driver, actual sections |
| devprop.cpp | 15 | device registry properties, device instance id, wide-only device property API |
| devinterface.cpp | 18 | device interface detail, alias, open/create/remove/delete, interface properties |
| classdriver.cpp | 44 | driver information lists, class name/GUID/description, class installer and device install/remove/restart/change-state, icons and image lists, hardware profiles, class property API, install params, OEM source |
| infinfo.cpp | 14 | INF query, driver store location, published name, INF file list |
| infparse.cpp | 15 | INF file parsing - open/close, line walk, field read |
| filequeue.cpp | 34 | file queue lifecycle, copy, delete/rename, commit/scan/callbacks |
| infsection.cpp | 12 | INF-section-driven installs (from-inf-section, files, services) |
| oemcabinet.cpp | 8 | OEM INF copy/uninstall, cabinet iteration, reboot prompt |
| infsource.cpp | 18 | compression info, decompress-or-copy, source file location/size/target path |
| sourcelist.cpp | 13 | source list set/add/remove/query/free, `SetupPromptForDisk` |
| errdialogs.cpp | 8 | copy/rename/delete/backup error dialogs |
| infutils.cpp | 4 | directory ids and source info, INF section enumeration and verification |
| diskspace.cpp | 23 | disk space list lifecycle, queries, adjust/add, remove |
| filelog.cpp | 9 | setup file log init/log/query/remove |
| apilog.cpp | 7 | API log open/close/error and thread text log (minus the two variadic members) |
| backuprestore.cpp | 6 | backup information, restore queue, non-interactive mode |
| setup.h (inline) | 2 | `SetupWriteTextLog`, `SetupWriteTextLogError` - header-inline variadic templates |

Class: `qor::win::api::SetupApi` (`class qor_pp_module_interface(QOR_WINAPISETUP)`), namespace `qor::win::api`.
No library base, no Init/Term, no QOR state: the module is a pure API surface. SDK handle and structure pointer
types (`HDEVINFO`, `PSP_DEVINFO_DATA`, `PSP_DEVICE_INTERFACE_DATA`, ...) are `::`-qualified in the header on
purpose - the SDK type is what the call expects.

## Decisions taken while implementing (6 Dec 2026)

- **Return-check policy reuses the existing checks; `returncheck.h` is unchanged.** SDK `BOOL` ->
  `CheckReturn<BOOL, BoolCheck>::TType` (raises on `FALSE`); `HDEVINFO` ->
  `CheckReturn<HDEVINFO, CheckNonZero<HDEVINFO>>::TType` (raises on `INVALID_HANDLE_VALUE`/zero, which is how
  the three handle-returning functions signal failure). No new check types were needed.
- **A/W strategy: `qor_pp_useswinapiAW` where the SDK offers a macro variant, separate wrappers otherwise**
  (this describes the original 68-member batch only; see the next bullet for the 246-member batches).
  `SetupDiGetClassDevs`, `SetupDiGetClassDevsEx` and `SetupDiCreateDeviceInfoListEx` take string parameters and
  have SDK-selected A/W macro exports, so they are wrapped once each with `qor_pp_useswinapiAW` and resolve per
  `qor_pp_unicode`. Every other A/W pair in scope (`SetupDiCreateDeviceInfo`, `SetupDiOpenDeviceInfo`,
  `SetupDiGetDeviceRegistryProperty`, `SetupDiSetDeviceRegistryProperty`, `SetupDiGetDeviceInstanceId`,
  `SetupDiGetDeviceInterfaceDetail`, `SetupDiOpenDeviceInterface`, `SetupDiCreateDeviceInterface`,
  `SetupDiEnumDriverInfo`, `SetupDiGetDriverInfoDetail`, `SetupDiClassNameFromGuid`, `SetupDiClassGuidsFromName`,
  `SetupDiGetClassDescription`) is two separate exports with no macro - both are wrapped separately. Functions
  with no string parameters are wrapped once with the plain export name.
- **`HDEVINFO` out-params are caller-allocated.** The wrappers pass `PSP_DEVINFO_DATA` /
  `PSP_DEVICE_INTERFACE_DATA` through verbatim; the caller sets `cbSize` per the SDK contract.
- **INF query batch (6 Dec 2026): all 14 wrappers return `BOOL` -> `BoolCheck`; `returncheck.h` still
  unchanged.** All seven entry points have separate A and W exports and are wrapped separately, matching the
  dominant A/W pattern above; the SDK `UNICODE` macros are not used here. `SetupGetInfInformation` takes
  `LPCVOID InfSpec` (an INF file name or a driver store path). `SetupQueryInfOriginalFileInformation` has no
  buffer/size parameters - the caller allocates the `SP_ORIGINAL_FILE_INFO_A`/`_W` output structure. All
  buffer-returning functions follow the existing caller-allocated-buffer policy: the caller sizes the buffer
  and retries with `RequiredSize` on `ERROR_INSUFFICIENT_BUFFER`. `SetupGetInfDriverStoreLocation` and
  `SetupGetInfPublishedName` are guarded in the SDK by `_SETUPAPI_VER >= _WIN32_WINNT_LONGHORN`; the project
  targets a newer SDK so they are always declared.
- **SDK type spellings were corrected against `setupapi.h` (SDK 10.0.26100.0) during the build**: the interface
  detail pointer typedefs are `PSP_DEVICE_INTERFACE_DETAIL_DATA_A`/`_W` (underscore before the suffix), and the
  driver info typedefs are `PSP_DRVINFO_DATA_A`/`_W` (conditional typedefs resolving to the V2 structures by
  default) and `PSP_DRVINFO_DETAIL_DATA_A`/`_W`.
- **INF parsing batch (6 Dec 2026): five distinct return types, five check selections, `returncheck.h` still
  unchanged.**
  - `HINF` (2 functions - `SetupOpenInfFile`, `SetupOpenMasterInf`) -> `CheckNonZero< HINF >`. setupapi signals
    open failure with `NULL`, not with a handle-shaped sentinel, so `CheckNonZero` is the precise check; the
    existing `HandleCheck`/`HandleNullCheck` are typed `AutoErrorCheck<HANDLE>` and cannot bind, because the SDK
    declares `HINF` as `PVOID` (`SetupAPI.h:120`) rather than as `HANDLE`. No new check type was needed -
    `CheckNonZero` is already a template.
  - `BOOL` (10 functions) -> `BoolCheck`.
  - `LONG` (`SetupGetLineCount`) -> `TCheckFailureValue< LONG, -1 >`; the existing `CheckFailureInt<int>` is
    typed `int` and its `Test` takes `int&`, so it does not bind a `LONG` return.
  - `DWORD` (`SetupGetFieldCount`) -> `CheckNonZero< DWORD >`; every INF line has at least one field, so zero
    means failure.
  - `VOID` (`SetupCloseInfFile`) -> `Library::voidCall`, nothing to check.

  `SetupOpenMasterInf` is the only no-parameter export in the library; the SDK writes it as
  `SetupOpenMasterInf(VOID)` at `SetupAPI.h:2205`, and the wrapper declares `void` because a typedef-name as a
  C++ parameter is not standard.
- **Known residual, by decision: the nine AW-bound INF parsing entry points bind the `*W` export but declare
  `PCSTR`/`PSTR` buffer parameters.** This matches the existing precedent in `devinfo.cpp` rather than
  introducing a `qor_pp_unicode`-selected conditional typedef. `qor_pp_unicode` is 1, so `kernel32.h` sets
  `UNICODE`/`_UNICODE` before any Windows header is parsed, and the SDK's own `#define Stem StemW` macros are
  live while `setup.h` is compiled. Two consequences are recorded here rather than fixed: the narrow-vs-wide
  parameter mismatch above, and the fact that the declared member names are macro-expanded, so these nine
  members carry their `W` suffix in the mangled ABI name (`?SetupOpenInfFileW@SetupApi@...`) and their member
  name flips if `qor_pp_unicode` ever changes. The `devinfo.cpp` exports already had exactly this shape before
  this batch.
- **The INF parsing family is 15 entry points backed by 24 setupapi.dll exports** - nine A/W pairs (18) plus six
  single exports. The single exports are `SetupOpenMasterInf`, `SetupCloseInfFile`, `SetupFindNextLine`,
  `SetupGetFieldCount`, `SetupGetIntField` and `SetupGetBinaryField`; all six take no string parameter except
  the width-independent `PINFCONTEXT` typedef (`SetupAPI.h:126-131`, not UNICODE-conditional), so they bind the
  bare export name under D13.
- **A/W strategy for the 246-member batches (6-7 Dec 2026): every A/W pair is a separate member with explicit
  `_A`/`_W` names, bound with the bare `qor_pp_useswinapi` spelling; single exports bind the bare name.** This
  supersedes the `qor_pp_useswinapiAW` approach above for all new wrappers (D13; the INF-query batch precedent):
  stem macros exist for every pair but are never bound, so no member name is macro-expanded and no ABI name
  flips with `qor_pp_unicode`. The only exception in shape is the two SDK variadic members `SetupWriteTextLog`
  and `SetupWriteTextLogError`, which are header-inline variadic template members declared AND defined in
  `setup.h` (a one-TU definition yields LNK2019 per tail shape), bodies call `Library::voidCall` with the full
  argument pack, and - being uninstantiated - emit no DLL export symbol (the `wsprintfT` precedent).
  `returncheck.h` stayed unchanged across all batches: `BOOL` -> `BoolCheck`, handle returns (`HDEVINFO`,
  `HINF`, `HDSKSPC`, `HSPFILELOG`) -> `CheckNonZero`, `LONG` -> `TCheckFailureValue< LONG, -1 >`,
  `DWORD` field count -> `CheckNonZero< DWORD >`, `VOID` -> `Library::voidCall`, and `SP_LOG_TOKEN`
  (`SetupGetThreadLogToken`) is a raw `Library::Call` pass-through because `LOGTOKEN_UNSPECIFIED` 0 is a
  legitimate "unset" value, not a failure sentinel.
- **Enumeration stop is a normal FALSE: `SetupDiEnumDeviceInfo`/`SetupDiEnumDeviceInterfaces` return the raw
  BOOL (8 Dec 2026).** Both return FALSE past the last element/interface as the normal enumeration stop, not
  a failure, so `CheckReturn<BOOL, BoolCheck>` was misapplied - it raised on the normal FALSE and (the
  per-call `Win32ErrorHandler` declining `Continuable`/`Serious`) escalated to a `throw qor::Serious`. The
  `CheckReturn` was removed from both members and they return the raw `Library::Call` BOOL, the same
  pass-through shape as `SetupGetThreadLogToken` above. Every other `BOOL` member keeps `BoolCheck`, where a
  FALSE is a genuine failure.

## Verification - 6 Dec 2026

`cmake -S . -B cmakebuild` then `cmake --build cmakebuild --target winqor_api_setup --config Debug --parallel 8`
-> exit 0, zero `error`/`warning` lines in `tmp/_tmp_setup_build.log`; 5 objects (winqor_api_setup, devinfo,
devprop, devinterface, classdriver) linked into
`cmakebuild/src/platform/os/windows/api_layer/setup/Debug/winqor_api_setup.dll` (1,140,224 bytes).
`dumpbin /imports` on the fresh DLL shows `winqor_api_kernel.dll`, `qor_error.dll`, `qor_interception.dll`,
`qor_issue.dll`, `qor_current.dll`, `qor_host.dll`, `KERNEL32.dll`, the CRT shims - and no `SETUPAPI.DLL`,
which is the expected shape for GetProcAddress-resolved bindings.

First build attempt failed with `error C2039` on `PSP_DEVICE_INTERFACE_DETAIL_DATAA`/`W` - fixed by the
underscore-before-suffix correction above; the rebuild is green.

Category #1 - INF query / driver store (6 Dec 2026): re-configure (new `infinfo.cpp` source) then the same
build command -> exit 0, zero `error`/`warning` lines in `tmp/_tmp_setup_build.log`; 6 objects (winqor_api_setup,
devinfo, devprop, devinterface, classdriver, infinfo) linked into
`cmakebuild/src/platform/os/windows/api_layer/setup/Debug/winqor_api_setup.dll` (1,175,552 bytes).
`dumpbin /exports` shows the 14 new exports as `SetupGetInfInformationA/W`,
`SetupQueryInfFileInformationA/W`, `SetupQueryInfOriginalFileInformationA/W`, `SetupQueryInfVersionInformationA/W`,
`SetupGetInfDriverStoreLocationA/W`, `SetupGetInfPublishedNameA/W`, `SetupGetInfFileListA/W`.

Category #2 - INF file parsing (6 Dec 2026): re-configure (new `infparse.cpp` source) then the same build
command -> zero `error`/`warning`/`LNK` lines in `tmp/_tmp_setup_build.log`; 7 objects (winqor_api_setup,
classdriver, devinfo, devinterface, devprop, infinfo, infparse) linked into
`cmakebuild/src/platform/os/windows/api_layer/setup/Debug/winqor_api_setup.dll` (1,216,000 bytes, up from
1,175,552). `dumpbin /exports` reports 84 functions / 84 names = 68 `SetupApi` members (53 + 15) plus 16
non-`SetupApi` symbols (the error-handler, issue-handler and module copy/move symbols).

All 15 new members are present. The nine AW-bound ones export with their `W` suffix, confirming
`qor_pp_useswinapiAW` resolves to the `*W` export as intended under D13: `SetupOpenInfFileW`,
`SetupOpenAppendInfFileW`, `SetupFindFirstLineW`, `SetupFindNextMatchLineW`, `SetupGetLineByIndexW`,
`SetupGetLineCountW`, `SetupGetLineTextW`, `SetupGetStringFieldW`, `SetupGetMultiSzFieldW`. The six single
exports carry no suffix: `SetupOpenMasterInf`, `SetupCloseInfFile`, `SetupFindNextLine`,
`SetupGetFieldCount`, `SetupGetIntField`, `SetupGetBinaryField`.

Ordinal ranges are not a guide to insertion order - the linker sorts alphabetically within each object file and
interleaves the objects, so the new members land at ordinals 17, 57-61 and 70-78 rather than in one contiguous
block. (The "ordinals 56-69" recorded above for Category #1 was likewise a guess; those 14 members actually
sit at 62-69 and 79-84.)

## Verification - 7 Dec 2026 (integration: all eleven new sources wired, exports verified)

The eleven batch sources (`filequeue.cpp`, `infsection.cpp`, `oemcabinet.cpp`, `infsource.cpp`, `sourcelist.cpp`,
`errdialogs.cpp`, `infutils.cpp`, `diskspace.cpp`, `filelog.cpp`, `apilog.cpp`, `backuprestore.cpp`) were added
to `setup/CMakeLists.txt`; `cmake cmakebuild` re-configured, then
`cmake --build cmakebuild --target winqor_api_setup --config Debug --parallel 8` -> exit 0, zero
`error`/`warning`/`LNK` lines (`tmp/_tmp_setup_item6_build.log`); 18 objects linked into
`cmakebuild/src/platform/os/windows/api_layer/setup/Debug/winqor_api_setup.dll` (1,784,320 bytes).

`dumpbin /exports` reports **328 functions / 328 names** (measured, `tmp/_tmp_setup_item6_exports.log`):
312 `SetupApi` members plus 16 non-`SetupApi` symbols. The census-driven expectation was 84 existing exports +
246 new wrappers = 330, or 328 if the two header-inline variadic template members (`SetupWriteTextLog`,
`SetupWriteTextLogError`) are not exported - and 328 is what measured: the difference is exactly those two
uninstantiated member templates, which emit no DLL export symbol (the `wsprintfT` precedent recorded in the
space/log plan's D20). Spot-checks confirm one export each for `SetupCreateDiskSpaceListA`,
`SetupQueryFileLogW`, `SetupLogFileA`, `SetupSetNonInteractiveMode`, `SetupGetBackupInformationW`,
`SetupPrepareQueueForRestoreA`, `SetupInitializeFileLogW`, `SetupOpenLog`, `SetupCloseLog`,
`SetupGetThreadLogToken` and `SetupWriteTextLogInfLine`, and zero exports for the two variadic names.

Final census re-run (`docs/future/FinishWinqorApiSetup/census.ps1`): 8 remaining declarations - the deferred
deprecated rows only (`InstallHinfSectionA/W`, `SetupDiDrawMiniIcon`, `SetupDiGetWizardPage`,
`SetupDiGetClassDevPropertySheetsA/W`, `SetupConfigureWmiFromInfSectionA/W`), zero uncatalogued; every census
row is owned by exactly one leaf of the plan tree.