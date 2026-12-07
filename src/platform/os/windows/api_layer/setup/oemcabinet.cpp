// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/oemcabinet.md

//OEM INF copy/uninstall, cabinet iteration and reboot prompt entry points of setupapi.dll.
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

    //SetupCopyOEMInf copies an OEM INF file into the driver store. A/W variants are separate exports; both
    //are wrapped. Returns BOOL, checked with BoolCheck. DestinationInfFileName and its component pointer are
    //caller-allocated; on ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed size. The optional
    //parameters pass through verbatim.
    BOOL SetupApi::SetupCopyOEMInfA( PCSTR SourceInfFileName, PCSTR OEMSourceMediaLocation, DWORD OEMSourceMediaType, DWORD CopyStyle, PSTR DestinationInfFileName, DWORD DestinationInfFileNameSize, PDWORD RequiredSize, PSTR* DestinationInfFileNameComponent )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCopyOEMInfA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, PCSTR, DWORD, DWORD, PSTR, DWORD, PDWORD, PSTR* >(pFunc, SourceInfFileName, OEMSourceMediaLocation, OEMSourceMediaType, CopyStyle, DestinationInfFileName, DestinationInfFileNameSize, RequiredSize, DestinationInfFileNameComponent);
        return bResult;
    }

    BOOL SetupApi::SetupCopyOEMInfW( PCWSTR SourceInfFileName, PCWSTR OEMSourceMediaLocation, DWORD OEMSourceMediaType, DWORD CopyStyle, PWSTR DestinationInfFileName, DWORD DestinationInfFileNameSize, PDWORD RequiredSize, PWSTR* DestinationInfFileNameComponent )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCopyOEMInfW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, PCWSTR, DWORD, DWORD, PWSTR, DWORD, PDWORD, PWSTR* >(pFunc, SourceInfFileName, OEMSourceMediaLocation, OEMSourceMediaType, CopyStyle, DestinationInfFileName, DestinationInfFileNameSize, RequiredSize, DestinationInfFileNameComponent);
        return bResult;
    }

    //SetupUninstallOEMInf removes an OEM INF file from the driver store. A/W variants are separate exports;
    //both are wrapped. Returns BOOL, checked with BoolCheck. Reserved is passed through verbatim.
    BOOL SetupApi::SetupUninstallOEMInfA( PCSTR InfFileName, DWORD Flags, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupUninstallOEMInfA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, DWORD, ::PVOID >(pFunc, InfFileName, Flags, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupUninstallOEMInfW( PCWSTR InfFileName, DWORD Flags, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupUninstallOEMInfW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, DWORD, ::PVOID >(pFunc, InfFileName, Flags, Reserved);
        return bResult;
    }

    //SetupUninstallNewlyCopiedInfs removes the INF files that were newly copied into the driver store by a
    //file queue. Single export bound with the bare name. Returns BOOL, checked with BoolCheck.
    //Reserved is passed through verbatim.
    BOOL SetupApi::SetupUninstallNewlyCopiedInfs( ::HSPFILEQ FileQueue, DWORD Flags, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupUninstallNewlyCopiedInfs );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, DWORD, ::PVOID >(pFunc, FileQueue, Flags, Reserved);
        return bResult;
    }

    //SetupIterateCabinet iterates over the files in a cabinet file, reporting through MsgHandler.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //CabinetFile is a path string and Reserved, MsgHandler and Context pass through verbatim.
    BOOL SetupApi::SetupIterateCabinetA( PCSTR CabinetFile, DWORD Reserved, ::PSP_FILE_CALLBACK_A MsgHandler, ::PVOID Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupIterateCabinetA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, DWORD, ::PSP_FILE_CALLBACK_A, ::PVOID >(pFunc, CabinetFile, Reserved, MsgHandler, Context);
        return bResult;
    }

    BOOL SetupApi::SetupIterateCabinetW( PCWSTR CabinetFile, DWORD Reserved, ::PSP_FILE_CALLBACK_W MsgHandler, ::PVOID Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupIterateCabinetW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, DWORD, ::PSP_FILE_CALLBACK_W, ::PVOID >(pFunc, CabinetFile, Reserved, MsgHandler, Context);
        return bResult;
    }

    //SetupPromptReboot prompts the user to reboot to complete pending file operations, returning a
    //combination of SPFILEQ_* flags, or -1 on error; TCheckFailureValue< INT, -1 > is the check that binds
    //(the SetupGetLineCount precedent). FileQueue and Owner are optional and passed through verbatim.
    INT SetupApi::SetupPromptReboot( ::HSPFILEQ FileQueue, ::HWND Owner, BOOL ScanOnly )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupPromptReboot );
        CheckReturn< INT, TCheckFailureValue< INT, -1 > >::TType iResult = Library::Call< INT, ::HSPFILEQ, ::HWND, BOOL >(pFunc, FileQueue, Owner, ScanOnly);
        return iResult;
    }

}}} //qor::win::api