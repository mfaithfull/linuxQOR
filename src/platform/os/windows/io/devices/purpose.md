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

## Compile definition

`QOR_WINDOWSDEVICES` - the module interface define for `qor_pp_module_interface`.

## Link dependencies

- `qor_module`, `qor_error` - QOR core
- `winqor_common` - `PrimitiveHandle` (`handle.h`)
- `winqor_api_registry` - `RegistryApi::RegCloseKey` (the close-only advapi32 wrapper, D148)

Later phases add `winqor_api_setup` (phase 2), `winqor_gui` (phase 7, owner-window parameters per D149).