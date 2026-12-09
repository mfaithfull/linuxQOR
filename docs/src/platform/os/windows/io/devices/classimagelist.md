# ClassImageList

Singleton facade over the OS-owned `SP_CLASSIMAGELIST_DATA`: the device-class image list.

## Contract

- A singleton via `SingletonInstancer`; `TheClassImageList()` lazily initializes once over
  `SetupDiGetClassImageList`. The image list is OS-owned for the process lifetime, so
  `SetupDiDestroyClassImageList` is never called (D160 section 2).
- The `SP_CLASSIMAGELIST_DATA` state is owned by the singleton but held opaquely behind a `void*` so the SDK
  type never crosses the portable-header boundary. The destructor frees the wrapper struct only, not the image
  list.
- **Queries:** `IndexOf(classGuid)` over `SetupDiGetClassImageIndex` and `BitmapIndex(classGuid)` over
  `SetupDiGetClassBitmapIndex`. Both are compile-verified only - results depend on the OS image-list content and
  the unknown-GUID failure path is not shape-assertable.
- The Ex and Destroy members of the family are owned but not re-exposed (D160 section 2).
- Icon loading (`SetupDiLoadClassIcon`, `SetupDiLoadDeviceIcon`) is not here: those return OS-owned `HICON`s and
  are assigned to `DeviceManager`, which constructs `Icon(h, own=false)` and returns `ref_of<Icon>::type`.

## Assumptions

- The wrapper struct is heap-allocated in the `.cpp`. Note: it currently uses raw `new`/`delete`, which the
  conventions forbid - tracked as a follow-up in `docs/future/winqor_devices_review.md`.
- Single-threaded lazy initialization on first `TheClassImageList()`.

## Related

- `devicemanager.h` - the icon loaders that return `ref_of<Icon>::type`.
- `gdiobjects/icon.h` - the portable `Icon` representation.