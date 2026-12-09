# DeviceInterface

Non-owning descriptor of one interface of a device, held inside a `DeviceInfoList`.

## Contract

- Holds the owning list pointer, the (device, interface) index pair and the interface class GUID. It carries no
  native struct; reads re-enumerate the device and then the interface at the recorded indices.
- A default-constructed `DeviceInterface` has a null list and is null.
- **Implemented:** `InterfaceClass()` (returns the stored GUID), `GetDetail()` (two-pass device-interface-detail
  read), the property getters/setters and key enumeration, `Alias()`, `SetDefault()`, `Remove()`, and the reg-key
  verbs `CreateRegKey` (including the `InfFile`-taking overload), `OpenRegKey`, `DeleteRegKey`. The reg-key verbs
  return a `RegKey` close-handle; a null `HKEY` folds into a null `RegKey`.
- `Alias()` returns a descriptor positioned at interface index 0 of the alias class within the same device - the
  SDK fills the alias data but exposes no index, so the descriptor records the alias class GUID and index 0.
- The list-side verbs (`RemoveInterface`, `DeleteInterfaceData`) re-enumerate the descriptor's index pair; this
  header friends `DeviceInfoList` to reach the private indices.

## Assumptions

- The descriptor is valid only while its owning list lives and the interface still exists at the recorded pair.
- Property reads use the two-pass pattern; absent properties fold to `RegNone`.

## Related

- `deviceinfolist.h` - the owning list and the list-side interface verbs.
- `regkey.h` - the close-handle the reg-key verbs return.
- `types.h` - `RegProperty`, `FileQueueProgress`.