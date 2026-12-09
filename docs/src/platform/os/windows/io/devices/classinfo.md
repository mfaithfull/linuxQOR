# ClassInfo

Stateless statics over the device setup-class information families: class names, GUIDs, descriptions,
properties, registry properties and the class reg key.

## Contract

- Constructed from nothing - every member is static and value-level. There is no instance state and no lifecycle.
- **Ex fold (D161 section 1):** the machine-qualified `Ex` variants fold into the base wide-only methods as a
  trailing optional `machineName` parameter. The `Ex` call runs only when `machineName` is non-null and
  non-empty; the SDK Reserved parameters are dropped (passed null).
- **Lookups:** `ClassNameFromGuid`, `ClassGuidsFromName`, `GetClassDescription` fold base/Ex; `GetINFClass`
  returns the `InfClassInfo` value by value; `BuildClassInfoList` returns the GUID vector (live-tested).
- **Property surface:** `GetClassPropertyKeys`, `GetClassProperty`, `SetClassProperty` follow the phase-2
  device-property shapes - getters drop the SDK Flags parameter (passed 0 internally), the setter takes it
  explicitly. DEVPROPTYPE values are mapped to `RegPropertyType` before decoding.
- **Reg key:** `OpenClassRegKey` returns the `RegKey` close-handle RAII; a null `HKEY` folds into a null
  `RegKey`.
- **Registry property:** `GetClassRegistryProperty` / `SetClassRegistryProperty`, machine-qualified in their only
  form.
- The class-install action (`SetupDiInstallClass(Ex)`) is not here - it is an action, assigned to
  `DeviceManager::InstallClass`.

## Assumptions

- Host-dependent readers and the mutating setter are compile-verified only where the host cannot guarantee a
  result (D161 section 6, D151).
- The A/W pairs collapse to wide-only; the `.cpp` selects the `W` export.

## Related

- `types.h` - `InfClassInfo`, `RegProperty`.
- `regkey.h` - the close-handle `OpenClassRegKey` returns.
- `devicemanager.h` - the class-install action.