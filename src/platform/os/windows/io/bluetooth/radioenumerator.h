// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/radioenumerator.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOENUMERATOR
#define QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOENUMERATOR

#include <vector>

#include "src/platform/os/windows/io/devices/deviceinfolist.h"
#include "radiolist.h"
#include "types.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	//Dual enumeration manager: the Bluetooth API path (RadioList) and the Setup API path
	//(DeviceInfoList over the radio device interface GUID), cross-referenced by address or name.
	class qor_pp_module_interface(QOR_WINDOWSBLUETOOTH) RadioEnumerator
	{
	public:

		RadioEnumerator();

		//Bluetooth API path: refreshes the internal lists and returns RadioInfo descriptors
		//carrying the device-side cross-reference; valid while this enumerator is alive.
		std::vector<RadioInfo> EnumerateRadios();

		//Setup API path: a fresh DeviceInfoList of radio device interfaces, moved out -
		//the caller owns it.
		qor::io::win::devices::DeviceInfoList EnumerateDeviceInterfaces();

		//Unified view: both enumerations run fresh, radios matched to device interfaces
		//by address or name into RadioDescriptor values.
		std::vector<RadioDescriptor> CrossReference();

		//Exposes the radio device interface GUID for testing and diagnostics.
		static const qor::GUID* RadioInterfaceGuid();

	private:

		RadioList m_radios;
		qor::io::win::devices::DeviceInfoList m_devices;
	};

}}}} //qor::io::win::bluetooth

#endif //QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOENUMERATOR