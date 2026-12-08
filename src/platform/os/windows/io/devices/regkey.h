// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/regkey.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_REGKEY
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_REGKEY

#include "src/platform/os/windows/common/handles/handle.h"

namespace qor { namespace io { namespace win { namespace devices {

	class qor_pp_module_interface(QOR_WINDOWSDEVICES) RegKey
	{
	public:

		RegKey();
		explicit RegKey(void* h);

		RegKey(const RegKey&) = delete;
		RegKey& operator=(const RegKey&) = delete;

		RegKey(RegKey&& src) noexcept;
		RegKey& operator=(RegKey&& src) noexcept;

		~RegKey();

		void* Detach();

		operator bool() const;
		bool IsNull() const;

		void* ptr() const
		{
			return m_handle.ptr();
		}

		void** pptr()
		{
			return m_handle.pptr();
		}

	private:

		qor::platform::win::PrimitiveHandle m_handle;
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_REGKEY