// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/winqor_deviceservice.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_WINDOWSDEVICESERVICE
#define QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_WINDOWSDEVICESERVICE

#include <atomic>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

#include "src/framework/io/bluetooth/ibluetoothdeviceservice.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	//Windows implementation of the portable IBluetoothDeviceService over bthprops.cpl.
	//Stateless: every enumeration opens its own session (BluetoothFindFirstDevice / RadioList)
	//and the radio-control entry points accept a NULL radio handle to iterate all radios, so no
	//find-handle members are retained. The design-doc snippet's HBLUETOOTH_RADIO_FIND /
	//HBLUETOOTH_DEVICE_FIND members are omitted: SDK types may not cross a module header
	//(purpose.md portable-header rule) and the thread-local ownership model needs no persistent
	//session handles. qor_pp_module_interface resolves via configuration.h, included first by
	//the .cpp (radiolist.h precedent).
	//A DeviceWatcher thread runs in the constructor: a hidden winqor_gui window registered for
	//WM_DEVICECHANGE device-interface notifications filtered to the Bluetooth radio interface
	//GUID, pumped by a winqor_gui MessageHandler. The destructor stops the watcher (clears the
	//running flag, which the watcher's message loop observes within its poll timeout) and joins
	//the thread. The watcher types stay in the .cpp: winqor_gui headers may not cross a module
	//header (purpose.md portable-header rule), so only std members appear here.
	class qor_pp_module_interface(QOR_WINDOWSBLUETOOTH) WindowsDeviceService
		: public io::bluetooth::IBluetoothDeviceService
	{
	public:

		WindowsDeviceService();
		virtual ~WindowsDeviceService();

		virtual std::vector<io::bluetooth::BluetoothRadioInfo> EnumerateRadios() override;
		virtual std::vector<io::bluetooth::BluetoothDeviceInfo> EnumerateDevices() override;
		virtual std::vector<io::bluetooth::BluetoothServiceInfo> EnumerateServices(io::bluetooth::BluetoothAddress deviceAddress) override;

		//Local service advertising
		virtual bool RegisterLocalService(const io::bluetooth::BluetoothLocalServiceInfo& service) override;
		virtual bool UnregisterLocalService(const GUID& serviceId, unsigned long instance) override;
		virtual std::vector<io::bluetooth::BluetoothLocalServiceInfo> EnumerateLocalServices() override;

		virtual bool StartDiscovery(unsigned long radioHandle, unsigned long duration) override;
		virtual bool StopDiscovery(unsigned long radioHandle) override;
		virtual bool IsDiscoveryActive(unsigned long radioHandle) override;

		virtual bool EnableDiscovery(unsigned long radioHandle, bool enabled) override;
		virtual bool EnableIncomingConnections(unsigned long radioHandle, bool enabled) override;
		virtual bool EnableOperationAsServer() override;

		virtual io::bluetooth::BluetoothDeviceInfo GetDeviceInfo(io::bluetooth::BluetoothAddress address) override;
		virtual bool IsDeviceConnectable(io::bluetooth::BluetoothAddress address) override;

		virtual void SetDeviceChangeCallback(std::function<void()> callback) override;

	private:

		void DeviceWatcherLoop();
		void RaiseDeviceChangeCallback();

		std::thread m_watcherThread;
		std::atomic<bool> m_watcherRunning{false};
		std::mutex m_deviceChangeMutex;
		std::function<void()> m_deviceChangeCallback;
	};

}}}} //qor::io::win::bluetooth

qor_pp_module_will_provide(QOR_WINDOWSBLUETOOTH, IBluetoothDeviceService);

#endif//QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_WINDOWSDEVICESERVICE