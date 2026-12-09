# winqor_devices

Module bootstrap translation unit for the Windows device-management portable-interface library.

## Contract

- Establishes the module identity: a file-static `qor::Module` singleton returned by `ThisModule()`, carrying
  the module name and the version string assembled from the `qor_pp_ver_*` compile definitions.
- The translation unit exists so the module has exactly one place that names it and hands out its `Module`
  object; it pulls in the principal public headers (`deviceinfolist.h`, `deviceinfo.h`, `deviceinterface.h`,
  `driverinfo.h`, `types.h`) so the module's core surface is compiled and exported together.
- It holds no device state and performs no Setup API calls. All handle ownership lives in the per-class
  translation units.

## Assumptions

- `QOR_WINDOWSDEVICES` is defined PRIVATE by the owning target, so `qor_pp_module_interface` resolves to the
  export side here and to the import side for every consumer.
- The build-number header is included only under `NDEBUG`, matching the tree's release-build convention.

## Related

- `purpose.md` in the module folder lists the full file table and link dependencies.
- Each class translation unit has its own contract document in this folder.