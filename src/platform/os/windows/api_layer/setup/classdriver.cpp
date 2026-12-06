// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/classdriver.md

//Class information and driver information list entry points of setupapi.dll. See setup.h for the scope of this library.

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

    //SetupDiBuildDriverInfoList builds a list of drivers associated with a device or class.
    //DriverType takes an SPDIT_* constant: SPDIT_NODRIVER, SPDIT_CLASSDRIVER or SPDIT_COMPATDRIVER.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiBuildDriverInfoList( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiBuildDriverInfoList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD >(pFunc, DeviceInfoSet, DevInfoData, DriverType);
        return bResult;
    }

    //SetupDiDestroyDriverInfoList deletes a driver list.
    //DriverType takes an SPDIT_* constant. No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiDestroyDriverInfoList( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiDestroyDriverInfoList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD >(pFunc, DeviceInfoSet, DevInfoData, DriverType);
        return bResult;
    }

    //SetupDiEnumDriverInfo enumerates the members of a driver list.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiEnumDriverInfoA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType, DWORD MemberIndex, ::PSP_DRVINFO_DATA_A DriverInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiEnumDriverInfoA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, DWORD, ::PSP_DRVINFO_DATA_A >(pFunc, DeviceInfoSet, DevInfoData, DriverType, MemberIndex, DriverInfoData);
        return bResult;
    }

    BOOL SetupApi::SetupDiEnumDriverInfoW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType, DWORD MemberIndex, ::PSP_DRVINFO_DATA_W DriverInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiEnumDriverInfoW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, DWORD, ::PSP_DRVINFO_DATA_W >(pFunc, DeviceInfoSet, DevInfoData, DriverType, MemberIndex, DriverInfoData);
        return bResult;
    }

    //SetupDiGetDriverInfoDetail retrieves driver information detail.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetDriverInfoDetailA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData, ::PSP_DRVINFO_DETAIL_DATA_A DriverInfoDetailData, DWORD DriverInfoDetailDataSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDriverInfoDetailA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_A, ::PSP_DRVINFO_DETAIL_DATA_A, DWORD, PDWORD >(pFunc, DeviceInfoSet, DevInfoData, DriverInfoData, DriverInfoDetailData, DriverInfoDetailDataSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetDriverInfoDetailW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData, ::PSP_DRVINFO_DETAIL_DATA_W DriverInfoDetailData, DWORD DriverInfoDetailDataSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDriverInfoDetailW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_W, ::PSP_DRVINFO_DETAIL_DATA_W, DWORD, PDWORD >(pFunc, DeviceInfoSet, DevInfoData, DriverInfoData, DriverInfoDetailData, DriverInfoDetailDataSize, RequiredSize);
        return bResult;
    }

    //SetupDiClassNameFromGuid retrieves the class name associated with a class GUID.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiClassNameFromGuidA( const ::GUID* ClassGuid, PSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiClassNameFromGuidA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PSTR, DWORD, PDWORD >(pFunc, ClassGuid, ClassName, ClassNameSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiClassNameFromGuidW( const ::GUID* ClassGuid, PWSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiClassNameFromGuidW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PWSTR, DWORD, PDWORD >(pFunc, ClassGuid, ClassName, ClassNameSize, RequiredSize);
        return bResult;
    }

    //SetupDiClassGuidsFromName retrieves the GUIDs associated with the specified class name.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiClassGuidsFromNameA( PCSTR ClassName, ::GUID* ClassGuidArray, DWORD ClassGuidArraySize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiClassGuidsFromNameA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, ::GUID*, DWORD, PDWORD >(pFunc, ClassName, ClassGuidArray, ClassGuidArraySize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiClassGuidsFromNameW( PCWSTR ClassName, ::GUID* ClassGuidArray, DWORD ClassGuidArraySize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiClassGuidsFromNameW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, ::GUID*, DWORD, PDWORD >(pFunc, ClassName, ClassGuidArray, ClassGuidArraySize, RequiredSize);
        return bResult;
    }

    //SetupDiGetClassDescription retrieves the class description associated with a class GUID.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetClassDescriptionA( const ::GUID* ClassGuid, PSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassDescriptionA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PSTR, DWORD, PDWORD >(pFunc, ClassGuid, ClassDescription, ClassDescriptionSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetClassDescriptionW( const ::GUID* ClassGuid, PWSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassDescriptionW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PWSTR, DWORD, PDWORD >(pFunc, ClassGuid, ClassDescription, ClassDescriptionSize, RequiredSize);
        return bResult;
    }

}}} //qor::win::api