# DriverInfo

Non-owning descriptor of one driver candidate or the selected driver of a device.

## Overview

`DriverInfo` is a non-owning descriptor that references a specific driver within a device's driver info list. The native `SP_DRVINFO_DATA_V2_W` struct it was returned with is kept by the owning `DeviceInfoList`'s `.cpp`, and this descriptor holds the list pointer plus the (device, driver) index pair needed to reconstruct or re-enumerate the driver data.

## Contract

- **Construction**: Takes a reference to the owning `DeviceInfoList`, the device index, and the driver index.
- **Nullability**: A default-constructed `DriverInfo` has `m_list == nullptr` and is considered null.
- **Accessors**: All accessor methods (`Provider()`, `DriverDate()`, `Description()`, `ClassGuid()`, `GetDetail()`, `GetInstallParams()`, `SetInstallParams()`) require a valid list pointer and valid indices. They re-enumerate the device and driver to reconstruct the native struct, then extract the requested field.
- **Error handling**: Failed reads fold into null/zero values without throwing. The api_layer's `CheckReturn` policy surfaces genuine errors (invalid handles, access denied) but not normal enumeration stops or absent data.

## Usage Pattern

```cpp
DeviceInfoList list = DeviceInfoList::GetClassDevs(nullptr, nullptr, 
    static_cast<DeviceScanFlags>(Present | AllClasses), nullptr);
if (list.DeviceCount() > 0) {
    DeviceInfo device = list.At(0);
    DriverInfo driver = list.EnumDriverInfo(device, NoDriver, 0);
    if (!driver.IsNull()) {
        std::wstring provider = driver.Provider();
        DriverInfoDetail detail = driver.GetDetail();
    }
}
```

## Implementation Notes

The descriptor pattern (design §4.2) keeps state in the owning list's `.cpp` rather than in the descriptor itself. This means:
- The descriptor is lightweight (just pointers and indices)
- Every accessor re-enumerates to reconstruct the native struct
- The descriptor cannot hold stale data - it always reflects the current state of the list

The `EnumDriverInfo` method on `DeviceInfoList` returns a `DriverInfo` descriptor positioned at the (device, driver) index pair. If the enumeration fails (end of list, invalid indices), it returns a null descriptor.

## Thread Safety

Not thread-safe. The descriptor assumes single-threaded access to the owning list.

## Related Types

- `DeviceInfoList` - the owning list that holds the `HDEVINFO` handle
- `DeviceInfo` - the device descriptor that owns the driver info list
- `DriverInfoData` - the portable mirror of `SP_DRVINFO_DATA_V2_W` in `common/structures.h`
- `DriverInfoDetail` - the portable mirror of `SP_DRVINFO_DETAIL_DATA_W` in `common/structures.h`