// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/devprop.md

//Device property entry points of setupapi.dll. See setup.h for the scope of this library.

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

    //SetupDiGetDeviceRegistryProperty retrieves a specified Plug and Play device property.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetDeviceRegistryPropertyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceRegistryPropertyA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, PDWORD, PBYTE, DWORD, PDWORD >(pFunc, DeviceInfoSet, DevInfoData, Property, PropertyRegDataType, PropertyBuffer, PropertyBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetDeviceRegistryPropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceRegistryPropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, PDWORD, PBYTE, DWORD, PDWORD >(pFunc, DeviceInfoSet, DevInfoData, Property, PropertyRegDataType, PropertyBuffer, PropertyBufferSize, RequiredSize);
        return bResult;
    }

    //SetupDiSetDeviceRegistryProperty sets a specified Plug and Play device property.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetDeviceRegistryPropertyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, const PBYTE PropertyBuffer, DWORD PropertyBufferSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDeviceRegistryPropertyA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, const PBYTE, DWORD >(pFunc, DeviceInfoSet, DevInfoData, Property, PropertyBuffer, PropertyBufferSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiSetDeviceRegistryPropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, const PBYTE PropertyBuffer, DWORD PropertyBufferSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDeviceRegistryPropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, const PBYTE, DWORD >(pFunc, DeviceInfoSet, DevInfoData, Property, PropertyBuffer, PropertyBufferSize);
        return bResult;
    }

    //SetupDiGetDeviceInstanceId retrieves the device instance ID associated with a device information element.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetDeviceInstanceIdA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, PSTR DeviceInstanceId, DWORD DeviceInstanceIdSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInstanceIdA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, PSTR, DWORD, PDWORD >(pFunc, DeviceInfoSet, DevInfoData, DeviceInstanceId, DeviceInstanceIdSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetDeviceInstanceIdW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, PWSTR DeviceInstanceId, DWORD DeviceInstanceIdSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInstanceIdW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, PWSTR, DWORD, PDWORD >(pFunc, DeviceInfoSet, DevInfoData, DeviceInstanceId, DeviceInstanceIdSize, RequiredSize);
        return bResult;
    }

    //SetupDiGetDevicePropertyKeys retrieves the property keys supported for a device information element.
    //Single export. Returns BOOL, checked with BoolCheck. PropertyKeyArray is caller-allocated.
    BOOL SetupApi::SetupDiGetDevicePropertyKeys( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::DEVPROPKEY* PropertyKeyArray, DWORD PropertyKeyCount, PDWORD RequiredPropertyKeyCount, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDevicePropertyKeys );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::DEVPROPKEY*, DWORD, PDWORD, DWORD >(pFunc, DeviceInfoSet, DeviceInfoData, PropertyKeyArray, PropertyKeyCount, RequiredPropertyKeyCount, Flags);
        return bResult;
    }

    //SetupDiGetDeviceProperty retrieves a device property. Wide-only API; binds the explicit ...W name.
    //Returns BOOL, checked with BoolCheck. PropertyBuffer is caller-allocated; on ERROR_INSUFFICIENT_BUFFER,
    //RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetDevicePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE* PropertyType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDevicePropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, const ::DEVPROPKEY*, ::DEVPROPTYPE*, PBYTE, DWORD, PDWORD, DWORD >(pFunc, DeviceInfoSet, DeviceInfoData, PropertyKey, PropertyType, PropertyBuffer, PropertyBufferSize, RequiredSize, Flags);
        return bResult;
    }

    //SetupDiSetDevicePropertyW sets a device property. Wide-only API; binds the explicit ...W name.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetDevicePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE PropertyType, const PBYTE PropertyBuffer, DWORD PropertyBufferSize, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDevicePropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, const ::DEVPROPKEY*, ::DEVPROPTYPE, const PBYTE, DWORD, DWORD >(pFunc, DeviceInfoSet, DeviceInfoData, PropertyKey, PropertyType, PropertyBuffer, PropertyBufferSize, Flags);
        return bResult;
    }

    //SetupDiGetClassRegistryProperty retrieves a class registry property.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetClassRegistryPropertyA( const ::GUID* ClassGuid, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassRegistryPropertyA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, DWORD, PDWORD, PBYTE, DWORD, PDWORD, PCSTR, ::PVOID >(pFunc, ClassGuid, Property, PropertyRegDataType, PropertyBuffer, PropertyBufferSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetClassRegistryPropertyW( const ::GUID* ClassGuid, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassRegistryPropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, DWORD, PDWORD, PBYTE, DWORD, PDWORD, PCWSTR, ::PVOID >(pFunc, ClassGuid, Property, PropertyRegDataType, PropertyBuffer, PropertyBufferSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    //SetupDiSetClassRegistryProperty sets a class registry property.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetClassRegistryPropertyA( const ::GUID* ClassGuid, DWORD Property, const BYTE* PropertyBuffer, DWORD PropertyBufferSize, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetClassRegistryPropertyA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, DWORD, const BYTE*, DWORD, PCSTR, ::PVOID >(pFunc, ClassGuid, Property, PropertyBuffer, PropertyBufferSize, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiSetClassRegistryPropertyW( const ::GUID* ClassGuid, DWORD Property, const BYTE* PropertyBuffer, DWORD PropertyBufferSize, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetClassRegistryPropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, DWORD, const BYTE*, DWORD, PCWSTR, ::PVOID >(pFunc, ClassGuid, Property, PropertyBuffer, PropertyBufferSize, MachineName, Reserved);
        return bResult;
    }

    //SetupDiGetCustomDeviceProperty retrieves a custom device property by name.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetCustomDevicePropertyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, PCSTR CustomPropertyName, DWORD Flags, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetCustomDevicePropertyA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, PCSTR, DWORD, PDWORD, PBYTE, DWORD, PDWORD >(pFunc, DeviceInfoSet, DeviceInfoData, CustomPropertyName, Flags, PropertyRegDataType, PropertyBuffer, PropertyBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetCustomDevicePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, PCWSTR CustomPropertyName, DWORD Flags, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetCustomDevicePropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, PCWSTR, DWORD, PDWORD, PBYTE, DWORD, PDWORD >(pFunc, DeviceInfoSet, DeviceInfoData, CustomPropertyName, Flags, PropertyRegDataType, PropertyBuffer, PropertyBufferSize, RequiredSize);
        return bResult;
    }

}}} //qor::win::api