// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/deviceservice.md

#include "src/configuration/configuration.h"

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

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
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
                bool found = false;
                for (const auto& prev : m_previousDevices)
                {
                    if (prev.address == device.address)
                    {
                        found = true;
                        break;
                    }
                }
                if (!found)
                {
                    m_receiver.deviceDiscovered(device);
                }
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

    DeviceServiceReceiver& DeviceService::Receiver()
    {
        return m_receiver;
    }

}}} //qor::io::bluetooth