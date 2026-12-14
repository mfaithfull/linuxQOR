// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/deviceservice.md

#include "src/configuration/configuration.h"

#include <chrono>
#include <exception>

#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/factory/internalfactory.h"
#include "src/qor/memory/injection/typeregistry.h"
#include "src/qor/memory/factory/externalfactory.h"

#include "deviceservice.h"

namespace qor { namespace io { namespace bluetooth {

    DeviceService::DeviceService() = default;

    DeviceService::~DeviceService() noexcept = default;

    void DeviceService::Setup()
    {
        m_running = true;

        m_implementation = ExternalFactory<IBluetoothDeviceService>::Construct();

        if (!m_implementation.IsNull())
        {
            //The implementation's notification thread (e.g. the Windows device watcher) raises
            //this callback when the device topology may have changed; it wakes the background
            //thread so it re-enumerates and emits discovery/loss signals immediately instead of
            //waiting for the next poll interval.
            m_implementation->SetDeviceChangeCallback([this]() {
                OnDeviceChangeNotification();
            });
        }

        m_threadPool = new_ref<thread::ThreadPool>(1);
        m_threadPool->Setup();

        m_backgroundThread = std::thread([this]() {
            BackgroundThreadLoop();
        });
    }

    void DeviceService::Shutdown()
    {
        m_running = false;

        m_receiver.Stop();

        //Wake the background thread so it observes m_running == false and exits promptly.
        m_changeAlarm.notify_one();

        if (m_backgroundThread.joinable())
        {
            m_backgroundThread.join();
        }

        if (m_threadPool.IsNotNull())
        {
            m_threadPool->Shutdown();
        }
    }

    void DeviceService::BackgroundThreadLoop()
    {
        while (m_running)
        {
            ProcessCommandQueue();

            CheckDeviceChanges();

            //Wait for a device-change notification or the poll interval. A WM_DEVICECHANGE-driven
            //callback sets m_changePending and notifies, waking this thread immediately; the 100ms
            //timeout remains as a fallback poll. The predicate is checked before waiting, so a
            //notification that arrives between CheckDeviceChanges and the lock is not lost.
            std::unique_lock<std::mutex> lock(m_changeMutex);
            m_changeAlarm.wait_for(lock, std::chrono::milliseconds(100), [this]() {
                return !m_running.load() || m_changePending;
            });
            m_changePending = false;
        }
    }

    void DeviceService::ProcessCommandQueue()
    {
        // Process commands from receiver
        // This will be implemented in Phase 3 with actual command types
    }

    void DeviceService::CheckDeviceChanges()
    {
        if (m_implementation.IsNull())
        {
            m_receiver.serviceError(qor::ErrorBase("Device service implementation not available", qor::Severity::Continuable_Error));
            return;
        }

        try
        {
            std::vector<BluetoothDeviceInfo> currentDevices = m_implementation->EnumerateDevices();

            for (const auto& device : currentDevices)
            {
                const BluetoothDeviceInfo* previous = nullptr;
                for (const auto& prev : m_previousDevices)
                {
                    if (prev.address == device.address)
                    {
                        previous = &prev;
                        break;
                    }
                }
                if (previous == nullptr)
                {
                    m_receiver.deviceDiscovered(device);
                }
                else if (*previous != device)
                {
                    // Known device whose state changed since the last poll.
                    m_receiver.deviceUpdated(device);
                }

                SyncServices(device, previous);
            }

            for (const auto& prev : m_previousDevices)
            {
                bool found = false;
                for (const auto& curr : currentDevices)
                {
                    if (prev.address == curr.address)
                    {
                        found = true;
                        break;
                    }
                }
                if (!found)
                {
                    m_receiver.deviceLost(prev);
                    RetireServices(prev.address);
                }
            }

            m_previousDevices = currentDevices;

            std::vector<BluetoothRadioInfo> currentRadios = m_implementation->EnumerateRadios();

            for (const auto& radio : currentRadios)
            {
                bool found = false;
                for (const auto& prev : m_previousRadios)
                {
                    if (prev.address == radio.address)
                    {
                        found = true;
                        break;
                    }
                }
                if (!found)
                {
                    m_receiver.radioDiscovered(radio);
                }
            }

            m_previousRadios = currentRadios;
        }
        catch (const std::exception& e)
        {
            m_receiver.serviceError(qor::ErrorBase(e.what(), qor::Severity::Continuable_Error));
        }
    }

