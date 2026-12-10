// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/types.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_TYPES
#define QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_TYPES

#include <string>

#include "src/platform/os/windows/common/structures.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	using BluetoothAddress = qor::platform::win::BluetoothAddress;

	//One enumerated radio record: the portable fields of BLUETOOTH_RADIO_INFO that RadioInfo
	//exposes, stored by RadioList and read through its descriptors.
	struct RadioInfoData
	{
		BluetoothAddress address{0};
		unsigned long classOfDevice{0};
		std::wstring name;
		unsigned short manufacturer{0};
	};

	//Unified descriptor from RadioEnumerator::CrossReference: the Bluetooth radio record
	//combined with the cross-referenced device interface info, as plain values.
	struct RadioDescriptor
	{
		BluetoothAddress address{0};
		std::wstring name;
		unsigned long radioClass{0};
		unsigned short manufacturer{0};
		std::wstring instanceId;
		std::wstring devicePath;
		std::wstring description;
	};

	//Portable mirror of BTH_LOCAL_RADIO_INFO from bthioctl.h (kernel DDK header).
	//Contains local radio and system information returned by IOCTL_BTH_GET_LOCAL_INFO.
	struct BluetoothLocalRadioInfo
	{
		BluetoothAddress address{0};
		unsigned long classOfDevice{0};
		wchar_t name[qor::platform::win::BluetoothMaxNameSize];
		unsigned short manufacturer{0};
		unsigned short flags{0};
	};

	//Portable mirror of BTH_RADIO_INFO from bthioctl.h for remote radio information.
	//Returned by IOCTL_BTH_GET_RADIO_INFO for a remote device.
	struct BluetoothRadioInfoData
	{
		BluetoothAddress address{0};
		unsigned long classOfDevice{0};
		wchar_t name[qor::platform::win::BluetoothMaxNameSize];
		unsigned short manufacturer{0};
		unsigned short flags{0};
	};

	//Portable mirror of BTH_VENDOR_SPECIFIC_COMMAND from bthioctl.h.
	//Used with IOCTL_BTH_HCI_VENDOR_COMMAND to send vendor-specific HCI commands.
	struct BTHVendorSpecificCommandData
	{
		unsigned long size{0};
		unsigned short opcode{0};
		unsigned short ogf{0};
		unsigned long paramLen{0};
		unsigned char params[255];
	};

}}}} //qor::io::win::bluetooth

#endif //QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_TYPES