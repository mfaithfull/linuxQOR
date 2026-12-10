// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/deviceservicereceiver.md

#include "src/configuration/configuration.h"

#include "deviceservicereceiver.h"

namespace qor { namespace io { namespace bluetooth {

    DeviceServiceReceiver::DeviceServiceReceiver() :
        m_running(false)
    { }

    DeviceServiceReceiver::~DeviceServiceReceiver() noexcept = default;

    void DeviceServiceReceiver::Stop()
    {
        {
            std::scoped_lock<std::mutex> lock(m_mutex);
            m_running = false;
        }
        m_alarm.notify_one();
        {
            std::scoped_lock<std::mutex> lock(m_commandMutex);
        }
        m_commandAlarm.notify_one();
    }

    void DeviceServiceReceiver::EnqueueCommand(const DeviceServiceCommand& command)
    {
        {
            std::scoped_lock<std::mutex> lock(m_commandMutex);
            m_commandQueue.push(command);
        }
        m_commandAlarm.notify_one();
    }

    bool DeviceServiceReceiver::DequeueCommand(DeviceServiceCommand& command)
    {
        std::unique_lock<std::mutex> lock(m_commandMutex);
        if (m_commandQueue.empty())
        {
            return false;
        }
        command = m_commandQueue.front();
        m_commandQueue.pop();
        return true;
    }

    void DeviceServiceReceiver::queueSlot(PendingSlot data, ConnectionKind /*type*/)
    {
        std::scoped_lock<std::mutex> lock(m_mutex);
        m_array.push_back(std::move(data));
        m_alarm.notify_one();
    }

    bool DeviceServiceReceiver::compareThreads() const
    {
        return false;
    }

}}} //qor::io::bluetooth