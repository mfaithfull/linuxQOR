// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/radiocontrol.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOCONTROL
#define QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOCONTROL

#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"
#include "src/platform/os/windows/io/devices/deviceinterface.h"
#include "types.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	//Advanced IOCTL access layer for Bluetooth radio device interfaces.
	//Provides DeviceIoControl wrappers for user-accessible Bluetooth IOCTLs from bthioctl.h.
	//These IOCTLs are primarily for profile drivers but accessible from user mode via device interface handles.
	//
	//Note: The task specification calls for DeviceInterface return type, but DeviceInterface is a
	//non-owning descriptor that doesn't hold a HANDLE for DeviceIoControl. This implementation uses
	//PrimitiveHandle to hold the device handle opened via CreateFile for IOCTL access.
	class qor_pp_module_interface(QOR_WINDOWSBLUETOOTH) RadioControl
	{
	public:

		//Opens a radio device interface handle for IOCTL access.
		//Uses the device path from DeviceInfo to open the device via CreateFile.
		//Returns a PrimitiveHandle that can be used with DeviceIoControl.
		//The handle must be closed by the caller (or wrapped in a RAII type).
		static qor::platform::win::PrimitiveHandle OpenRadioInterface(
			const qor::io::win::devices::DeviceInfo& radio,
			unsigned long access);

		//Retrieves local radio and system information via IOCTL_BTH_GET_LOCAL_INFO.
		//Returns BluetoothLocalRadioInfo with the local radio details.
		static BluetoothLocalRadioInfo GetLocalInfo(
			const qor::platform::win::PrimitiveHandle& radioInterface);

		//Retrieves remote radio information via IOCTL_BTH_GET_RADIO_INFO.
		//Returns BluetoothRadioInfoData for the specified remote address.
		static BluetoothRadioInfoData GetRadioInfo(
			const qor::platform::win::PrimitiveHandle& radioInterface,
			BluetoothAddress remoteAddress);

		//Sends a vendor-specific HCI command via IOCTL_BTH_HCI_VENDOR_COMMAND.
		//Returns true on success, false on failure.
		static bool SendHciVendorCommand(
			const qor::platform::win::PrimitiveHandle& radioInterface,
			const BTHVendorSpecificCommandData& command);

		//Disconnects a remote device via IOCTL_BTH_DISCONNECT_DEVICE.
		//Returns true on success, false on failure.
		static bool DisconnectDevice(
			const qor::platform::win::PrimitiveHandle& radioInterface,
			BluetoothAddress remoteAddress);
	};

}}}} //qor::io::win::bluetooth

#endif //QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOCONTROL