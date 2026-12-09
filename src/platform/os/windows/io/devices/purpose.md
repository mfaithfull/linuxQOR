# winqor_devices - Windows device management portable-interface objects

Provides portable-interface objects over the Windows Setup API (`setupapi.dll`), per
`docs/future/winqor_devicesDesign.md`. The module wraps all 314 `SetupApi` members across 46 families,
with every leaf closing on a clean build and a green read-only test run.

## Portable-header rule

No system or `winqor_api*` header may appear in any `winqor_devices` header. SDK types never cross the
boundary. The `.cpp` files are the only place where SDK headers and api_layer headers are included. Handles
are held as `qor::platform::win::PrimitiveHandle` (`src/platform/os/windows/common/handles/handle.h`).

## File table (grows each phase)

| file | phase | purpose |
|---|---|---|
| winqor_devices.cpp | 1 | module bootstrap |
| regkey.h / regkey.cpp | 1 | `RegKey` RAII close-handle over `HKEY` |
| types.h | 2 | `RegProperty` and `FileQueueProgress` composite std-library types; `InfClassInfo` added by phase 6 (D161 §2); `FileCompressionInfo` and the `InfInformation` value descriptor added by phase 7 (D162 §3/§4) |
| deviceinfolist.h / deviceinfolist.cpp | 2 | `DeviceInfoList` RAII anchor over `HDEVINFO`, marshalling helpers |
| deviceinfo.h | 2 | `DeviceInfo` non-owning descriptor |
| deviceinterface.h | 2 | `DeviceInterface` non-owning descriptor |
| driverinfo.h | 2 | `DriverInfo` non-owning descriptor |
| infline.h | 3 | `InfLine` value type over `InfContext` |
| inffile.h / inffile.cpp | 3 | `InfFile` RAII anchor over `HINF` |
| filequeue.h / filequeue.cpp | 4 | `FileQueue` RAII anchor over `HSPFILEQ` |
| diskspace.h / diskspace.cpp | 4 | `DiskSpaceList` RAII anchor over `HDSKSPC` |
| filelog.h / filelog.cpp | 5 | `FileLog` singleton over `HSPFILELOG`, hybrid init (D160 §1) |
| classimagelist.h / classimagelist.cpp | 5 | `ClassImageList` singleton facade over the OS-owned `SP_CLASSIMAGELIST_DATA` |
| classinfo.h / classinfo.cpp | 6 | `ClassInfo` stateless statics over the class-information families, Ex fold (D161 §1) |
| sourcelist.h / sourcelist.cpp | 6 | `SourceList` stateless statics over the process-global source list, Query+Free fold (D161 §3) |
| apilog.h / apilog.cpp | 6 | `ApiLog` stateless statics over the process-global API log, `std::format` writers (D161 §4) |
| driverstore.h / driverstore.cpp | 7 | `DriverStore` stateless statics over the INF query and driver-store family; builds the `InfInformation` value descriptor (D162 §3) |
| oemmedia.h / oemmedia.cpp | 7 | `OemMedia` stateless statics over the OEM INF, cabinet, reboot, compression and decompress families (D162 §2/§5) |
| devicemanager.h / devicemanager.cpp | 7 | `DeviceManager` stateless statics over the seven remaining families; the load-bearing `winqor_gui` owner-window parameters (D149) and the `Icon(h, own=false)` loaders (D150/D162 §1) |
| bufferlengthhandler.h | review 5 | `ExpectedBufferLengthHandler` declaration - the module-internal sizing-probe issue handler; the definition lives in `deviceinfo.cpp` |

## Compile definition

`QOR_WINDOWSDEVICES` - the module interface define for `qor_pp_module_interface`.

## Link dependencies

- `qor_module`, `qor_error` - QOR core
- `winqor_common` - `PrimitiveHandle` (`handle.h`)
- `winqor_api_registry` - `RegistryApi::RegCloseKey` (the close-only advapi32 wrapper, D148)
- `winqor_api_setup` - `SetupApi` members (phase 2 onward; every family slice calls them from this target)
- `winqor_gui` - owner-window `hwndParent` parameters (D149); landed by item 4 slice 1, the first slice
  wrapping an `hwndParent` member (`GetClassDevs`), per D154 §2

Later phases keep using `winqor_gui` for the owner-window parameters; phase 7 is where it becomes
load-bearing for the DeviceManager class-install actions.