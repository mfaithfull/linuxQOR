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

## Surface - 39 entry points (audited 6 Dec 2026)

The scope is the **Device Info Set** category of the documented Setup API - the `SetupDi*` families for device
information set lifecycle, enumeration, element management, properties, interfaces, driver information lists
and class information. The remaining Setup API categories (installation, log, machine profile, queue,
screenshot, WMI, etc.) are explicitly out of scope.

Declaration split over four implementation files, header grouping in `setup.h` mirrors it one-to-one:

| file | count | group |
|---|---|---|
| devinfo.cpp | 12 | device info set lifecycle, enumeration, element management |
| devprop.cpp | 6 | device registry properties and device instance id |
| devinterface.cpp | 9 | device interface detail, alias, open/create/remove/delete |
| classdriver.cpp | 12 | driver information lists and class name/GUID/description |

Class: `qor::win::api::SetupApi` (`class qor_pp_module_interface(QOR_WINAPISETUP)`), namespace `qor::win::api`.
No library base, no Init/Term, no QOR state: the module is a pure API surface. SDK handle and structure pointer
types (`HDEVINFO`, `PSP_DEVINFO_DATA`, `PSP_DEVICE_INTERFACE_DATA`, ...) are `::`-qualified in the header on
purpose - the SDK type is what the call expects.

## Decisions taken while implementing (6 Dec 2026)

- **Return-check policy reuses the existing checks; `returncheck.h` is unchanged.** SDK `BOOL` ->
  `CheckReturn<BOOL, BoolCheck>::TType` (raises on `FALSE`); `HDEVINFO` ->
  `CheckReturn<HDEVINFO, CheckNonZero<HDEVINFO>>::TType` (raises on `INVALID_HANDLE_VALUE`/zero, which is how
  the three handle-returning functions signal failure). No new check types were needed.
- **A/W strategy: `qor_pp_useswinapiAW` where the SDK offers a macro variant, separate wrappers otherwise.**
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
- **SDK type spellings were corrected against `setupapi.h` (SDK 10.0.26100.0) during the build**: the interface
  detail pointer typedefs are `PSP_DEVICE_INTERFACE_DETAIL_DATA_A`/`_W` (underscore before the suffix), and the
  driver info typedefs are `PSP_DRVINFO_DATA_A`/`_W` (conditional typedefs resolving to the V2 structures by
  default) and `PSP_DRVINFO_DETAIL_DATA_A`/`_W`.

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