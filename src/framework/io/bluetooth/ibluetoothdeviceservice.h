// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/ibluetoothdeviceservice.md

#ifndef QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_IBLUETOOTHDEVICESERVICE
#define QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_IBLUETOOTHDEVICESERVICE

#include <functional>
#include <vector>

#include "src/qor/memory/injection/typeidentity.h"
#include "types.h"

namespace qor { namespace io { namespace bluetooth {

    //Portable contract for a Bluetooth device service. Header-only: every method is pure
    //virtual and the destructor is defaulted inline, so no exported symbols are required and
    //implementations need not link against qor_bthdeviceservice. The Windows implementation is
    //qor::io::win::bluetooth::WindowsDeviceService in winqor_bluetooth.
    class IBluetoothDeviceService
    {
    public:

        virtual ~IBluetoothDeviceService() = default;

        //Device discovery
        virtual std::vector<BluetoothRadioInfo> EnumerateRadios() { return {}; }
        virtual std::vector<BluetoothDeviceInfo> EnumerateDevices() { return {}; }

        //Service discovery: the services carried by a device, identified by SDP service class GUID.
        //Default returns empty; implementations enumerate the device's services.
        virtual std::vector<BluetoothServiceInfo> EnumerateServices(BluetoothAddress deviceAddress) { (void)deviceAddress; return {}; }

        //Local service advertising: register/unregister/enumerate local services to advertise to
        //remote devices. Default returns false/empty; implementations advertise via the OS API.
        virtual bool RegisterLocalService(const BluetoothLocalServiceInfo& service) { (void)service; return false; }
        virtual bool UnregisterLocalService(const GUID& serviceId, unsigned long instance) { (void)serviceId; (void)instance; return false; }
        virtual std::vector<BluetoothLocalServiceInfo> EnumerateLocalServices() { return {}; }

        //Device discovery control
        virtual bool StartDiscovery(unsigned long radioHandle, unsigned long duration) { (void)radioHandle; (void)duration; return false; }
        virtual bool StopDiscovery(unsigned long radioHandle) { (void)radioHandle; return false; }
        virtual bool IsDiscoveryActive(unsigned long radioHandle) { (void)radioHandle; return false; }

        //Radio management
        virtual bool EnableDiscovery(unsigned long radioHandle, bool enabled) { (void)radioHandle; (void)enabled; return false; }
        virtual bool EnableIncomingConnections(unsigned long radioHandle, bool enabled) { (void)radioHandle; (void)enabled; return false; }
        virtual bool EnableOperationAsServer(){return false;}

        //Device information
        virtual BluetoothDeviceInfo GetDeviceInfo(BluetoothAddress address) { (void)address; return {}; }
        virtual bool IsDeviceConnectable(BluetoothAddress address) { (void)address; return false; }

        //Device topology change notification. An implementation invokes this callback from its
        //notification thread when the device topology may have changed, so the service can
        //re-enumerate and emit discovery/loss signals without waiting for its poll interval.
        //No payload: the platform notification carries SDK-specific data that cannot cross this
        //portable boundary, and re-enumeration is the authoritative source of what changed.
        virtual void SetDeviceChangeCallback(std::function<void()> callback) { (void)callback; }
    };

}}} //qor::io::bluetooth

namespace qor {

    constexpr GUID IBluetoothDeviceServiceGUID = {0xd4a2e8f7, 0x6b31, 0x4c95, {0x8e, 0x72, 0x41, 0xb5, 0x9c, 0x0d, 0x6f, 0x3a}};
    qor_pp_declare_guid_of(io::bluetooth::IBluetoothDeviceService, IBluetoothDeviceServiceGUID);

}//qor

#endif//QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_IBLUETOOTHDEVICESERVICE