    // Keeps the per-device service cache in step with the device's connection state. Services are
    // enumerated only for connected devices, and only when the device is newly connected, on a
    // disconnect->connect transition, or on first sight - a stably connected device keeps its cached
    // services so unchanged devices are not re-queried every poll. On disconnect the device's cached
    // services are retired.
    void DeviceService::SyncServices(const BluetoothDeviceInfo& device, const BluetoothDeviceInfo* previous)
    {
        bool wasConnected = (previous != nullptr) ? previous->isConnected : false;

        if (device.isConnected)
        {
            auto cache = m_previousServices.find(device.address);
            bool hasCached = (cache != m_previousServices.end());

            if ((previous == nullptr) || (wasConnected != device.isConnected) || !hasCached)
            {
                std::vector<BluetoothServiceInfo> services = m_implementation->EnumerateServices(device.address);
                for (const auto& service : services)
                {
                    bool known = false;
                    if (hasCached)
                    {
                        for (const auto& cached : cache->second)
                        {
                            if (cached.serviceId == service.serviceId)
                            {
                                known = true;
                                break;
                            }
                        }
                    }
                    if (!known)
                    {
                        m_receiver.serviceDiscovered(service);
                    }
                }
                m_previousServices[device.address] = services;
            }
        }
        else
        {
            RetireServices(device.address);
        }
    }

    // Emits serviceLost for every cached service of a device and drops its cache entry.
    void DeviceService::RetireServices(BluetoothAddress address)
    {
        auto cache = m_previousServices.find(address);
        if (cache != m_previousServices.end())
        {
            for (const auto& service : cache->second)
            {
                m_receiver.serviceLost(service);
            }
            m_previousServices.erase(cache);
        }
    }

    // Registers a local service for advertising. Inserts into the registry, calls the platform
    // implementation, and rolls back on failure. Emits localServiceRegistered on success.
    bool DeviceService::RegisterLocalService(const BluetoothLocalServiceInfo& service)
    {
        if (m_implementation.IsNull())
        {
            return false;
        }

        if( !m_implementation->EnableOperationAsServer())
        {
            return false;
        }

        // Insert into registry before calling platform (needed for rollback on failure).
        m_localServices[std::make_pair(service.serviceId, service.instance)] = service;

        bool success = m_implementation->RegisterLocalService(service);

        if (!success)
        {
            // Roll back: erase the registry entry.
            m_localServices.erase(std::make_pair(service.serviceId, service.instance));
            return false;
        }

        m_receiver.localServiceRegistered(service);
        return true;
    }

    // Unregisters a local service (stops advertising). Looks up the service info for the signal,
    // erases from the registry, calls the platform implementation, and emits localServiceUnregistered.
    bool DeviceService::UnregisterLocalService(const GUID& serviceId, unsigned long instance)
    {
        if (m_implementation.IsNull())
        {
            return false;
        }

        // Look up the full service info before erasing (needed for the signal payload).
        auto it = m_localServices.find(std::make_pair(serviceId, instance));
        if (it == m_localServices.end())
        {
            // Service not registered; nothing to unregister.
            return false;
        }

        BluetoothLocalServiceInfo serviceInfo = it->second;

        // Erase from registry before calling platform (platform call may fail, but we've already
        // decided to unregister; the registry reflects the intended state).
        m_localServices.erase(it);

        bool success = m_implementation->UnregisterLocalService(serviceId, instance);

        m_receiver.localServiceUnregistered(serviceInfo);
        return success;
    }

    // Enumerates currently registered local services. Returns the values from the registry.
    std::vector<BluetoothLocalServiceInfo> DeviceService::EnumerateLocalServices()
    {
        std::vector<BluetoothLocalServiceInfo> result;
        result.reserve(m_localServices.size());
        for (const auto& pair : m_localServices)
        {
            result.push_back(pair.second);
        }
        return result;
    }

    void DeviceService::OnDeviceChangeNotification()
    {
        {
            std::scoped_lock<std::mutex> lock(m_changeMutex);
            m_changePending = true;
        }
        m_changeAlarm.notify_one();
    }

    DeviceServiceReceiver& DeviceService::Receiver()
    {
        return m_receiver;
    }

    bool DeviceService::EnableOperationAsServer()
    {
        return m_implementation->EnableOperationAsServer();
    }

}}} //qor::io::bluetooth