// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/bluetooth/radiolist.md

#include "src/configuration/configuration.h"

#include <string>
#include <utility>
#include <vector>

#include "radioinfo.h"
#include "radiolist.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/bthprops/radio.h"

namespace qor { namespace io { namespace win { namespace bluetooth {

	//Closes an open HBLUETOOTH_RADIO_FIND session handle and clears it, so the
	//PrimitiveHandle member dies null (its destructor warns on a non-null handle).
	static void CloseFindSession(void** pHandle)
	{
		if (*pHandle != nullptr)
		{
			qor::win::api::BthProps::BluetoothFindRadioClose(*pHandle);
			*pHandle = nullptr;
		}
	}

	RadioList::RadioList()
	{
		::BLUETOOTH_FIND_RADIO_PARAMS findParams{};
		findParams.dwSize = sizeof(findParams);
		HANDLE hRadio = nullptr;
		void* hFind = qor::win::api::BthProps::BluetoothFindFirstRadio(&findParams, &hRadio);
		if (hFind == nullptr)
		{
			//No radios present (ERROR_NO_MORE_ITEMS): an empty list, not a failure.
			return;
		}
		*m_findHandle.pptr() = hFind;
		do
		{
			::BLUETOOTH_RADIO_INFO radioInfo{};
			radioInfo.dwSize = sizeof(radioInfo);
			qor::win::api::BthProps::BluetoothGetRadioInfo(hRadio, &radioInfo);
			RadioInfoData data;
			data.address = radioInfo.address.ullLong;
			data.classOfDevice = radioInfo.ulClassofDevice;
			const size_t maxNameChars = sizeof(radioInfo.szName) / sizeof(radioInfo.szName[0]);
			size_t nameChars = 0;
			while (nameChars < maxNameChars && radioInfo.szName[nameChars] != L'\0')
			{
				++nameChars;
			}
			data.name.assign(radioInfo.szName, nameChars);
			data.manufacturer = radioInfo.manufacturer;
			m_radios.push_back(data);

			HANDLE hNext = nullptr;
			if (qor::win::api::BthProps::BluetoothFindNextRadio(hFind, &hNext) == FALSE)
			{
				break;
			}
			::CloseHandle(hRadio);
			hRadio = hNext;
		} while (true);
		::CloseHandle(hRadio);
	}

	RadioList::~RadioList()
	{
		CloseFindSession(m_findHandle.pptr());
	}

	size_t RadioList::RadioCount() const
	{
		return m_radios.size();
	}

	RadioInfo RadioList::At(size_t index)
	{
		if (index < m_radios.size())
		{
			return RadioInfo(*this, index);
		}
		return RadioInfo();
	}

	RadioList::RadioList(RadioList&& src) noexcept
		: m_findHandle(src.m_findHandle.ptr())
	{
		*src.m_findHandle.pptr() = nullptr;
		m_radios = std::move(src.m_radios);
		src.m_radios.clear();
	}

	RadioList& RadioList::operator=(RadioList&& src) noexcept
	{
		if (this != &src)
		{
			CloseFindSession(m_findHandle.pptr());
			*m_findHandle.pptr() = *src.m_findHandle.pptr();
			*src.m_findHandle.pptr() = nullptr;
			m_radios = std::move(src.m_radios);
			src.m_radios.clear();
		}
		return *this;
	}

	qor::platform::win::BluetoothAddress RadioInfo::Address() const
	{
		if (m_list == nullptr || m_index >= m_list->m_radios.size())
		{
			return 0;
		}
		return m_list->m_radios[m_index].address;
	}

	std::wstring RadioInfo::Name() const
	{
		if (m_list == nullptr || m_index >= m_list->m_radios.size())
		{
			return std::wstring();
		}
		return m_list->m_radios[m_index].name;
	}

	unsigned long RadioInfo::Class() const
	{
		if (m_list == nullptr || m_index >= m_list->m_radios.size())
		{
			return 0;
		}
		return m_list->m_radios[m_index].classOfDevice;
	}

	unsigned short RadioInfo::Manufacturer() const
	{
		if (m_list == nullptr || m_index >= m_list->m_radios.size())
		{
			return 0;
		}
		return m_list->m_radios[m_index].manufacturer;
	}

}}}}//qor::io::win::bluetooth