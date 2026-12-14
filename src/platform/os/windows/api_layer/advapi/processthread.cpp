// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/advapi/processthread.md

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "src/platform/os/windows/api_layer/kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "adv.h"
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api {

    BOOL AdvAPI::OpenProcessToken(HANDLE ProcessHandle, DWORD DesiredAccess, PHANDLE TokenHandle)
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(advapi32, OpenProcessToken);
        CheckReturn< BOOL, BoolCheck >::TType result = Library::Call<BOOL, HANDLE, DWORD, PHANDLE>(pFunc, ProcessHandle, DesiredAccess, TokenHandle);
        return result;
    }

    BOOL AdvAPI::LookupPrivilegeValue(LPCTSTR lpSystemName, LPCTSTR lpName, PLUID lpLuid)
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(advapi32, LookupPrivilegeValue);
        CheckReturn< BOOL, BoolCheck >::TType result = Library::Call<BOOL, LPCTSTR, LPCTSTR, PLUID >(pFunc, lpSystemName, lpName, lpLuid);
        return result;
    }

    BOOL AdvAPI::AdjustTokenPrivileges(HANDLE TokenHandle, BOOL DisableAllPrivileges, PTOKEN_PRIVILEGES NewState, DWORD BufferLength, PTOKEN_PRIVILEGES PreviousState, PDWORD ReturnLength)
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(advapi32, AdjustTokenPrivileges);
        CheckReturn< BOOL , BoolCheck >::TType result = Library::Call<BOOL, HANDLE, BOOL, PTOKEN_PRIVILEGES, DWORD, PTOKEN_PRIVILEGES, PDWORD>(pFunc, TokenHandle, DisableAllPrivileges, NewState, BufferLength, PreviousState, ReturnLength);
        return result;
    }

}}}//qor::win::api