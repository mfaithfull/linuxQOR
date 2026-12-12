// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/kernel/sync.md

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "kernel32.h" //kernel32.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

#undef CreateEventEx

namespace qor { namespace win { namespace api {

    HANDLE Kernel32::CreateEventEx(LPSECURITY_ATTRIBUTES lpEventAttributes, LPCWSTR lpName, DWORD dwFlags, DWORD dwDesiredAccess)
    {
        qor_pp_fcontext;
        qor_pp_useswinapiAW(Kernel32, CreateEventEx);
        CheckReturn< HANDLE, HandleNullCheck >::TType h = Library::Call<HANDLE, LPSECURITY_ATTRIBUTES, LPCWSTR, DWORD, DWORD>(pFunc, lpEventAttributes, lpName, dwFlags, dwDesiredAccess);
        return h;
    }

    DWORD Kernel32::WaitForMultipleObjectsEx(DWORD nCount, const void**lpHandles, BOOL bWaitAll, DWORD dwMilliseconds, BOOL bAlertable)
    {
        qor_pp_fcontext;
        qor_pp_useswinapi(Kernel32, WaitForMultipleObjectsEx);

        CheckReturn< DWORD, TCheckFailureValue<DWORD, WAIT_FAILED > >::TType result =
            Library::Call< DWORD, DWORD, const HANDLE*, BOOL, DWORD, BOOL >(
                pFunc, nCount, (const HANDLE*)lpHandles, bWaitAll, dwMilliseconds, bAlertable);

        return result;
    }

}}}//qor::win::api