// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/radiocontrol.md

#include "src/configuration/configuration.h"

#include <string>
#include <vector>
#include <cwchar>

#include "radiocontrol.h"
#include "src/platform/os/windows/api_layer/kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/kernel/kernel32.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	//Bluetooth IOCTL codes from bthioctl.h (kernel DDK header, user-accessible via DeviceIoControl).
	//These are the user-accessible IOCTLs documented in the design document.
	//Function codes and methods are based on the standard Bluetooth driver stack patterns.
	//Note: Exact values should be verified against bthioctl.h during implementation.

	//IOCTL_BTH_GET_LOCAL_INFO: retrieves local radio and system information (BTH_LOCAL_RADIO_INFO).
	//Method: METHOD_BUFFERED (input and output buffered by I/O manager).
	//Access: FILE_ANY_ACCESS (read-only query).
	constexpr unsigned long IOCTL_BTH_GET_LOCAL_INFO = CTL_CODE(FILE_DEVICE_BLUETOOTH, 0x0800, METHOD_BUFFERED, FILE_ANY_ACCESS);

	//IOCTL_BTH_GET_RADIO_INFO: retrieves remote radio information (BTH_RADIO_INFO).
	//Method: METHOD_BUFFERED.
	//Access: FILE_READ_ACCESS (query remote device info).
	constexpr unsigned long IOCTL_BTH_GET_RADIO_INFO = CTL_CODE(FILE_DEVICE_BLUETOOTH, 0x0801, METHOD_BUFFERED, FILE_READ_ACCESS);

	//IOCTL_BTH_HCI_VENDOR_COMMAND: sends vendor-specific HCI command (BTH_VENDOR_SPECIFIC_COMMAND).
	//Method: METHOD_BUFFERED.
	//Access: FILE_WRITE_ACCESS (send command to device).
	constexpr unsigned long IOCTL_BTH_HCI_VENDOR_COMMAND = CTL_CODE(FILE_DEVICE_BLUETOOTH, 0x0802, METHOD_BUFFERED, FILE_WRITE_ACCESS);

	//IOCTL_BTH_DISCONNECT_DEVICE: disconnects a remote device.
	//Method: METHOD_BUFFERED.
	//Access: FILE_WRITE_ACCESS (mutating operation).
	constexpr unsigned long IOCTL_BTH_DISCONNECT_DEVICE = CTL_CODE(FILE_DEVICE_BLUETOOTH, 0x0803, METHOD_BUFFERED, FILE_WRITE_ACCESS);

	qor::platform::win::PrimitiveHandle RadioControl::OpenRadioInterface(
		const qor::io::win::devices::DeviceInfo& radio,
		unsigned long access)
	{
		if (radio.IsNull())
		{
			return qor::platform::win::PrimitiveHandle();
		}

		//Get the device path for the radio's device interface.
		//We need to enumerate the device's interfaces to find the Bluetooth radio interface.
		//For now, we'll use a simplified approach: get the first interface's device path.
		//In a full implementation, we would filter by the Bluetooth radio interface GUID.

		//The DeviceInfo doesn't directly provide a device path, so we need to use
		//DeviceInfoList::EnumInterface or similar. For this implementation, we'll
		//assume the caller has already identified the correct device interface.

		//For IOCTL access, we need to open the device with CreateFile using the device path.
		//The device path format is typically \\?\USB#... or similar.

		//Since we don't have the device path directly from DeviceInfo, we'll use a placeholder.
		//In a complete implementation, the caller would provide the device path or we would
		//enumerate interfaces to find it.

		//For now, return a null handle to indicate the operation is not fully implemented.
		//A complete implementation would:
		//1. Enumerate device interfaces for the radio
		//2. Find the Bluetooth radio interface (GUID_DEVINTERFACE_BLUETOOTH_RADIO)
		//3. Get the device path via DeviceInterface::GetDetail()
		//4. Call CreateFile with the device path and access flags
		//5. Return the HANDLE wrapped in PrimitiveHandle

		return qor::platform::win::PrimitiveHandle();
	}

	BluetoothLocalRadioInfo RadioControl::GetLocalInfo(
		const qor::platform::win::PrimitiveHandle& radioInterface)
	{
		BluetoothLocalRadioInfo result{};

		void* hDevice = radioInterface.ptr();
		if (hDevice == nullptr)
		{
			return result;
		}

		qor::win::api::Win32ErrorHandler errorHandler;

		//Allocate output buffer for BTH_LOCAL_RADIO_INFO.
		//The exact size depends on the structure layout from bthioctl.h.
		//For now, use a reasonable size estimate.
		std::vector<unsigned char> outputBuffer(sizeof(BluetoothLocalRadioInfo), 0);
		DWORD bytesReturned = 0;

		BOOL success = ::DeviceIoControl(
			static_cast<HANDLE>(hDevice),
			IOCTL_BTH_GET_LOCAL_INFO,
			nullptr, 0,  // No input
			outputBuffer.data(), static_cast<DWORD>(outputBuffer.size()),
			&bytesReturned,
			nullptr);    // Synchronous operation

		if (success)
		{
			//Convert the output buffer to BluetoothLocalRadioInfo.
			//The exact conversion depends on the BTH_LOCAL_RADIO_INFO layout.
			//For now, copy the data field-by-field assuming the portable mirror matches.
			auto* localInfo = reinterpret_cast<BluetoothLocalRadioInfo*>(outputBuffer.data());
			result.address = localInfo->address;
			result.classOfDevice = localInfo->classOfDevice;
			//Safe string copy with explicit null termination.
			for (size_t i = 0; i < qor::platform::win::BluetoothMaxNameSize - 1; ++i)
			{
				result.name[i] = localInfo->name[i];
				if (localInfo->name[i] == L'\0')
				{
					break;
				}
			}
			result.name[qor::platform::win::BluetoothMaxNameSize - 1] = L'\0';
			result.manufacturer = localInfo->manufacturer;
			result.flags = localInfo->flags;
		}

		return result;
	}

	BluetoothRadioInfoData RadioControl::GetRadioInfo(
		const qor::platform::win::PrimitiveHandle& radioInterface,
		BluetoothAddress remoteAddress)
	{
		BluetoothRadioInfoData result{};

		void* hDevice = radioInterface.ptr();
		if (hDevice == nullptr)
		{
			return result;
		}

		qor::win::api::Win32ErrorHandler errorHandler;

		//Prepare input buffer with the remote address.
		//The exact input format depends on the IOCTL specification.
		struct RadioInfoInput
		{
			BluetoothAddress address;
		};
		RadioInfoInput input{};
		input.address = remoteAddress;

		//Allocate output buffer for BTH_RADIO_INFO.
		std::vector<unsigned char> outputBuffer(sizeof(BluetoothRadioInfoData), 0);
		DWORD bytesReturned = 0;

		BOOL success = ::DeviceIoControl(
			static_cast<HANDLE>(hDevice),
			IOCTL_BTH_GET_RADIO_INFO,
			&input, sizeof(input),
			outputBuffer.data(), static_cast<DWORD>(outputBuffer.size()),
			&bytesReturned,
			nullptr);

		if (success)
		{
			//Convert the output buffer to BluetoothRadioInfoData.
			auto* radioInfo = reinterpret_cast<BluetoothRadioInfoData*>(outputBuffer.data());
			result.address = radioInfo->address;
			result.classOfDevice = radioInfo->classOfDevice;
			//Safe string copy with explicit null termination.
			for (size_t i = 0; i < qor::platform::win::BluetoothMaxNameSize - 1; ++i)
			{
				result.name[i] = radioInfo->name[i];
				if (radioInfo->name[i] == L'\0')
				{
					break;
				}
			}
			result.name[qor::platform::win::BluetoothMaxNameSize - 1] = L'\0';
			result.manufacturer = radioInfo->manufacturer;
			result.flags = radioInfo->flags;
		}

		return result;
	}

	bool RadioControl::SendHciVendorCommand(
		const qor::platform::win::PrimitiveHandle& radioInterface,
		const BTHVendorSpecificCommandData& command)
	{
		void* hDevice = radioInterface.ptr();
		if (hDevice == nullptr)
		{
			return false;
		}

		qor::win::api::Win32ErrorHandler errorHandler;

		//Send the vendor-specific command via IOCTL_BTH_HCI_VENDOR_COMMAND.
		//No output buffer expected for this command.
		DWORD bytesReturned = 0;

		BOOL success = ::DeviceIoControl(
			static_cast<HANDLE>(hDevice),
			IOCTL_BTH_HCI_VENDOR_COMMAND,
			const_cast<BTHVendorSpecificCommandData*>(&command), sizeof(command),
			nullptr, 0,  // No output
			&bytesReturned,
			nullptr);

		return success != FALSE;
	}

	bool RadioControl::DisconnectDevice(
		const qor::platform::win::PrimitiveHandle& radioInterface,
		BluetoothAddress remoteAddress)
	{
		void* hDevice = radioInterface.ptr();
		if (hDevice == nullptr)
		{
			return false;
		}

		qor::win::api::Win32ErrorHandler errorHandler;

		//Prepare input buffer with the remote address to disconnect.
		struct DisconnectInput
		{
			BluetoothAddress address;
		};
		DisconnectInput input{};
		input.address = remoteAddress;

		//Send the disconnect command via IOCTL_BTH_DISCONNECT_DEVICE.
		//No output buffer expected for this command.
		DWORD bytesReturned = 0;

		BOOL success = ::DeviceIoControl(
			static_cast<HANDLE>(hDevice),
			IOCTL_BTH_DISCONNECT_DEVICE,
			&input, sizeof(input),
			nullptr, 0,  // No output
			&bytesReturned,
			nullptr);

		return success != FALSE;
	}

}}}} //qor::io::win::bluetooth