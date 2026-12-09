# DeviceInfoList

The anchor object of the module: move-only RAII over the native `HDEVINFO`, and the actor for every operation
on the devices, interfaces and driver lists it contains.

## Contract

- Owns an `HDEVINFO` held as `PrimitiveHandle`. Constructed empty (`SetupDiCreateDeviceInfoList`) or for a
  class (`SetupDiCreateDeviceInfoListEx`); `GetClassDevs` returns a set populated by the OS
  (`SetupDiGetClassDevsEx`). The destructor destroys the list via `SetupDiDestroyDeviceInfoList` unless
  `Detach()`ed. Move-only; copy deleted.
- **The list is the actor; descriptors are arguments.** `DeviceInfo`, `DeviceInterface` and `DriverInfo` are
  non-owning descriptors holding the list pointer plus index pairs. Every mutating verb
  (`CreateDevice`, `OpenDevice`, `DeleteDevice`, the driver-list and install verbs, the reg-key verbs) takes a
  descriptor and routes back through the list's own handle. A descriptor cannot outlive operations on a
  destroyed list.
- **Descriptors resolve by re-enumeration.** The list does not cache native structs; each descriptor read
  re-enumerates the list at the descriptor's index to rebuild the native struct. This makes each read linear in
  the device count - a deliberate, documented cost (review 5.2): descriptors stay lightweight and always reflect
  the current state of the list, so a cached struct could never hold stale data.
- **Enumeration stops are clean.** `SetupDiEnumDeviceInfo` / `SetupDiEnumDeviceInterfaces` return FALSE past the
  last element as a normal stop, not an error; the wrappers fold that into a null descriptor or a clean false
  with no issue raised. Genuine failures (invalid handle, access denied) propagate through the api_layer.
- **Owner-window parameters** are nullable `ref_of<Window>::type` and fold to the window's `HWND` or null.
- **Reg-key verbs** (`CreateDevRegKey`, `OpenDevRegKey`, `DeleteDevRegKey`, and the `InfFile`-taking create
  overload) return a `RegKey` close-handle; a null `HKEY` folds into a null `RegKey`.
- `CreateDevice` / `OpenDevice` / `GetSelectedDevice` locate the affected device by enumerating and matching
  `DevInst` and `ClassGuid`; the index is not returned by the SDK.
- **`FindByInstanceId`** reads each candidate's instance id with the two-pass probe-then-allocate pattern, so a
  long instance id is matched rather than silently skipped.
- **RegisterDevice duplicate detection:** the comparison-callback overload
  `RegisterDevice(DeviceInfo&, flags, const std::function<bool(const DeviceInfo&, const DeviceInfo&)>&)`
  bridges the portable comparison to the SDK's `PSP_DETSIG_CMPPROC` through a file-local thunk (design
  section 7.3). Each native element the SDK hands the callback is resolved to a descriptor by the same
  enumerate-and-match `DevInst` + `ClassGuid` used above, and the bool folds to `ERROR_DUPLICATE_FOUND` /
  `NO_ERROR` per the SDK contract. The SDK requires the `FindDups` flag whenever a callback is supplied, so
  flags pass through as given; an empty comparison delegates to the plain registration (null callback).
  Mutating - compile-verified only, never executed (D151).

## Assumptions

- Single-threaded use per list. The descriptors assume exclusive access to the owning list.
- The `winqor_gui` dependency is committed for the owner-window parameters (design section 7.5).
- Mutating verbs are compile-verified rather than executed where the D151 rule forbids running them on the host.

## Related

- `deviceinfo.h`, `deviceinterface.h`, `driverinfo.h` - the descriptors.
- `inffile.h` - borrowed by the `InfFile`-taking reg-key overload.
- `regkey.h` - the close-handle the reg-key verbs return.