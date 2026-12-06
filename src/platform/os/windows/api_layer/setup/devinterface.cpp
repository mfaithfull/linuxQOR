// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/devinterface.md

//Device interface management entry points of setupapi.dll. See setup.h for the scope of this library.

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

    //SetupDiGetDeviceInterfaceDetail returns details about a device interface.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetDeviceInterfaceDetailA( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, ::PSP_DEVICE_INTERFACE_DETAIL_DATA_A DeviceInterfaceDetailData, DWORD DeviceInterfaceDetailDataSize, PDWORD RequiredSize, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInterfaceDetailA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, ::PSP_DEVICE_INTERFACE_DETAIL_DATA_A, DWORD, PDWORD, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInterfaceData, DeviceInterfaceDetailData, DeviceInterfaceDetailDataSize, RequiredSize, DevInfoData);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetDeviceInterfaceDetailW( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, ::PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData, DWORD DeviceInterfaceDetailDataSize, PDWORD RequiredSize, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInterfaceDetailW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, ::PSP_DEVICE_INTERFACE_DETAIL_DATA_W, DWORD, PDWORD, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInterfaceData, DeviceInterfaceDetailData, DeviceInterfaceDetailDataSize, RequiredSize, DevInfoData);
        return bResult;
    }

    //SetupDiGetDeviceInterfaceAlias returns an alias of a specified device interface.
    //No A/W variants - takes no string parameters. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetDeviceInterfaceAlias( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, const ::GUID* AliasInterfaceClassGuid, ::PSP_DEVICE_INTERFACE_DATA AliasInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInterfaceAlias );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, const ::GUID*, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DeviceInterfaceData, AliasInterfaceClassGuid, AliasInterfaceData);
        return bResult;
    }

    //SetupDiOpenDeviceInterface retrieves information about a device interface and adds it to the set.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiOpenDeviceInterfaceA( HDEVINFO DeviceInfoSet, PCSTR DevicePath, DWORD Flags, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenDeviceInterfaceA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, PCSTR, DWORD, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DevicePath, Flags, DeviceInterfaceData);
        return bResult;
    }

    BOOL SetupApi::SetupDiOpenDeviceInterfaceW( HDEVINFO DeviceInfoSet, PCWSTR DevicePath, DWORD Flags, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenDeviceInterfaceW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, PCWSTR, DWORD, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DevicePath, Flags, DeviceInterfaceData);
        return bResult;
    }

    //SetupDiCreateDeviceInterface registers a device interface on a local or remote system.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiCreateDeviceInterfaceA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, const ::GUID* InterfaceClassGuid, PCSTR ReferenceString, DWORD Flags, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDeviceInterfaceA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, const ::GUID*, PCSTR, DWORD, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DevInfoData, InterfaceClassGuid, ReferenceString, Flags, DeviceInterfaceData);
        return bResult;
    }

    BOOL SetupApi::SetupDiCreateDeviceInterfaceW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, const ::GUID* InterfaceClassGuid, PCWSTR ReferenceString, DWORD Flags, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDeviceInterfaceW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, const ::GUID*, PCWSTR, DWORD, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DevInfoData, InterfaceClassGuid, ReferenceString, Flags, DeviceInterfaceData);
        return bResult;
    }

    //SetupDiRemoveDeviceInterface removes a registered device interface from the system.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiRemoveDeviceInterface( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiRemoveDeviceInterface );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DeviceInterfaceData);
        return bResult;
    }

    //SetupDiDeleteDeviceInterfaceData deletes a device interface from a device information set.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiDeleteDeviceInterfaceData( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiDeleteDeviceInterfaceData );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DeviceInterfaceData);
        return bResult;
    }

}}} //qor::win::api