// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/types.md

#ifndef QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_TYPES
#define QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_TYPES

#include <cstdint>
#include <string>

#include "src/qor/essentials/datastructures/guid.h"

namespace qor { namespace io { namespace bluetooth {

    using BluetoothAddress = std::uint64_t;

    struct BluetoothRadioInfo
    {
        BluetoothAddress address{0};
        std::wstring name;
        unsigned long classOfDevice{0};
        unsigned short manufacturer{0};
    };

    struct BluetoothDeviceInfo
    {
        BluetoothAddress address{0};
        std::wstring name;
        unsigned long classOfDevice{0};
        bool isConnected{false};
        bool isPaired{false};
        bool isRemembered{false};
    };

    // Full structural equality over every field. Exact (no hash collision risk) and cheap:
    // Bluetooth device counts are small, so the per-poll comparison is trivial. C++20 synthesizes
    // operator!= from this, so the service can test "state changed" as previous != device.
    inline bool operator==(const BluetoothDeviceInfo& lhs, const BluetoothDeviceInfo& rhs)
    {
        return lhs.address == rhs.address
            && lhs.name == rhs.name
            && lhs.classOfDevice == rhs.classOfDevice
            && lhs.isConnected == rhs.isConnected
            && lhs.isPaired == rhs.isPaired
            && lhs.isRemembered == rhs.isRemembered;
    }

    // A Bluetooth service carried by a device, identified by its SDP service class GUID.
    // deviceAddress is the backing device; name is populated from the well-known service table
    // and left empty for unknown GUIDs. C++20 synthesizes operator!= from operator==.
    struct BluetoothServiceInfo
    {
        BluetoothAddress deviceAddress{0};
        GUID              serviceId{};
        std::wstring      name;
    };

    inline bool operator==(const BluetoothServiceInfo& lhs, const BluetoothServiceInfo& rhs)
    {
        return lhs.deviceAddress == rhs.deviceAddress
            && lhs.serviceId == rhs.serviceId
            && lhs.name == rhs.name;
    }

    // A local Bluetooth service to advertise to remote devices. Identified by its SDP service class
    // GUID and instance number; name and deviceString are advertised via SDP. C++20 synthesizes
    // operator!= from operator==.
    struct BluetoothLocalServiceInfo
    {
        GUID              serviceId{};        // SDP service class GUID
        std::wstring      name;               // SDP Service Name to advertise
        std::wstring      deviceString;       // Optional local device name (e.g. "COM4")
        unsigned long     instance{0};        // Instance number (default 0)
        bool              enabled{true};      // Whether to advertise
    };

    inline bool operator==(const BluetoothLocalServiceInfo& lhs, const BluetoothLocalServiceInfo& rhs)
    {
        return lhs.serviceId == rhs.serviceId
            && lhs.name == rhs.name
            && lhs.deviceString == rhs.deviceString
            && lhs.instance == rhs.instance
            && lhs.enabled == rhs.enabled;
    }

    enum class CommandType
    {
        StartDiscovery,
        StopDiscovery,
        EnableDiscovery,
        EnableIncomingConnections,
        EnumerateRadios,
        EnumerateDevices
    };

    struct DeviceServiceCommand
    {
        CommandType type;
        BluetoothAddress address{0};
        unsigned long radioHandle{0};
        unsigned long duration{0};
        bool enabled{false};
    };

}}} //qor::io::bluetooth

#endif//QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_TYPES