// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/apilog.md

//API log and thread text log entry points of setupapi.dll.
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

    //SetupOpenLog opens the API log; the export takes one BOOL (whether to erase the log first).
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupOpenLog( BOOL Erase )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupOpenLog );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, BOOL >(pFunc, Erase);
        return bResult;
    }

    //SetupLogErrorA/W writes a message to the API log at a LogSev* severity; the SDK spells the severity
    //parameter as the LogSeverity macro, which is the DWORD typedef at setupapi.h:4901. A/W variants are
    //separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupLogErrorA( LPCSTR MessageString, DWORD Severity )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupLogErrorA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, LPCSTR, DWORD >(pFunc, MessageString, Severity);
        return bResult;
    }

    BOOL SetupApi::SetupLogErrorW( LPCWSTR MessageString, DWORD Severity )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupLogErrorW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, LPCWSTR, DWORD >(pFunc, MessageString, Severity);
        return bResult;
    }

    //SetupCloseLog closes the API log. The export returns VOID, so there is no value to check and
    //Library::voidCall is used rather than Library::Call. The export takes no arguments.
    VOID SetupApi::SetupCloseLog( VOID )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCloseLog );
        Library::voidCall( pFunc );
    }

    //SetupGetThreadLogToken returns the thread's text-log token. The return is an SP_LOG_TOKEN and
    //LOGTOKEN_UNSPECIFIED (0, spapidef.h:39) is a legitimate "unset" value rather than a failure
    //sentinel, so the raw Library::Call pass-through is used with no CheckReturn.
    ::SP_LOG_TOKEN SetupApi::SetupGetThreadLogToken( VOID )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetThreadLogToken );
        return Library::Call< ::SP_LOG_TOKEN >(pFunc);
    }

    //SetupSetThreadLogToken sets the thread's text-log token. The export returns VOID, so
    //Library::voidCall is used rather than Library::Call.
    VOID SetupApi::SetupSetThreadLogToken( ::SP_LOG_TOKEN LogToken )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetThreadLogToken );
        Library::voidCall< ::SP_LOG_TOKEN >(pFunc, LogToken);
    }

    //SetupWriteTextLogInfLine writes one INF line to the thread's text log. The export returns VOID, so
    //Library::voidCall is used rather than Library::Call. InfHandle and Context are passed through verbatim.
    VOID SetupApi::SetupWriteTextLogInfLine( ::SP_LOG_TOKEN LogToken, DWORD Flags, ::HINF InfHandle, ::PINFCONTEXT Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupWriteTextLogInfLine );
        Library::voidCall< ::SP_LOG_TOKEN, DWORD, ::HINF, ::PINFCONTEXT >(pFunc, LogToken, Flags, InfHandle, Context);
    }

}}} //qor::win::api