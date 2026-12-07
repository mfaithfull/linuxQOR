// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/errdialogs.md

//File-operation error dialog entry points of setupapi.dll.
//See setup.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "setup.h" //setup.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api {

    //SetupCopyErrorA/W displays the copy-error dialog; the return is a DPROMPT_* data value
    //(DPROMPT_SUCCESS is 0), zero is legitimate and there is no failure sentinel, so the raw
    //Library::Call pass-through is used with no CheckReturn. W variant follows; both are wrapped.
    UINT SetupApi::SetupCopyErrorA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR DiskName, PCSTR PathToSource, PCSTR SourceFile, PCSTR TargetPathFile, UINT Win32ErrorCode, DWORD Style, PSTR PathBuffer, DWORD PathBufferSize, PDWORD PathRequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCopyErrorA );
        return Library::Call< UINT, ::HWND, PCSTR, PCSTR, PCSTR, PCSTR, PCSTR, UINT, DWORD, PSTR, DWORD, PDWORD >(pFunc, hwndParent, DialogTitle, DiskName, PathToSource, SourceFile, TargetPathFile, Win32ErrorCode, Style, PathBuffer, PathBufferSize, PathRequiredSize);
    }

    UINT SetupApi::SetupCopyErrorW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR DiskName, PCWSTR PathToSource, PCWSTR SourceFile, PCWSTR TargetPathFile, UINT Win32ErrorCode, DWORD Style, PWSTR PathBuffer, DWORD PathBufferSize, PDWORD PathRequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCopyErrorW );
        return Library::Call< UINT, ::HWND, PCWSTR, PCWSTR, PCWSTR, PCWSTR, PCWSTR, UINT, DWORD, PWSTR, DWORD, PDWORD >(pFunc, hwndParent, DialogTitle, DiskName, PathToSource, SourceFile, TargetPathFile, Win32ErrorCode, Style, PathBuffer, PathBufferSize, PathRequiredSize);
    }

    //SetupRenameErrorA/W displays the rename-error dialog; the DPROMPT_* return binds as a raw
    //pass-through for the same reason as SetupCopyErrorA/W. W variant follows; both are wrapped.
    UINT SetupApi::SetupRenameErrorA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR SourceFile, PCSTR TargetFile, UINT Win32ErrorCode, DWORD Style )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRenameErrorA );
        return Library::Call< UINT, ::HWND, PCSTR, PCSTR, PCSTR, UINT, DWORD >(pFunc, hwndParent, DialogTitle, SourceFile, TargetFile, Win32ErrorCode, Style);
    }

    UINT SetupApi::SetupRenameErrorW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR SourceFile, PCWSTR TargetFile, UINT Win32ErrorCode, DWORD Style )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRenameErrorW );
        return Library::Call< UINT, ::HWND, PCWSTR, PCWSTR, PCWSTR, UINT, DWORD >(pFunc, hwndParent, DialogTitle, SourceFile, TargetFile, Win32ErrorCode, Style);
    }

    //SetupDeleteErrorA/W displays the delete-error dialog; the DPROMPT_* return binds as a raw
    //pass-through for the same reason as SetupCopyErrorA/W. W variant follows; both are wrapped.
    UINT SetupApi::SetupDeleteErrorA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR File, UINT Win32ErrorCode, DWORD Style )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDeleteErrorA );
        return Library::Call< UINT, ::HWND, PCSTR, PCSTR, UINT, DWORD >(pFunc, hwndParent, DialogTitle, File, Win32ErrorCode, Style);
    }

    UINT SetupApi::SetupDeleteErrorW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR File, UINT Win32ErrorCode, DWORD Style )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDeleteErrorW );
        return Library::Call< UINT, ::HWND, PCWSTR, PCWSTR, UINT, DWORD >(pFunc, hwndParent, DialogTitle, File, Win32ErrorCode, Style);
    }

    //SetupBackupErrorA/W displays the backup-error dialog; the DPROMPT_* return binds as a raw
    //pass-through for the same reason as SetupCopyErrorA/W. W variant follows; both are wrapped.
    UINT SetupApi::SetupBackupErrorA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR SourceFile, PCSTR TargetFile, UINT Win32ErrorCode, DWORD Style )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupBackupErrorA );
        return Library::Call< UINT, ::HWND, PCSTR, PCSTR, PCSTR, UINT, DWORD >(pFunc, hwndParent, DialogTitle, SourceFile, TargetFile, Win32ErrorCode, Style);
    }

    UINT SetupApi::SetupBackupErrorW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR SourceFile, PCWSTR TargetFile, UINT Win32ErrorCode, DWORD Style )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupBackupErrorW );
        return Library::Call< UINT, ::HWND, PCWSTR, PCWSTR, PCWSTR, UINT, DWORD >(pFunc, hwndParent, DialogTitle, SourceFile, TargetFile, Win32ErrorCode, Style);
    }

}}} //qor::win::api