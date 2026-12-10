// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/winqor_deviceservice.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_WINDOWSDEVICESERVICE
#define QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_WINDOWSDEVICESERVICE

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
	class qor_pp_module_interface(QOR_WINDOWSBLUETOOTH) WindowsDeviceService
		: public io::bluetooth::IBluetoothDeviceService
	{
	public:

		WindowsDeviceService();
		virtual ~WindowsDeviceService();

		virtual std::vector<io::bluetooth::BluetoothRadioInfo> EnumerateRadios() override;
		virtual std::vector<io::bluetooth::BluetoothDeviceInfo> EnumerateDevices() override;

		virtual bool StartDiscovery(unsigned long radioHandle, unsigned long duration) override;
		virtual bool StopDiscovery(unsigned long radioHandle) override;
		virtual bool IsDiscoveryActive(unsigned long radioHandle) override;

		virtual bool EnableDiscovery(unsigned long radioHandle, bool enabled) override;
		virtual bool EnableIncomingConnections(unsigned long radioHandle, bool enabled) override;

		virtual io::bluetooth::BluetoothDeviceInfo GetDeviceInfo(io::bluetooth::BluetoothAddress address) override;
		virtual bool IsDeviceConnectable(io::bluetooth::BluetoothAddress address) override;
	};

}}}} //qor::io::win::bluetooth

#endif//QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_WINDOWSDEVICESERVICE