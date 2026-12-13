// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/deviceservicereceiver.md

#ifndef QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_DEVICESERVICERECEIVER
#define QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_DEVICESERVICERECEIVER

#include "src/configuration/configuration.h"

#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <queue>
#include <vector>

#include "src/framework/event/signals/signal.h"
#include "src/qor/flyers/error/errorbase.h"
#include "types.h"

namespace qor { namespace io { namespace bluetooth {

    template <typename T>
    class Signal
    {
    public:

        typedef std::function<void(const T&)> SlotType;

        void Connect(SlotType slot)
        {
            std::scoped_lock<std::mutex> lock(m_mutex);
            m_slots.push_back(std::move(slot));
        }

        void DisconnectAll()
        {
            std::scoped_lock<std::mutex> lock(m_mutex);
            m_slots.clear();
        }

        [[nodiscard]] std::size_t Count() const
        {
            std::scoped_lock<std::mutex> lock(m_mutex);
            return m_slots.size();
        }

        void operator()(const T& value) const
        {
            std::vector<SlotType> slots;
            {
                std::scoped_lock<std::mutex> lock(m_mutex);
                slots = m_slots;
            }
            for (const SlotType& slot : slots)
            {
                slot(value);
            }
        }

    private:

        mutable std::mutex m_mutex;
        std::vector<SlotType> m_slots;
    };

    class qor_pp_module_interface(QOR_BTHDEVICESERVICE) DeviceServiceReceiver : public SlotBase
    {
    public:

        DeviceServiceReceiver();
        virtual ~DeviceServiceReceiver() noexcept;

        void Stop();

        void EnqueueCommand(const DeviceServiceCommand& command);
        bool DequeueCommand(DeviceServiceCommand& command);

        // Signal emission points
        Signal<BluetoothRadioInfo> radioDiscovered;
        Signal<BluetoothDeviceInfo> deviceDiscovered;
        Signal<BluetoothDeviceInfo> deviceUpdated;
        Signal<BluetoothDeviceInfo> deviceLost;
        Signal<BluetoothServiceInfo> serviceDiscovered;
        Signal<BluetoothServiceInfo> serviceLost;
        Signal<BluetoothLocalServiceInfo> localServiceRegistered;
        Signal<BluetoothLocalServiceInfo> localServiceUnregistered;
        Signal<qor::ErrorBase> serviceError;

    private:

        virtual void queueSlot(PendingSlot data, ConnectionKind type) override;
        virtual bool compareThreads() const override;

        std::deque<PendingSlot> m_array;
        std::mutex m_mutex;
        std::condition_variable m_alarm;
        bool m_running;

        std::queue<DeviceServiceCommand> m_commandQueue;
        std::mutex m_commandMutex;
        std::condition_variable m_commandAlarm;
    };

}}} //qor::io::bluetooth

#endif//QOR_PP_H_FRAMEWORK_IO_BLUETOOTH_DEVICESERVICERECEIVER