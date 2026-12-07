// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/sourcelist.md

//Temporary source-list management and disk-prompt entry points of setupapi.dll.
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

    //SetupSetSourceListA/W replaces the temporary source list; the SRCLIST_* flags and the source
    //array pass through verbatim. W variant follows; both are wrapped.
    BOOL SetupApi::SetupSetSourceListA( DWORD Flags, PCSTR* SourceList, UINT SourceCount )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetSourceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PCSTR*, UINT >(pFunc, Flags, SourceList, SourceCount);
        return bResult;
    }

    BOOL SetupApi::SetupSetSourceListW( DWORD Flags, PCWSTR* SourceList, UINT SourceCount )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetSourceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PCWSTR*, UINT >(pFunc, Flags, SourceList, SourceCount);
        return bResult;
    }

    //SetupCancelTemporarySourceList cancels a temporary source list created with SRCLIST_USEDEFAULT;
    //it is this family's single export and takes no arguments.
    BOOL SetupApi::SetupCancelTemporarySourceList( VOID )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCancelTemporarySourceList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL >(pFunc);
        return bResult;
    }

    //SetupAddToSourceListA/W adds one source to the temporary source list. W variant follows; both are wrapped.
    BOOL SetupApi::SetupAddToSourceListA( DWORD Flags, PCSTR Source )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAddToSourceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PCSTR >(pFunc, Flags, Source);
        return bResult;
    }

    BOOL SetupApi::SetupAddToSourceListW( DWORD Flags, PCWSTR Source )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAddToSourceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PCWSTR >(pFunc, Flags, Source);
        return bResult;
    }

    //SetupRemoveFromSourceListA/W removes one source from the temporary source list.
    //W variant follows; both are wrapped.
    BOOL SetupApi::SetupRemoveFromSourceListA( DWORD Flags, PCSTR Source )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveFromSourceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PCSTR >(pFunc, Flags, Source);
        return bResult;
    }

    BOOL SetupApi::SetupRemoveFromSourceListW( DWORD Flags, PCWSTR Source )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveFromSourceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PCWSTR >(pFunc, Flags, Source);
        return bResult;
    }

    //SetupQuerySourceListA/W returns the temporary source list; the returned list is freed by
    //SetupFreeSourceListA/W below. W variant follows; both are wrapped.
    BOOL SetupApi::SetupQuerySourceListA( DWORD Flags, PCSTR** List, PUINT Count )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQuerySourceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PCSTR**, PUINT >(pFunc, Flags, List, Count);
        return bResult;
    }

    BOOL SetupApi::SetupQuerySourceListW( DWORD Flags, PCWSTR** List, PUINT Count )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQuerySourceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PCWSTR**, PUINT >(pFunc, Flags, List, Count);
        return bResult;
    }

    //SetupFreeSourceListA/W frees a list returned by SetupQuerySourceListA/W.
    //W variant follows; both are wrapped.
    BOOL SetupApi::SetupFreeSourceListA( PCSTR** List, UINT Count )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupFreeSourceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR**, UINT >(pFunc, List, Count);
        return bResult;
    }

    BOOL SetupApi::SetupFreeSourceListW( PCWSTR** List, UINT Count )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupFreeSourceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR**, UINT >(pFunc, List, Count);
        return bResult;
    }

    //SetupPromptForDiskA/W prompts the user for a disk; the return is a DPROMPT_* data value
    //(DPROMPT_SUCCESS is 0), zero is legitimate and there is no failure sentinel, so the raw
    //Library::Call pass-through is used with no CheckReturn. W variant follows; both are wrapped.
    UINT SetupApi::SetupPromptForDiskA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR DiskName, PCSTR PathToSource, PCSTR FileSought, PCSTR TagFile, DWORD DiskPromptStyle, PSTR PathBuffer, DWORD PathBufferSize, PDWORD PathRequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupPromptForDiskA );
        return Library::Call< UINT, ::HWND, PCSTR, PCSTR, PCSTR, PCSTR, PCSTR, DWORD, PSTR, DWORD, PDWORD >(pFunc, hwndParent, DialogTitle, DiskName, PathToSource, FileSought, TagFile, DiskPromptStyle, PathBuffer, PathBufferSize, PathRequiredSize);
    }

    UINT SetupApi::SetupPromptForDiskW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR DiskName, PCWSTR PathToSource, PCWSTR FileSought, PCWSTR TagFile, DWORD DiskPromptStyle, PWSTR PathBuffer, DWORD PathBufferSize, PDWORD PathRequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupPromptForDiskW );
        return Library::Call< UINT, ::HWND, PCWSTR, PCWSTR, PCWSTR, PCWSTR, PCWSTR, DWORD, PWSTR, DWORD, PDWORD >(pFunc, hwndParent, DialogTitle, DiskName, PathToSource, FileSought, TagFile, DiskPromptStyle, PathBuffer, PathBufferSize, PathRequiredSize);
    }

}}} //qor::win::api