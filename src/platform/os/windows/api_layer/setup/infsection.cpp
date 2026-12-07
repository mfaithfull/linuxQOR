// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/infsection.md

//INF-section-driven and single-file install entry points of setupapi.dll.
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

    //SetupInstallFromInfSection performs a full INF-section-driven install: registry, files, services and
    //more according to Flags. A/W variants are separate exports; both are wrapped. Returns BOOL, checked
    //with BoolCheck. The optional parameters and the caller-held InfHandle pass through verbatim.
    BOOL SetupApi::SetupInstallFromInfSectionA( ::HWND Owner, ::HINF InfHandle, PCSTR SectionName, UINT Flags, ::HKEY RelativeKeyRoot, PCSTR SourceRootPath, UINT CopyFlags, ::PSP_FILE_CALLBACK_A MsgHandler, ::PVOID Context, ::HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallFromInfSectionA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, ::HINF, PCSTR, UINT, ::HKEY, PCSTR, UINT, ::PSP_FILE_CALLBACK_A, ::PVOID, ::HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, Owner, InfHandle, SectionName, Flags, RelativeKeyRoot, SourceRootPath, CopyFlags, MsgHandler, Context, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    BOOL SetupApi::SetupInstallFromInfSectionW( ::HWND Owner, ::HINF InfHandle, PCWSTR SectionName, UINT Flags, ::HKEY RelativeKeyRoot, PCWSTR SourceRootPath, UINT CopyFlags, ::PSP_FILE_CALLBACK_W MsgHandler, ::PVOID Context, ::HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallFromInfSectionW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, ::HINF, PCWSTR, UINT, ::HKEY, PCWSTR, UINT, ::PSP_FILE_CALLBACK_W, ::PVOID, ::HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, Owner, InfHandle, SectionName, Flags, RelativeKeyRoot, SourceRootPath, CopyFlags, MsgHandler, Context, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupInstallFilesFromInfSection queues the file copy operations listed in an INF section into a file
    //queue. A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //LayoutInfHandle and SourceRootPath are optional and passed through verbatim.
    BOOL SetupApi::SetupInstallFilesFromInfSectionA( ::HINF InfHandle, ::HINF LayoutInfHandle, ::HSPFILEQ FileQueue, PCSTR SectionName, PCSTR SourceRootPath, UINT CopyFlags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallFilesFromInfSectionA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::HINF, ::HSPFILEQ, PCSTR, PCSTR, UINT >(pFunc, InfHandle, LayoutInfHandle, FileQueue, SectionName, SourceRootPath, CopyFlags);
        return bResult;
    }

    BOOL SetupApi::SetupInstallFilesFromInfSectionW( ::HINF InfHandle, ::HINF LayoutInfHandle, ::HSPFILEQ FileQueue, PCWSTR SectionName, PCWSTR SourceRootPath, UINT CopyFlags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallFilesFromInfSectionW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::HINF, ::HSPFILEQ, PCWSTR, PCWSTR, UINT >(pFunc, InfHandle, LayoutInfHandle, FileQueue, SectionName, SourceRootPath, CopyFlags);
        return bResult;
    }

    //SetupInstallServicesFromInfSection installs or removes the services listed in an INF section.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupInstallServicesFromInfSectionA( ::HINF InfHandle, PCSTR SectionName, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallServicesFromInfSectionA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, PCSTR, DWORD >(pFunc, InfHandle, SectionName, Flags);
        return bResult;
    }

    BOOL SetupApi::SetupInstallServicesFromInfSectionW( ::HINF InfHandle, PCWSTR SectionName, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallServicesFromInfSectionW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, PCWSTR, DWORD >(pFunc, InfHandle, SectionName, Flags);
        return bResult;
    }

    //SetupInstallServicesFromInfSectionEx installs or removes the services listed in an INF section, with
    //device information set context and two reserved parameters. A/W variants are separate exports; both are
    //wrapped. Returns BOOL, checked with BoolCheck. DeviceInfoSet, DeviceInfoData and the reserved parameters
    //are optional/caller-held and passed through verbatim.
    BOOL SetupApi::SetupInstallServicesFromInfSectionExA( ::HINF InfHandle, PCSTR SectionName, DWORD Flags, ::HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PVOID Reserved1, ::PVOID Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallServicesFromInfSectionExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, PCSTR, DWORD, ::HDEVINFO, ::PSP_DEVINFO_DATA, ::PVOID, ::PVOID >(pFunc, InfHandle, SectionName, Flags, DeviceInfoSet, DeviceInfoData, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupInstallServicesFromInfSectionExW( ::HINF InfHandle, PCWSTR SectionName, DWORD Flags, ::HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PVOID Reserved1, ::PVOID Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallServicesFromInfSectionExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, PCWSTR, DWORD, ::HDEVINFO, ::PSP_DEVINFO_DATA, ::PVOID, ::PVOID >(pFunc, InfHandle, SectionName, Flags, DeviceInfoSet, DeviceInfoData, Reserved1, Reserved2);
        return bResult;
    }

    //SetupInstallFile installs a single file, optionally resolved through an INF file or context.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //The optional parameters and the caller-held handles pass through verbatim.
    BOOL SetupApi::SetupInstallFileA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR SourceFile, PCSTR SourcePathRoot, PCSTR DestinationName, DWORD CopyStyle, ::PSP_FILE_CALLBACK_A CopyMsgHandler, ::PVOID Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallFileA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCSTR, PCSTR, PCSTR, DWORD, ::PSP_FILE_CALLBACK_A, ::PVOID >(pFunc, InfHandle, InfContext, SourceFile, SourcePathRoot, DestinationName, CopyStyle, CopyMsgHandler, Context);
        return bResult;
    }

    BOOL SetupApi::SetupInstallFileW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR SourceFile, PCWSTR SourcePathRoot, PCWSTR DestinationName, DWORD CopyStyle, ::PSP_FILE_CALLBACK_W CopyMsgHandler, ::PVOID Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallFileW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCWSTR, PCWSTR, PCWSTR, DWORD, ::PSP_FILE_CALLBACK_W, ::PVOID >(pFunc, InfHandle, InfContext, SourceFile, SourcePathRoot, DestinationName, CopyStyle, CopyMsgHandler, Context);
        return bResult;
    }

    //SetupInstallFileEx installs a single file and reports through FileWasInUse whether the destination
    //file was in use. A/W variants are separate exports; both are wrapped. Returns BOOL, checked with
    //BoolCheck. FileWasInUse is caller-allocated; the optional parameters pass through verbatim.
    BOOL SetupApi::SetupInstallFileExA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR SourceFile, PCSTR SourcePathRoot, PCSTR DestinationName, DWORD CopyStyle, ::PSP_FILE_CALLBACK_A CopyMsgHandler, ::PVOID Context, PBOOL FileWasInUse )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallFileExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCSTR, PCSTR, PCSTR, DWORD, ::PSP_FILE_CALLBACK_A, ::PVOID, PBOOL >(pFunc, InfHandle, InfContext, SourceFile, SourcePathRoot, DestinationName, CopyStyle, CopyMsgHandler, Context, FileWasInUse);
        return bResult;
    }

    BOOL SetupApi::SetupInstallFileExW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR SourceFile, PCWSTR SourcePathRoot, PCWSTR DestinationName, DWORD CopyStyle, ::PSP_FILE_CALLBACK_W CopyMsgHandler, ::PVOID Context, PBOOL FileWasInUse )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInstallFileExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, ::PINFCONTEXT, PCWSTR, PCWSTR, PCWSTR, DWORD, ::PSP_FILE_CALLBACK_W, ::PVOID, PBOOL >(pFunc, InfHandle, InfContext, SourceFile, SourcePathRoot, DestinationName, CopyStyle, CopyMsgHandler, Context, FileWasInUse);
        return bResult;
    }

}}} //qor::win::api