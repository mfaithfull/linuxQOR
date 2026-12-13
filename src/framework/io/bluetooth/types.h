// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/types.md

#ifndef QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_TYPES
#define QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_TYPES

#include <cstdint>
#include <string>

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