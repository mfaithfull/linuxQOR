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

    //SetupDiInstallDeviceInterfaces installs all device interfaces for a device information element.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiInstallDeviceInterfaces( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiInstallDeviceInterfaces );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiSetDeviceInterfaceDefault marks a device interface as the default for its interface class.
    //Reserved is reserved for future use and must be NULL. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetDeviceInterfaceDefault( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Flags, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDeviceInterfaceDefault );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, DWORD, ::PVOID >(pFunc, DeviceInfoSet, DeviceInterfaceData, Flags, Reserved);
        return bResult;
    }

    //SetupDiCreateDeviceInterfaceRegKey creates the registry key for a device interface.
    //A/W variants are separate exports; both are wrapped. Reserved must be zero. InfHandle/InfSectionName are optional.
    //Returns HKEY per the SDK despite the Create naming, checked with CheckNonZero.
    HKEY SetupApi::SetupDiCreateDeviceInterfaceRegKeyA( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Reserved, REGSAM samDesired, ::HINF InfHandle, PCSTR InfSectionName )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDeviceInterfaceRegKeyA );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, DWORD, REGSAM, ::HINF, PCSTR >(pFunc, DeviceInfoSet, DeviceInterfaceData, Reserved, samDesired, InfHandle, InfSectionName);
        return hResult;
    }

    HKEY SetupApi::SetupDiCreateDeviceInterfaceRegKeyW( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Reserved, REGSAM samDesired, ::HINF InfHandle, PCWSTR InfSectionName )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDeviceInterfaceRegKeyW );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, DWORD, REGSAM, ::HINF, PCWSTR >(pFunc, DeviceInfoSet, DeviceInterfaceData, Reserved, samDesired, InfHandle, InfSectionName);
        return hResult;
    }

    //SetupDiOpenDeviceInterfaceRegKey opens the registry key for a device interface.
    //Single export. Reserved must be zero. Returns HKEY, checked with CheckNonZero.
    HKEY SetupApi::SetupDiOpenDeviceInterfaceRegKey( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Reserved, REGSAM samDesired )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenDeviceInterfaceRegKey );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, DWORD, REGSAM >(pFunc, DeviceInfoSet, DeviceInterfaceData, Reserved, samDesired);
        return hResult;
    }

    //SetupDiDeleteDeviceInterfaceRegKey deletes the registry key for a device interface.
    //Single export. Reserved must be zero. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiDeleteDeviceInterfaceRegKey( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiDeleteDeviceInterfaceRegKey );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, DWORD >(pFunc, DeviceInfoSet, DeviceInterfaceData, Reserved);
        return bResult;
    }

    //SetupDiGetDeviceInterfacePropertyKeys retrieves the property keys supported for a device interface.
    //Single export. Returns BOOL, checked with BoolCheck. PropertyKeyArray is caller-allocated.
    BOOL SetupApi::SetupDiGetDeviceInterfacePropertyKeys( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, ::DEVPROPKEY* PropertyKeyArray, DWORD PropertyKeyCount, PDWORD RequiredPropertyKeyCount, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInterfacePropertyKeys );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, ::DEVPROPKEY*, DWORD, PDWORD, DWORD >(pFunc, DeviceInfoSet, DeviceInterfaceData, PropertyKeyArray, PropertyKeyCount, RequiredPropertyKeyCount, Flags);
        return bResult;
    }

    //SetupDiGetDeviceInterfacePropertyW retrieves a device interface property. Wide-only API; binds the explicit ...W name.
    //Returns BOOL, checked with BoolCheck. PropertyBuffer is caller-allocated; on ERROR_INSUFFICIENT_BUFFER,
    //RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetDeviceInterfacePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE* PropertyType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInterfacePropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, const ::DEVPROPKEY*, ::DEVPROPTYPE*, PBYTE, DWORD, PDWORD, DWORD >(pFunc, DeviceInfoSet, DeviceInterfaceData, PropertyKey, PropertyType, PropertyBuffer, PropertyBufferSize, RequiredSize, Flags);
        return bResult;
    }

    //SetupDiSetDeviceInterfacePropertyW sets a device interface property. Wide-only API; binds the explicit ...W name.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetDeviceInterfacePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE PropertyType, const PBYTE PropertyBuffer, DWORD PropertyBufferSize, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDeviceInterfacePropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVICE_INTERFACE_DATA, const ::DEVPROPKEY*, ::DEVPROPTYPE, const PBYTE, DWORD, DWORD >(pFunc, DeviceInfoSet, DeviceInterfaceData, PropertyKey, PropertyType, PropertyBuffer, PropertyBufferSize, Flags);
        return bResult;
    }

}}} //qor::win::api