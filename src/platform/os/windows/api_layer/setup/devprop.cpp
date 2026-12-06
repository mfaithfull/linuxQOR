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

}}} //qor::win::api