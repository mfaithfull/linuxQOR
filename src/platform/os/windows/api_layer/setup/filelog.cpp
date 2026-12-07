// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/filelog.md

//Setup file log entry points of setupapi.dll.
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

    //SetupInitializeFileLogA/W initialises a setup file log and returns its handle; the handle is NULL on
    //failure, so the CheckNonZero contract applies. A/W variants are separate exports; both are wrapped.
    //LogFileName is optional and the SPFILELOG_* flags are passed through verbatim.
    ::HSPFILELOG SetupApi::SetupInitializeFileLogA( PCSTR LogFileName, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInitializeFileLogA );
        CheckReturn< ::HSPFILELOG, CheckNonZero< ::HSPFILELOG > >::TType qResult = Library::Call< ::HSPFILELOG, PCSTR, DWORD >(pFunc, LogFileName, Flags);
        return qResult;
    }

    ::HSPFILELOG SetupApi::SetupInitializeFileLogW( PCWSTR LogFileName, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInitializeFileLogW );
        CheckReturn< ::HSPFILELOG, CheckNonZero< ::HSPFILELOG > >::TType qResult = Library::Call< ::HSPFILELOG, PCWSTR, DWORD >(pFunc, LogFileName, Flags);
        return qResult;
    }

    //SetupTerminateFileLog closes the handle returned by SetupInitializeFileLogA/W. Returns BOOL, checked
    //with BoolCheck. The handle is caller-held and passed through verbatim.
    BOOL SetupApi::SetupTerminateFileLog( ::HSPFILELOG FileLogHandle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupTerminateFileLog );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILELOG >(pFunc, FileLogHandle);
        return bResult;
    }

    //SetupLogFileA/W adds a file operation to a setup file log. A/W variants are separate exports; both are
    //wrapped. Returns BOOL, checked with BoolCheck. LogSectionName, DiskTagfile, DiskDescription and
    //OtherInfo are optional and all parameters are passed through verbatim.
    BOOL SetupApi::SetupLogFileA( ::HSPFILELOG FileLogHandle, PCSTR LogSectionName, PCSTR SourceFilename, PCSTR TargetFilename, DWORD Checksum, PCSTR DiskTagfile, PCSTR DiskDescription, PCSTR OtherInfo, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupLogFileA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILELOG, PCSTR, PCSTR, PCSTR, DWORD, PCSTR, PCSTR, PCSTR, DWORD >(pFunc, FileLogHandle, LogSectionName, SourceFilename, TargetFilename, Checksum, DiskTagfile, DiskDescription, OtherInfo, Flags);
        return bResult;
    }

    BOOL SetupApi::SetupLogFileW( ::HSPFILELOG FileLogHandle, PCWSTR LogSectionName, PCWSTR SourceFilename, PCWSTR TargetFilename, DWORD Checksum, PCWSTR DiskTagfile, PCWSTR DiskDescription, PCWSTR OtherInfo, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupLogFileW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILELOG, PCWSTR, PCWSTR, PCWSTR, DWORD, PCWSTR, PCWSTR, PCWSTR, DWORD >(pFunc, FileLogHandle, LogSectionName, SourceFilename, TargetFilename, Checksum, DiskTagfile, DiskDescription, OtherInfo, Flags);
        return bResult;
    }

    //SetupRemoveFileLogEntryA/W removes a file operation from a setup file log. A/W variants are separate
    //exports; both are wrapped. Returns BOOL, checked with BoolCheck. LogSectionName and TargetFilename are
    //optional and passed through verbatim.
    BOOL SetupApi::SetupRemoveFileLogEntryA( ::HSPFILELOG FileLogHandle, PCSTR LogSectionName, PCSTR TargetFilename )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveFileLogEntryA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILELOG, PCSTR, PCSTR >(pFunc, FileLogHandle, LogSectionName, TargetFilename);
        return bResult;
    }

    BOOL SetupApi::SetupRemoveFileLogEntryW( ::HSPFILELOG FileLogHandle, PCWSTR LogSectionName, PCWSTR TargetFilename )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveFileLogEntryW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILELOG, PCWSTR, PCWSTR >(pFunc, FileLogHandle, LogSectionName, TargetFilename);
        return bResult;
    }

    //SetupQueryFileLogA/W queries one item of a logged file operation into the caller-allocated two-pass
    //DataOut buffer. A/W variants are separate exports; both are wrapped. Returns BOOL, checked with
    //BoolCheck. LogSectionName is optional and RequiredSize is optional.
    BOOL SetupApi::SetupQueryFileLogA( ::HSPFILELOG FileLogHandle, PCSTR LogSectionName, PCSTR TargetFilename, ::SetupFileLogInfo DesiredInfo, PSTR DataOut, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryFileLogA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILELOG, PCSTR, PCSTR, ::SetupFileLogInfo, PSTR, DWORD, PDWORD >(pFunc, FileLogHandle, LogSectionName, TargetFilename, DesiredInfo, DataOut, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupQueryFileLogW( ::HSPFILELOG FileLogHandle, PCWSTR LogSectionName, PCWSTR TargetFilename, ::SetupFileLogInfo DesiredInfo, PWSTR DataOut, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryFileLogW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILELOG, PCWSTR, PCWSTR, ::SetupFileLogInfo, PWSTR, DWORD, PDWORD >(pFunc, FileLogHandle, LogSectionName, TargetFilename, DesiredInfo, DataOut, ReturnBufferSize, RequiredSize);
        return bResult;
    }

}}} //qor::win::api