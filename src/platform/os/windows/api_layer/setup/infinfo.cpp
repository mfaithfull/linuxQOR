// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/infinfo.md

//INF query, driver store location and INF file list entry points of setupapi.dll.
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

    //SetupGetInfInformation retrieves information about the contents of an INF file. InfSpec may be the file name of an
    //INF or a path to an INF in the driver store; SearchControl is reserved and must be zero. The caller allocates
    //ReturnBuffer and sets ReturnBufferSize; RequiredSize receives the needed size when the buffer is too small.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetInfInformationA( ::LPCVOID InfSpec, DWORD SearchControl, ::PSP_INF_INFORMATION ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetInfInformationA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::LPCVOID, DWORD, ::PSP_INF_INFORMATION, DWORD, PDWORD >(pFunc, InfSpec, SearchControl, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupGetInfInformationW( ::LPCVOID InfSpec, DWORD SearchControl, ::PSP_INF_INFORMATION ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetInfInformationW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::LPCVOID, DWORD, ::PSP_INF_INFORMATION, DWORD, PDWORD >(pFunc, InfSpec, SearchControl, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupQueryInfFileInformation returns the name of the INF file referenced by the given index within an
    //SP_INF_INFORMATION structure as returned by SetupGetInfInformation. The caller allocates ReturnBuffer.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupQueryInfFileInformationA( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryInfFileInformationA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_INF_INFORMATION, UINT, PSTR, DWORD, PDWORD >(pFunc, InfInformation, InfIndex, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupQueryInfFileInformationW( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryInfFileInformationW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_INF_INFORMATION, UINT, PWSTR, DWORD, PDWORD >(pFunc, InfInformation, InfIndex, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupQueryInfOriginalFileInformation retrieves information about the original, unmodified INF file corresponding to
    //the INF file described by InfInformation and InfIndex. AlternatePlatformInfo is optional and may be NULL.
    //The caller allocates the output structure. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupQueryInfOriginalFileInformationA( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, ::PSP_ORIGINAL_FILE_INFO_A OriginalFileInfo )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryInfOriginalFileInformationA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_INF_INFORMATION, UINT, ::PSP_ALTPLATFORM_INFO, ::PSP_ORIGINAL_FILE_INFO_A >(pFunc, InfInformation, InfIndex, AlternatePlatformInfo, OriginalFileInfo);
        return bResult;
    }

    BOOL SetupApi::SetupQueryInfOriginalFileInformationW( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, ::PSP_ORIGINAL_FILE_INFO_W OriginalFileInfo )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryInfOriginalFileInformationW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_INF_INFORMATION, UINT, ::PSP_ALTPLATFORM_INFO, ::PSP_ORIGINAL_FILE_INFO_W >(pFunc, InfInformation, InfIndex, AlternatePlatformInfo, OriginalFileInfo);
        return bResult;
    }

    //SetupQueryInfVersionInformation retrieves a named value from the version information section of the INF file
    //described by InfInformation and InfIndex. Key is optional and may be NULL. The caller allocates ReturnBuffer.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupQueryInfVersionInformationA( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, PCSTR Key, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryInfVersionInformationA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_INF_INFORMATION, UINT, PCSTR, PSTR, DWORD, PDWORD >(pFunc, InfInformation, InfIndex, Key, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupQueryInfVersionInformationW( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, PCWSTR Key, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryInfVersionInformationW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_INF_INFORMATION, UINT, PCWSTR, PWSTR, DWORD, PDWORD >(pFunc, InfInformation, InfIndex, Key, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupGetInfDriverStoreLocation returns the driver store location of the INF file identified by FileName.
    //AlternatePlatformInfo and LocaleName are optional and may be NULL. The caller allocates ReturnBuffer.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetInfDriverStoreLocationA( PCSTR FileName, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PCSTR LocaleName, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetInfDriverStoreLocationA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, ::PSP_ALTPLATFORM_INFO, PCSTR, PSTR, DWORD, PDWORD >(pFunc, FileName, AlternatePlatformInfo, LocaleName, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupGetInfDriverStoreLocationW( PCWSTR FileName, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PCWSTR LocaleName, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetInfDriverStoreLocationW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, ::PSP_ALTPLATFORM_INFO, PCWSTR, PWSTR, DWORD, PDWORD >(pFunc, FileName, AlternatePlatformInfo, LocaleName, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupGetInfPublishedName returns the published name of the INF file found at DriverStoreLocation.
    //The caller allocates ReturnBuffer. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetInfPublishedNameA( PCSTR DriverStoreLocation, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetInfPublishedNameA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, PSTR, DWORD, PDWORD >(pFunc, DriverStoreLocation, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupGetInfPublishedNameW( PCWSTR DriverStoreLocation, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetInfPublishedNameW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, PWSTR, DWORD, PDWORD >(pFunc, DriverStoreLocation, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupGetInfFileList returns the names of the INF files in the specified directory. DirectoryPath may be NULL to
    //search the system INF directory. InfStyle selects which INF files are returned. The caller allocates ReturnBuffer.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetInfFileListA( PCSTR DirectoryPath, DWORD InfStyle, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetInfFileListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, DWORD, PSTR, DWORD, PDWORD >(pFunc, DirectoryPath, InfStyle, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupGetInfFileListW( PCWSTR DirectoryPath, DWORD InfStyle, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetInfFileListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, DWORD, PWSTR, DWORD, PDWORD >(pFunc, DirectoryPath, InfStyle, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

}}} //qor::win::api