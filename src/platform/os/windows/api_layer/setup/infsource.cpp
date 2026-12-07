// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/infsource.md

//INF source-file queries, compression info, directory ids and source info entry points of setupapi.dll.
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

    //SetupGetFileCompressionInfoA/W reports the sizes and compression type of a source file. The return
    //is a system error code, NO_ERROR on success, so TSuccessCheck binds. ActualSourceFileName is
    //caller-freed per the SDK contract. W variant follows; both are wrapped.
    DWORD SetupApi::SetupGetFileCompressionInfoA( PCSTR SourceFileName, PSTR* ActualSourceFileName, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetFileCompressionInfoA );
        CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dResult = Library::Call< DWORD, PCSTR, PSTR*, PDWORD, PDWORD, PUINT >(pFunc, SourceFileName, ActualSourceFileName, SourceFileSize, TargetFileSize, CompressionType);
        return dResult;
    }

    DWORD SetupApi::SetupGetFileCompressionInfoW( PCWSTR SourceFileName, PWSTR* ActualSourceFileName, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetFileCompressionInfoW );
        CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dResult = Library::Call< DWORD, PCWSTR, PWSTR*, PDWORD, PDWORD, PUINT >(pFunc, SourceFileName, ActualSourceFileName, SourceFileSize, TargetFileSize, CompressionType);
        return dResult;
    }

    //SetupGetFileCompressionInfoExA/W is the preferred replacement for the pair above and follows the
    //normal BOOL convention, so BoolCheck binds. The actual-source-file-name buffer and its lengths are
    //caller-allocated and pass through verbatim. W variant follows; both are wrapped.
    BOOL SetupApi::SetupGetFileCompressionInfoExA( PCSTR SourceFileName, PSTR ActualSourceFileNameBuffer, DWORD ActualSourceFileNameBufferLen, PDWORD RequiredBufferLen, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetFileCompressionInfoExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, PSTR, DWORD, PDWORD, PDWORD, PDWORD, PUINT >(pFunc, SourceFileName, ActualSourceFileNameBuffer, ActualSourceFileNameBufferLen, RequiredBufferLen, SourceFileSize, TargetFileSize, CompressionType);
        return bResult;
    }

    BOOL SetupApi::SetupGetFileCompressionInfoExW( PCWSTR SourceFileName, PWSTR ActualSourceFileNameBuffer, DWORD ActualSourceFileNameBufferLen, PDWORD RequiredBufferLen, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetFileCompressionInfoExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, PWSTR, DWORD, PDWORD, PDWORD, PDWORD, PUINT >(pFunc, SourceFileName, ActualSourceFileNameBuffer, ActualSourceFileNameBufferLen, RequiredBufferLen, SourceFileSize, TargetFileSize, CompressionType);
        return bResult;
    }

    //SetupDecompressOrCopyFileA/W decompresses or copies a file from an INF source. The return is a
    //system error code, NO_ERROR on success, so TSuccessCheck binds. W variant follows; both are wrapped.
    DWORD SetupApi::SetupDecompressOrCopyFileA( PCSTR SourceFileName, PCSTR TargetFileName, PUINT CompressionType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDecompressOrCopyFileA );
        CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dResult = Library::Call< DWORD, PCSTR, PCSTR, PUINT >(pFunc, SourceFileName, TargetFileName, CompressionType);
        return dResult;
    }

    DWORD SetupApi::SetupDecompressOrCopyFileW( PCWSTR SourceFileName, PCWSTR TargetFileName, PUINT CompressionType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDecompressOrCopyFileW );
        CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dResult = Library::Call< DWORD, PCWSTR, PCWSTR, PUINT >(pFunc, SourceFileName, TargetFileName, CompressionType);
        return dResult;
    }

    //SetupGetSourceFileLocationA/W returns the source id and optionally the path of a file named in an
    //INF section. The return buffer is caller-allocated and follows the SDK two-pass convention.
    //W variant follows; both are wrapped.
    BOOL SetupApi::SetupGetSourceFileLocationA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR FileName, PUINT SourceId, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetSourceFileLocationA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCSTR, PUINT, PSTR, DWORD, PDWORD >(pFunc, InfHandle, InfContext, FileName, SourceId, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupGetSourceFileLocationW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR FileName, PUINT SourceId, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetSourceFileLocationW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCWSTR, PUINT, PWSTR, DWORD, PDWORD >(pFunc, InfHandle, InfContext, FileName, SourceId, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupGetSourceFileSizeA/W returns the size of a source file named in an INF section, rounded to
    //the given factor. W variant follows; both are wrapped.
    BOOL SetupApi::SetupGetSourceFileSizeA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR FileName, PCSTR Section, PDWORD FileSize, UINT RoundingFactor )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetSourceFileSizeA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCSTR, PCSTR, PDWORD, UINT >(pFunc, InfHandle, InfContext, FileName, Section, FileSize, RoundingFactor);
        return bResult;
    }

    BOOL SetupApi::SetupGetSourceFileSizeW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR FileName, PCWSTR Section, PDWORD FileSize, UINT RoundingFactor )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetSourceFileSizeW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCWSTR, PCWSTR, PDWORD, UINT >(pFunc, InfHandle, InfContext, FileName, Section, FileSize, RoundingFactor);
        return bResult;
    }

    //SetupGetTargetPathA/W returns the target path of an INF section, caller-allocated and two-pass.
    //W variant follows; both are wrapped.
    BOOL SetupApi::SetupGetTargetPathA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR Section, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetTargetPathA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCSTR, PSTR, DWORD, PDWORD >(pFunc, InfHandle, InfContext, Section, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupGetTargetPathW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR Section, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetTargetPathW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCWSTR, PWSTR, DWORD, PDWORD >(pFunc, InfHandle, InfContext, Section, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupSetDirectoryIdA/W maps an INF directory id to a path. W variant follows; both are wrapped.
    BOOL SetupApi::SetupSetDirectoryIdA( ::HINF InfHandle, DWORD Id, PCSTR Directory )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetDirectoryIdA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, DWORD, PCSTR >(pFunc, InfHandle, Id, Directory);
        return bResult;
    }

    BOOL SetupApi::SetupSetDirectoryIdW( ::HINF InfHandle, DWORD Id, PCWSTR Directory )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetDirectoryIdW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, DWORD, PCWSTR >(pFunc, InfHandle, Id, Directory);
        return bResult;
    }

    //SetupSetDirectoryIdExA/W is the extended directory-id mapper; its Flags and reserved parameters
    //pass through verbatim. W variant follows; both are wrapped.
    BOOL SetupApi::SetupSetDirectoryIdExA( ::HINF InfHandle, DWORD Id, PCSTR Directory, DWORD Flags, DWORD Reserved1, ::PVOID Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetDirectoryIdExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, DWORD, PCSTR, DWORD, DWORD, ::PVOID >(pFunc, InfHandle, Id, Directory, Flags, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupSetDirectoryIdExW( ::HINF InfHandle, DWORD Id, PCWSTR Directory, DWORD Flags, DWORD Reserved1, ::PVOID Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetDirectoryIdExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, DWORD, PCWSTR, DWORD, DWORD, ::PVOID >(pFunc, InfHandle, Id, Directory, Flags, Reserved1, Reserved2);
        return bResult;
    }

    //SetupGetSourceInfoA/W returns information about a source, caller-allocated and two-pass.
    //W variant follows; both are wrapped.
    BOOL SetupApi::SetupGetSourceInfoA( ::HINF InfHandle, UINT SourceId, UINT InfoDesired, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetSourceInfoA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, UINT, UINT, PSTR, DWORD, PDWORD >(pFunc, InfHandle, SourceId, InfoDesired, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupGetSourceInfoW( ::HINF InfHandle, UINT SourceId, UINT InfoDesired, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetSourceInfoW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, UINT, UINT, PWSTR, DWORD, PDWORD >(pFunc, InfHandle, SourceId, InfoDesired, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

}}} //qor::win::api