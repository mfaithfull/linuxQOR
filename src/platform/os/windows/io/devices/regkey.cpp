// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/regkey.md

#include "src/configuration/configuration.h"
#include <windows.h>
#include "regkey.h"
#include "src/platform/os/windows/api_layer/registry/registry.h"

namespace qor { namespace io { namespace win { namespace devices {

	RegKey::RegKey() : m_handle(nullptr)
	{
	}

	RegKey::RegKey(void* h) : m_handle(h)
	{
	}

	RegKey::RegKey(RegKey&& src) noexcept : m_handle(src.m_handle.ptr())
	{
		*src.m_handle.pptr() = nullptr;
	}

	RegKey& RegKey::operator=(RegKey&& src) noexcept
	{
		if (this != &src)
		{
			if (m_handle.ptr() != nullptr)
			{
				qor::win::api::RegistryApi::RegCloseKey(static_cast<HKEY>(m_handle.ptr()));
			}
			*m_handle.pptr() = *src.m_handle.pptr();
			*src.m_handle.pptr() = nullptr;
		}
		return *this;
	}

	RegKey::~RegKey()
	{
		if (m_handle.ptr() != nullptr)
		{
			qor::win::api::RegistryApi::RegCloseKey(static_cast<HKEY>(m_handle.ptr()));
		}
	}

	void* RegKey::Detach()
	{
		void* h = m_handle.ptr();
		*m_handle.pptr() = nullptr;
		return h;
	}

	RegKey::operator bool() const
	{
		return m_handle.ptr() != nullptr;
	}

	bool RegKey::IsNull() const
	{
		return m_handle.ptr() == nullptr;
	}

}}}}//qor::io::win::devices