// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/deviceinterface.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINTERFACE
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINTERFACE

#include <cstddef>
#include <string>
#include <vector>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/platform/os/windows/common/structures.h"
#include "regkey.h"
#include "types.h"

namespace qor { namespace io { namespace win { namespace devices {

	class DeviceInfoList;
	class InfFile;

	//Non-owning descriptor of one interface of a device; the native struct it was
	//returned with is kept by the owning list's .cpp.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) DeviceInterface
	{
	public:

		DeviceInterface() : m_list(nullptr), m_deviceIndex(0), m_interfaceIndex(0), m_interfaceClassGuid(qor::null_guid)
		{
		}

		DeviceInterface(DeviceInfoList& list, size_t deviceIndex, size_t interfaceIndex, const qor::GUID& interfaceClassGuid) : m_list(&list), m_deviceIndex(deviceIndex), m_interfaceIndex(interfaceIndex), m_interfaceClassGuid(interfaceClassGuid)
		{
		}

		bool IsNull() const
		{
			return m_list == nullptr;
		}

		qor::GUID InterfaceClass() const;
		qor::platform::win::DeviceInterfaceDetail GetDetail() const;

		RegProperty GetProperty(const qor::platform::win::DevPropKey& key) const;
		bool SetProperty(const qor::platform::win::DevPropKey& key, const RegProperty& property, unsigned long flags);
		std::vector<qor::platform::win::DevPropKey> GetPropertyKeys();

		DeviceInterface Alias(const qor::GUID& interfaceClassGuid) const;
		bool SetDefault(unsigned long flags);
		bool Remove();

		RegKey CreateRegKey(unsigned long samDesired);
		//InfFile-taking overload of the create-reg-key wrapper (D158 section 4 closes the D155
		//section 2 deferral): the INF handle and section name pass through instead of NULL.
		//Mutating - compile-verified only, never executed (D151).
		RegKey CreateRegKey(unsigned long samDesired, const InfFile& inf, const std::wstring& infSectionName);
		RegKey OpenRegKey(unsigned long samDesired);
		bool DeleteRegKey();

	private:

		//The owning list's .cpp re-enumerates the descriptor's (device, interface) index pair for
		//the list-side interface verbs (RemoveInterface, DeleteInterfaceData), design §4.1.
		friend class DeviceInfoList;

		DeviceInfoList* m_list;
		size_t m_deviceIndex;
		size_t m_interfaceIndex;
		qor::GUID m_interfaceClassGuid;
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEINTERFACE