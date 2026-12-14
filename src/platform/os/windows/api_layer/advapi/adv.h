// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/advapi/adv.md

#ifndef QOR_PP_H_OS_WINDOWS_API_ADV
#define QOR_PP_H_OS_WINDOWS_API_ADV

#include "src/platform/os/windows/api_layer/kernel/kernel32.h"

#undef LookupPrivilegeValue

namespace qor { namespace win { namespace api {

	class qor_pp_module_interface(QOR_WINAPIADV) AdvAPI
	{
	public:

        static BOOL OpenProcessToken(HANDLE ProcessHandle, DWORD DesiredAccess, PHANDLE TokenHandle);
        static BOOL LookupPrivilegeValue(LPCTSTR lpSystemName, LPCTSTR lpName, PLUID lpLuid);
        static BOOL AdjustTokenPrivileges(HANDLE TokenHandle, BOOL DisableAllPrivileges, PTOKEN_PRIVILEGES NewState, DWORD BufferLength, PTOKEN_PRIVILEGES PreviousState, PDWORD ReturnLength);
    };

}}}//qor::win::api

#endif//QOR_PP_H_OS_WINDOWS_API_ADV
