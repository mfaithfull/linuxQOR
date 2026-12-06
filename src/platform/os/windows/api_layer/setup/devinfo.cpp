// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/devinfo.md

//Device information set lifecycle, enumeration and element management entry points of setupapi.dll.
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

    //SetupDiGetClassDevs returns a handle to a device information set. The handle is invalid on failure
    //(INVALID_HANDLE_VALUE), so the CheckNonZero contract applies. The function has A/W variants;
    //qor_pp_useswinapiAW resolves to the appropriate variant based on qor_pp_unicode.
    HDEVINFO SetupApi::SetupDiGetClassDevs( const ::GUID* ClassGuid, PCSTR Enumerator, ::HWND hwndParent, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupDiGetClassDevs );
        CheckReturn< HDEVINFO, CheckNonZero< HDEVINFO > >::TType hResult = Library::Call< HDEVINFO, const ::GUID*, PCSTR, ::HWND, DWORD >(pFunc, ClassGuid, Enumerator, hwndParent, Flags);
        return hResult;
    }

    //SetupDiGetClassDevsEx extends SetupDiGetClassDevs with remote machine support. The final parameter is reserved and must be NULL.
    //Returns HDEVINFO, checked with CheckNonZero.
    HDEVINFO SetupApi::SetupDiGetClassDevsEx( const ::GUID* ClassGuid, PCSTR Enumerator, ::HWND hwndParent, DWORD Flags, HDEVINFO DeviceInfoSet, PCSTR MachineName, PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupDiGetClassDevsEx );
        CheckReturn< HDEVINFO, CheckNonZero< HDEVINFO > >::TType hResult = Library::Call< HDEVINFO, const ::GUID*, PCSTR, ::HWND, DWORD, HDEVINFO, PCSTR, PVOID >(pFunc, ClassGuid, Enumerator, hwndParent, Flags, DeviceInfoSet, MachineName, Reserved);
        return hResult;
    }

    //SetupDiCreateDeviceInfoList creates an empty device information set. Returns HDEVINFO, checked with CheckNonZero.
    //This function has no A/W variants - it takes no string parameters.
    HDEVINFO SetupApi::SetupDiCreateDeviceInfoList( const ::GUID* ClassGuid, ::HWND hwndParent )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDeviceInfoList );
        CheckReturn< HDEVINFO, CheckNonZero< HDEVINFO > >::TType hResult = Library::Call< HDEVINFO, const ::GUID*, ::HWND >(pFunc, ClassGuid, hwndParent);
        return hResult;
    }

    //SetupDiCreateDeviceInfoListEx creates an empty device information set on a remote or local computer.
    //The final parameter is reserved and must be NULL. Returns HDEVINFO, checked with CheckNonZero.
    HDEVINFO SetupApi::SetupDiCreateDeviceInfoListEx( const ::GUID* ClassGuid, ::HWND hwndParent, PCSTR MachineName, PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupDiCreateDeviceInfoListEx );
        CheckReturn< HDEVINFO, CheckNonZero< HDEVINFO > >::TType hResult = Library::Call< HDEVINFO, const ::GUID*, ::HWND, PCSTR, PVOID >(pFunc, ClassGuid, hwndParent, MachineName, Reserved);
        return hResult;
    }

    //SetupDiDestroyDeviceInfoList deletes a device information set and frees all associated memory.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiDestroyDeviceInfoList( HDEVINFO DeviceInfoSet )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiDestroyDeviceInfoList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO >(pFunc, DeviceInfoSet);
        return bResult;
    }

    //SetupDiEnumDeviceInfo returns a SP_DEVINFO_DATA structure specifying a device information element.
    //Returns BOOL, checked with BoolCheck. Returns FALSE when MemberIndex is beyond the last element.
    BOOL SetupApi::SetupDiEnumDeviceInfo( HDEVINFO DeviceInfoSet, DWORD MemberIndex, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiEnumDeviceInfo );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, DWORD, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, MemberIndex, DevInfoData);
        return bResult;
    }

    //SetupDiEnumDeviceInterfaces enumerates device interfaces in a device information set.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiEnumDeviceInterfaces( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, const ::GUID* InterfaceClassGuid, DWORD MemberIndex, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiEnumDeviceInterfaces );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, const ::GUID*, DWORD, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DevInfoData, InterfaceClassGuid, MemberIndex, DeviceInterfaceData);
        return bResult;
    }

    //SetupDiCreateDeviceInfo creates a new device information element and adds it to the set.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiCreateDeviceInfoA( HDEVINFO DeviceInfoSet, PCSTR DeviceName, const ::GUID* ClassGuid, PCSTR DeviceDescription, ::HWND hwndParent, DWORD CreationFlags, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDeviceInfoA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, PCSTR, const ::GUID*, PCSTR, ::HWND, DWORD, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceName, ClassGuid, DeviceDescription, hwndParent, CreationFlags, DevInfoData);
        return bResult;
    }

    BOOL SetupApi::SetupDiCreateDeviceInfoW( HDEVINFO DeviceInfoSet, PCWSTR DeviceName, const ::GUID* ClassGuid, PCWSTR DeviceDescription, ::HWND hwndParent, DWORD CreationFlags, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDeviceInfoW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, PCWSTR, const ::GUID*, PCWSTR, ::HWND, DWORD, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceName, ClassGuid, DeviceDescription, hwndParent, CreationFlags, DevInfoData);
        return bResult;
    }

    //SetupDiDeleteDeviceInfo deletes a device information element from a set. Does not delete the actual device.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiDeleteDeviceInfo( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiDeleteDeviceInfo );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DevInfoData);
        return bResult;
    }

    //SetupDiOpenDeviceInfo adds a device information element for a device instance to a set.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiOpenDeviceInfoA( HDEVINFO DeviceInfoSet, PCSTR DeviceInstanceId, ::HWND hwndParent, DWORD Flags, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenDeviceInfoA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, PCSTR, ::HWND, DWORD, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInstanceId, hwndParent, Flags, DevInfoData);
        return bResult;
    }

    BOOL SetupApi::SetupDiOpenDeviceInfoW( HDEVINFO DeviceInfoSet, PCWSTR DeviceInstanceId, ::HWND hwndParent, DWORD Flags, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenDeviceInfoW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, PCWSTR, ::HWND, DWORD, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInstanceId, hwndParent, Flags, DevInfoData);
        return bResult;
    }

}}} //qor::win::api