# DriverInfo

Non-owning descriptor of one driver candidate or the selected driver of a device.

## Overview

`DriverInfo` is a non-owning descriptor that references a specific driver within a device's driver info list.
It holds the owning `DeviceInfoList` pointer plus the (device, driver) index pair; it carries no native struct
of its own. The native `SP_DRVINFO_DATA_V2_W` is rebuilt by re-enumerating the list at those indices.

## Contract

- **Construction**: takes a reference to the owning `DeviceInfoList`, the device index and the driver index.
- **Nullability**: a default-constructed `DriverInfo` has `m_list == nullptr` and is null (`IsNull`).
- **Accessors**: `DeviceIndex()` and `DriverIndex()` return the stored indices.
- **Install-param surface**: `GetInstallParams()` and `SetInstallParams(...)` re-enumerate the
  device and driver at the recorded indices, then read or write the `SP_DRVINSTALL_PARAMS` (Rank, Flags,
  PrivateData, Reserved). Failed reads fold into a zeroed params value without throwing; a failed set returns
  false.
- **Value accessors**: `Provider()`, `DriverDate()`, `Description()`, `ClassGuid()` and `GetDetail()` are
  implemented (design section 4.2); see the Value accessors section below.
- **Error handling**: the api_layer's `CheckReturn` policy surfaces genuine errors (invalid handles, access
  denied); normal enumeration stops and absent data fold into null/zero values with no issue raised.

## Value accessors

The design section 4.2 value accessors are implemented, all using the re-enumerate-then-extract pattern: a
file-local `EnumDriverInfoDataAt` helper rebuilds the native `SP_DRVINFO_DATA_V2_W` at the descriptor's
(device, driver) index pair, and each accessor extracts its field.

- `Provider()` and `Description()` return the `ProviderName` / `Description` fields as `std::wstring`; a
  failed read folds to empty.
- `ClassGuid()` returns the device's class GUID by re-enumerating the device (not the driver); a failed read
  folds to `qor::null_guid`.
- `GetDetail()` delegates to `DeviceInfoList::GetDriverInfoDetail`, which re-enumerates the (device, driver)
  pair and fills the `DriverInfoDetail` mirror.
- `DriverDate()` returns the driver date as a `std::chrono::system_clock::time_point` (UTC). The native
  `FILETIME` counts 100ns ticks since 1601-01-01 UTC; the conversion subtracts the 11644473600-second offset
  to the system_clock epoch (1970-01-01 UTC) and casts to the clock's period. That is exact integer
  arithmetic, so FILETIME's 100ns precision is preserved. A failed read folds to the default-constructed
  time_point (the epoch).

## Usage Pattern

```cpp
DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr,
    static_cast<DeviceScanFlags>(Present | AllClasses), nullptr);
if (list.DeviceCount() > 0) {
    DeviceInfo device = list.At(0);
    DriverInfo driver = list.EnumDriverInfo(device, NoDriver, 0);
    if (!driver.IsNull()) {
        DriverInstallParams params = driver.GetInstallParams();
    }
}
```

## Implementation Notes

The descriptor pattern (design section 4.2) keeps state in the owning list rather than in the descriptor. This
means:

- The descriptor is lightweight (a pointer and two indices).
- Every accessor re-enumerates to reconstruct the native struct, so reads are linear in the device count.
- The descriptor cannot hold stale data - it always reflects the current state of the list.

`EnumDriverInfo` on `DeviceInfoList` returns a `DriverInfo` positioned at the (device, driver) index pair; if
the enumeration fails (end of list, invalid indices) it returns a null descriptor.

## Thread Safety

Not thread-safe. The descriptor assumes single-threaded access to the owning list.

## Related Types

- `DeviceInfoList` - the owning list that holds the `HDEVINFO` handle.
- `DeviceInfo` - the device descriptor whose driver info list this indexes into.
- `DriverInfoDetail` - the portable mirror of `SP_DRVINFO_DETAIL_DATA_W` in `common/structures.h`.