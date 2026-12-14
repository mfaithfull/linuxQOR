// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/deviceservice.md

#ifndef QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_DEVICESERVICE
#define QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_DEVICESERVICE

#include "src/configuration/configuration.h"

#include <atomic>
#include <condition_variable>
#include <map>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

#include "src/framework/app/role/ifeature.h"
#include "src/framework/io/bluetooth/ibluetoothdeviceservice.h"
#include "src/framework/parallel/thread/threadpool.h"
#include "src/qor/memory/factory/externalfactory.h"
#include "src/qor/memory/reference/newref.h"
#include "deviceservicereceiver.h"
#include "types.h"

namespace qor { namespace io { namespace bluetooth {

    class qor_pp_module_interface(QOR_BTHDEVICESERVICE) DeviceService : public app::IFeature
    {
    public:

        typedef ref_of<DeviceService>::type ref;

        DeviceService();
        virtual ~DeviceService() noexcept;

        virtual void Setup();
        virtual void Shutdown();

        DeviceServiceReceiver& Receiver();

        //Local service advertising: register/unregister/enumerate local services to advertise
        //to remote devices. The platform implementation advertises via the OS SDP API.
        bool RegisterLocalService(const BluetoothLocalServiceInfo& service);
        bool UnregisterLocalService(const GUID& serviceId, unsigned long instance);
        std::vector<BluetoothLocalServiceInfo> EnumerateLocalServices();
        bool EnableOperationAsServer();

    private:

        void BackgroundThreadLoop();
        void ProcessCommandQueue();
        void CheckDeviceChanges();
        void OnDeviceChangeNotification();
        void SyncServices(const BluetoothDeviceInfo& device, const BluetoothDeviceInfo* previous);
        void RetireServices(BluetoothAddress address);

        ref_of<thread::ThreadPool>::type m_threadPool;
        DeviceServiceReceiver m_receiver;
        //Declared before m_implementation so they outlive it during teardown: the watcher thread
        //can raise the change callback while ~WindowsDeviceService joins it.
        std::mutex m_changeMutex;
        std::condition_variable m_changeAlarm;
        bool m_changePending{false};
        ref_of<IBluetoothDeviceService>::type m_implementation;
        std::atomic<bool> m_running{false};
        std::thread m_backgroundThread;
        std::vector<BluetoothDeviceInfo> m_previousDevices;
        std::vector<BluetoothRadioInfo> m_previousRadios;
        std::map<BluetoothAddress, std::vector<BluetoothServiceInfo>> m_previousServices;
        std::map<std::pair<GUID, unsigned long>, BluetoothLocalServiceInfo> m_localServices;

    };

}}} //qor::io::bluetooth

namespace qor {

    constexpr GUID DeviceServiceGUID = {0x961c4449, 0x3b96, 0x46e8, {0xbf, 0xce, 0xa0, 0x30, 0xa9, 0xe8, 0x55, 0x22}};
    qor_pp_declare_guid_of(io::bluetooth::DeviceService, DeviceServiceGUID);
    qor_pp_declare_factory_of(io::bluetooth::IBluetoothDeviceService, ExternalFactory);

}//qor

#endif//QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_DEVICESERVICE