# DeviceInfo

Non-owning descriptor of one device node inside a `DeviceInfoList`.

## Contract

- Holds the owning list pointer plus the device index. It carries no native struct of its own; every read
  re-enumerates the list at this index to rebuild the native `SP_DEVINFO_DATA`, then extracts the field. The
  descriptor therefore always reflects the current state of the list and cannot hold stale data.
- A default-constructed `DeviceInfo` has a null list and is null (`IsNull`).
- **Implemented reads:** `ClassGuid()`, `InstanceId()`, `Description()`, the registry-property and
  device-property getters (`GetRegistryProperty`, `GetProperty`, `GetPropertyKeys`, `GetCustomProperty`) and
  their setters (`SetRegistryProperty`, `SetProperty`). `Description()` reads the `DEVPKEY_Device_DeviceDesc`
  property and folds an absent or non-string read to empty. Wide-string and buffer reads use the two-pass
  probe-then-allocate pattern; absent properties fold to `RegNone` / empty rather than throwing.
- **Install params:** `GetInstallParams()` and `SetInstallParams(...)` re-enumerate the device, then read or
  write the native `SP_DEVINSTALL_PARAMS_W` (Flags, FlagsEx, the handle fields, DriverPath). The native
  `HWND`/callback/queue handles cross the boundary as the mirror's `void*` fields (portable typing of those
  handles is deferred - review 3.9); a failed read folds to a zeroed params value, a failed set returns false.
- Property encoding crosses the boundary by `reinterpret_cast` between `qor::GUID` and the SDK `GUID` (field
  for field identical layout), and DEVPROPTYPE values are mapped to `RegPropertyType` before decoding because
  the two numbering schemes differ.
- The `ExpectedBufferLengthHandler` (declared in `bufferlengthhandler.h`, defined here) swallows the
  recoverable outcomes - insufficient buffer, absent property/key - so the sizing probe populates the required
  size; a genuine failure still propagates.

## Assumptions

- The descriptor is valid only while its owning list lives and the device still exists at the recorded index.
- Mutating setters surface genuine failures through the api_layer; no issue handler is pushed for them.

## Related

- `deviceinfolist.h` - the owning list and the actor for the list-side verbs.
- `types.h` - `RegProperty`.