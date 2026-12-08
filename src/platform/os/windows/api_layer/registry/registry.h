// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/registry/registry.md

#ifndef QOR_PP_H_OS_WINDOWS_API_REGISTRY
#define QOR_PP_H_OS_WINDOWS_API_REGISTRY

#include "../kernel/kernel32.h"
#include <windows.h>

namespace qor { namespace win { namespace api {

	class qor_pp_module_interface(QOR_WINAPIREGISTRY) RegistryApi
	{
	public:

		//advapi32.dll registry handle close. The SDK declares RegCloseKey at winreg.h:244 as
		//LSTATUS APIENTRY RegCloseKey(_In_ HKEY hKey); LSTATUS (long) signals success with
		//ERROR_SUCCESS (0), so the check is TSuccessCheck<LSTATUS>, not BoolCheck (D163).
		static LSTATUS RegCloseKey( HKEY hKey );
	};

}}}//qor::win::api

#endif//QOR_PP_H_OS_WINDOWS_API_REGISTRY