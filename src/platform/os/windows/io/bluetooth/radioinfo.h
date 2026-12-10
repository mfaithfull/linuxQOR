// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/radioinfo.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOINFO
#define QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOINFO

#include <cstddef>
#include <string>

#include "src/platform/os/windows/common/structures.h"
#include "src/platform/os/windows/io/devices/deviceinfo.h"

namespace qor { namespace io { namespace win { namespace devices { class DeviceInfoList; } } } }

namespace qor { namespace io { namespace win { namespace bluetooth {

	class RadioList;

	//Non-owning descriptor of one enumerated radio; the record it was returned with
	//is kept by the owning list's .cpp, and this descriptor holds the index into it.
	class qor_pp_module_interface(QOR_WINDOWSBLUETOOTH) RadioInfo
	{
	public:

		RadioInfo() : m_list(nullptr), m_index(0), m_devices(nullptr)
		{
		}

		RadioInfo(RadioList& list, size_t index) : m_list(&list), m_index(index), m_devices(nullptr)
		{
		}

		RadioInfo(RadioList& list, size_t index, devices::DeviceInfoList& deviceList) : m_list(&list), m_index(index), m_devices(&deviceList)
		{
		}

		bool IsNull() const
		{
			return m_list == nullptr;
		}

		size_t Index() const
		{
			return m_index;
		}

		qor::platform::win::BluetoothAddress Address() const;
		std::wstring Name() const;
		unsigned long Class() const;
		unsigned short Manufacturer() const;

		//Device-side access through the cross-referenced DeviceInfo; null/empty when no
		//device list was supplied or no device matches this radio's address or name.
		devices::DeviceInfo GetDeviceInfo() const;
		std::wstring GetInstance() const;
		std::wstring GetDevicePath() const;
		devices::RegProperty GetRegistryProperty(const qor::platform::win::DevPropKey& key) const;

	private:

		RadioList* m_list;
		size_t m_index;
		devices::DeviceInfoList* m_devices;
	};

}}}}//qor::io::win::bluetooth

#endif//QOR_PP_H_OS_WINDOWS_IO_BLUETOOTH_RADIOINFO