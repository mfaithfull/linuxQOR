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
    //Returns FALSE when MemberIndex is beyond the last element - a normal enumeration stop, not an
    //error - so the raw BOOL is returned; a BoolCheck would raise on the normal FALSE.
    BOOL SetupApi::SetupDiEnumDeviceInfo( HDEVINFO DeviceInfoSet, DWORD MemberIndex, ::PSP_DEVINFO_DATA DevInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiEnumDeviceInfo );
        return Library::Call< BOOL, HDEVINFO, DWORD, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, MemberIndex, DevInfoData);
    }

    //SetupDiEnumDeviceInterfaces enumerates device interfaces in a device information set.
    //Returns FALSE past the last interface - a normal enumeration stop, not an error - so the raw
    //BOOL is returned; a BoolCheck would raise on the normal FALSE.
    BOOL SetupApi::SetupDiEnumDeviceInterfaces( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, const ::GUID* InterfaceClassGuid, DWORD MemberIndex, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiEnumDeviceInterfaces );
        return Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, const ::GUID*, DWORD, ::PSP_DEVICE_INTERFACE_DATA >(pFunc, DeviceInfoSet, DevInfoData, InterfaceClassGuid, MemberIndex, DeviceInterfaceData);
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

    //SetupDiGetDeviceInfoListClass retrieves the class GUID of a device information set.
    //Returns BOOL, checked with BoolCheck. ClassGuid is caller-allocated.
    BOOL SetupApi::SetupDiGetDeviceInfoListClass( HDEVINFO DeviceInfoSet, ::LPGUID ClassGuid )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInfoListClass );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::LPGUID >(pFunc, DeviceInfoSet, ClassGuid);
        return bResult;
    }

    //SetupDiGetDeviceInfoListDetail retrieves detail about a device information set.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //The caller allocates the SP_DEVINFO_LIST_DETAIL_DATA_A/W structure and sets cbSize.
    BOOL SetupApi::SetupDiGetDeviceInfoListDetailA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_LIST_DETAIL_DATA_A DeviceInfoSetDetailData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInfoListDetailA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_LIST_DETAIL_DATA_A >(pFunc, DeviceInfoSet, DeviceInfoSetDetailData);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetDeviceInfoListDetailW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_LIST_DETAIL_DATA_W DeviceInfoSetDetailData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInfoListDetailW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_LIST_DETAIL_DATA_W >(pFunc, DeviceInfoSet, DeviceInfoSetDetailData);
        return bResult;
    }

    //SetupDiRegisterDeviceInfo registers a newly created device information element with the PnP manager.
    //CompareProc and CompareContext are the optional duplicate-detection callback pair; DupDeviceInfoData
    //optionally receives the duplicate element found by that callback. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiRegisterDeviceInfo( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Flags, ::PSP_DETSIG_CMPPROC CompareProc, ::PVOID CompareContext, ::PSP_DEVINFO_DATA DupDeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiRegisterDeviceInfo );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, ::PSP_DETSIG_CMPPROC, ::PVOID, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData, Flags, CompareProc, CompareContext, DupDeviceInfoData);
        return bResult;
    }

    //SetupDiCancelDriverInfoSearch cancels a driver information search started by SetupDiBuildDriverInfoList.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiCancelDriverInfoSearch( HDEVINFO DeviceInfoSet )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCancelDriverInfoSearch );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO >(pFunc, DeviceInfoSet);
        return bResult;
    }

    //SetupDiGetSelectedDriver retrieves the selected driver for a device information element.
    //A/W variants are separate exports; both are wrapped. DevInfoData is optional. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetSelectedDriverA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetSelectedDriverA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_A >(pFunc, DeviceInfoSet, DevInfoData, DriverInfoData);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetSelectedDriverW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetSelectedDriverW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_W >(pFunc, DeviceInfoSet, DevInfoData, DriverInfoData);
        return bResult;
    }

    //SetupDiSetSelectedDriver sets the selected driver for a device information element.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetSelectedDriverA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetSelectedDriverA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_A >(pFunc, DeviceInfoSet, DevInfoData, DriverInfoData);
        return bResult;
    }

    BOOL SetupApi::SetupDiSetSelectedDriverW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetSelectedDriverW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_W >(pFunc, DeviceInfoSet, DevInfoData, DriverInfoData);
        return bResult;
    }

    //SetupDiGetSelectedDevice retrieves the device information element selected in a set.
    //DeviceInfoData is caller-allocated; the caller sets cbSize. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetSelectedDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetSelectedDevice );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiSetSelectedDevice marks a device information element as selected in its set.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetSelectedDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetSelectedDevice );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiCallClassInstaller calls the class installer for a device information element.
    //InstallFunction is the DISPE_CLASS_INSTALLER function code; DeviceInfoData is optional.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiCallClassInstaller( ::DI_FUNCTION InstallFunction, HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCallClassInstaller );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::DI_FUNCTION, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, InstallFunction, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiSelectDevice marks a device information element as selected in its set.
    //DeviceInfoData is optional (_Inout_opt_). No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSelectDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSelectDevice );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiSelectBestCompatDrv selects the best compatible driver for a device information element.
    //DeviceInfoData is optional (_Inout_opt_). No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSelectBestCompatDrv( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSelectBestCompatDrv );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiInstallDevice installs a device information element and its devices.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiInstallDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiInstallDevice );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiInstallDriverFiles installs the driver files for a device information element.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiInstallDriverFiles( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiInstallDriverFiles );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiRegisterCoDeviceInstallers registers the co-installers for a device information element.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiRegisterCoDeviceInstallers( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiRegisterCoDeviceInstallers );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiRemoveDevice removes a device information element from its set.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiRemoveDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiRemoveDevice );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiUnremoveDevice cancels a pending removal of a device information element.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiUnremoveDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiUnremoveDevice );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiRestartDevices restarts the devices in a device information set.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiRestartDevices( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiRestartDevices );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiChangeState changes the state of a device information element.
    //No A/W variants. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiChangeState( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiChangeState );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiCreateDevRegKey creates the registry key for a device information element.
    //A/W variants are separate exports; both are wrapped. InfHandle/InfSectionName are optional.
    //Returns HKEY per the SDK despite the Create naming, checked with CheckNonZero.
    HKEY SetupApi::SetupDiCreateDevRegKeyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Scope, DWORD HwProfile, DWORD KeyType, ::HINF InfHandle, PCSTR InfSectionName )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDevRegKeyA );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, DWORD, DWORD, ::HINF, PCSTR >(pFunc, DeviceInfoSet, DeviceInfoData, Scope, HwProfile, KeyType, InfHandle, InfSectionName);
        return hResult;
    }

    HKEY SetupApi::SetupDiCreateDevRegKeyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Scope, DWORD HwProfile, DWORD KeyType, ::HINF InfHandle, PCWSTR InfSectionName )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiCreateDevRegKeyW );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, DWORD, DWORD, ::HINF, PCWSTR >(pFunc, DeviceInfoSet, DeviceInfoData, Scope, HwProfile, KeyType, InfHandle, InfSectionName);
        return hResult;
    }

    //SetupDiOpenDevRegKey opens the registry key for a device information element.
    //Single export. Returns HKEY, checked with CheckNonZero.
    HKEY SetupApi::SetupDiOpenDevRegKey( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Scope, DWORD HwProfile, DWORD KeyType, REGSAM samDesired )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenDevRegKey );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, DWORD, DWORD, REGSAM >(pFunc, DeviceInfoSet, DeviceInfoData, Scope, HwProfile, KeyType, samDesired);
        return hResult;
    }

    //SetupDiDeleteDevRegKey deletes the registry key for a device information element.
    //Single export. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiDeleteDevRegKey( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Scope, DWORD HwProfile, DWORD KeyType )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiDeleteDevRegKey );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, DWORD, DWORD, DWORD >(pFunc, DeviceInfoSet, DeviceInfoData, Scope, HwProfile, KeyType);
        return bResult;
    }

    //SetupDiGetHwProfileList retrieves the list of hardware profiles installed on the system.
    //Single export. Returns BOOL, checked with BoolCheck. HwProfileList is caller-allocated;
    //CurrentlyActiveIndex is an optional out-param receiving the index of the active profile.
    BOOL SetupApi::SetupDiGetHwProfileList( PDWORD HwProfileList, DWORD HwProfileListSize, PDWORD RequiredSize, PDWORD CurrentlyActiveIndex )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetHwProfileList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PDWORD, DWORD, PDWORD, PDWORD >(pFunc, HwProfileList, HwProfileListSize, RequiredSize, CurrentlyActiveIndex);
        return bResult;
    }

    //SetupDiGetHwProfileListEx retrieves the hardware profile list, optionally for a remote machine.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetHwProfileListExA( PDWORD HwProfileList, DWORD HwProfileListSize, PDWORD RequiredSize, PDWORD CurrentlyActiveIndex, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetHwProfileListExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PDWORD, DWORD, PDWORD, PDWORD, PCSTR, ::PVOID >(pFunc, HwProfileList, HwProfileListSize, RequiredSize, CurrentlyActiveIndex, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetHwProfileListExW( PDWORD HwProfileList, DWORD HwProfileListSize, PDWORD RequiredSize, PDWORD CurrentlyActiveIndex, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetHwProfileListExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PDWORD, DWORD, PDWORD, PDWORD, PCWSTR, ::PVOID >(pFunc, HwProfileList, HwProfileListSize, RequiredSize, CurrentlyActiveIndex, MachineName, Reserved);
        return bResult;
    }

    //SetupDiGetHwProfileFriendlyName retrieves the friendly name of a hardware profile.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //FriendlyName is caller-allocated; on ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetHwProfileFriendlyNameA( DWORD HwProfile, PSTR FriendlyName, DWORD FriendlyNameSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetHwProfileFriendlyNameA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PSTR, DWORD, PDWORD >(pFunc, HwProfile, FriendlyName, FriendlyNameSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetHwProfileFriendlyNameW( DWORD HwProfile, PWSTR FriendlyName, DWORD FriendlyNameSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetHwProfileFriendlyNameW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PWSTR, DWORD, PDWORD >(pFunc, HwProfile, FriendlyName, FriendlyNameSize, RequiredSize);
        return bResult;
    }

    //SetupDiGetHwProfileFriendlyNameEx retrieves the friendly name of a hardware profile, optionally for a remote machine.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetHwProfileFriendlyNameExA( DWORD HwProfile, PSTR FriendlyName, DWORD FriendlyNameSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetHwProfileFriendlyNameExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PSTR, DWORD, PDWORD, PCSTR, ::PVOID >(pFunc, HwProfile, FriendlyName, FriendlyNameSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetHwProfileFriendlyNameExW( DWORD HwProfile, PWSTR FriendlyName, DWORD FriendlyNameSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetHwProfileFriendlyNameExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, PWSTR, DWORD, PDWORD, PCWSTR, ::PVOID >(pFunc, HwProfile, FriendlyName, FriendlyNameSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    //SetupDiGetDeviceInstallParams retrieves the device installation parameters for a device information element.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //DeviceInstallParams is caller-allocated; the caller sets cbSize per the SDK contract. DeviceInfoData is optional and passed through verbatim.
    BOOL SetupApi::SetupDiGetDeviceInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DEVINSTALL_PARAMS_A DeviceInstallParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInstallParamsA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DEVINSTALL_PARAMS_A >(pFunc, DeviceInfoSet, DeviceInfoData, DeviceInstallParams);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetDeviceInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DEVINSTALL_PARAMS_W DeviceInstallParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDeviceInstallParamsW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DEVINSTALL_PARAMS_W >(pFunc, DeviceInfoSet, DeviceInfoData, DeviceInstallParams);
        return bResult;
    }

    //SetupDiSetDeviceInstallParams sets the device installation parameters for a device information element.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetDeviceInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DEVINSTALL_PARAMS_A DeviceInstallParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDeviceInstallParamsA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DEVINSTALL_PARAMS_A >(pFunc, DeviceInfoSet, DeviceInfoData, DeviceInstallParams);
        return bResult;
    }

    BOOL SetupApi::SetupDiSetDeviceInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DEVINSTALL_PARAMS_W DeviceInstallParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDeviceInstallParamsW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DEVINSTALL_PARAMS_W >(pFunc, DeviceInfoSet, DeviceInfoData, DeviceInstallParams);
        return bResult;
    }

    //SetupDiGetClassInstallParams retrieves the class installation parameters for a device information element.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //ClassInstallParams is caller-allocated; the caller sets cbSize per the SDK contract. On ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed size.
    BOOL SetupApi::SetupDiGetClassInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_CLASSINSTALL_HEADER ClassInstallParams, DWORD ClassInstallParamsSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassInstallParamsA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_CLASSINSTALL_HEADER, DWORD, PDWORD >(pFunc, DeviceInfoSet, DeviceInfoData, ClassInstallParams, ClassInstallParamsSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetClassInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_CLASSINSTALL_HEADER ClassInstallParams, DWORD ClassInstallParamsSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassInstallParamsW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_CLASSINSTALL_HEADER, DWORD, PDWORD >(pFunc, DeviceInfoSet, DeviceInfoData, ClassInstallParams, ClassInstallParamsSize, RequiredSize);
        return bResult;
    }

    //SetupDiSetClassInstallParams sets the class installation parameters for a device information element.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetClassInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_CLASSINSTALL_HEADER ClassInstallParams, DWORD ClassInstallParamsSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetClassInstallParamsA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_CLASSINSTALL_HEADER, DWORD >(pFunc, DeviceInfoSet, DeviceInfoData, ClassInstallParams, ClassInstallParamsSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiSetClassInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_CLASSINSTALL_HEADER ClassInstallParams, DWORD ClassInstallParamsSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetClassInstallParamsW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_CLASSINSTALL_HEADER, DWORD >(pFunc, DeviceInfoSet, DeviceInfoData, ClassInstallParams, ClassInstallParamsSize);
        return bResult;
    }

    //SetupDiGetDriverInstallParams retrieves the driver installation parameters for a driver information element.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //DriverInstallParams is caller-allocated; the caller sets cbSize per the SDK contract. DriverInfoData is caller-allocated with cbSize set and passed through verbatim.
    BOOL SetupApi::SetupDiGetDriverInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData, ::PSP_DRVINSTALL_PARAMS DriverInstallParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDriverInstallParamsA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_A, ::PSP_DRVINSTALL_PARAMS >(pFunc, DeviceInfoSet, DeviceInfoData, DriverInfoData, DriverInstallParams);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetDriverInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData, ::PSP_DRVINSTALL_PARAMS DriverInstallParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetDriverInstallParamsW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_W, ::PSP_DRVINSTALL_PARAMS >(pFunc, DeviceInfoSet, DeviceInfoData, DriverInfoData, DriverInstallParams);
        return bResult;
    }

    //SetupDiSetDriverInstallParams sets the driver installation parameters for a driver information element.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetDriverInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData, ::PSP_DRVINSTALL_PARAMS DriverInstallParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDriverInstallParamsA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_A, ::PSP_DRVINSTALL_PARAMS >(pFunc, DeviceInfoSet, DeviceInfoData, DriverInfoData, DriverInstallParams);
        return bResult;
    }

    BOOL SetupApi::SetupDiSetDriverInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData, ::PSP_DRVINSTALL_PARAMS DriverInstallParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetDriverInstallParamsW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, ::PSP_DRVINFO_DATA_W, ::PSP_DRVINSTALL_PARAMS >(pFunc, DeviceInfoSet, DeviceInfoData, DriverInfoData, DriverInstallParams);
        return bResult;
    }

    //SetupDiAskForOEMDisk prompts the user for an OEM disk for a device information element.
    //Single export bound with the bare name. Returns BOOL, checked with BoolCheck. DeviceInfoData is optional and passed through verbatim.
    BOOL SetupApi::SetupDiAskForOEMDisk( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiAskForOEMDisk );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiSelectOEMDrv lets the user select an OEM driver for a device information element.
    //Single export bound with the bare name. Returns BOOL, checked with BoolCheck. DeviceInfoData is optional and passed through verbatim.
    BOOL SetupApi::SetupDiSelectOEMDrv( ::HWND hwndParent, HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSelectOEMDrv );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, HDEVINFO, ::PSP_DEVINFO_DATA >(pFunc, hwndParent, DeviceInfoSet, DeviceInfoData);
        return bResult;
    }

    //SetupDiGetActualModelsSection retrieves the actual models section name for an INF context.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //InfSectionWithExt is caller-allocated; on ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed size. Context and AlternatePlatformInfo are caller-held and passed through verbatim.
    BOOL SetupApi::SetupDiGetActualModelsSectionA( ::PINFCONTEXT Context, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetActualModelsSectionA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PINFCONTEXT, ::PSP_ALTPLATFORM_INFO, PSTR, DWORD, PDWORD, ::PVOID >(pFunc, Context, AlternatePlatformInfo, InfSectionWithExt, InfSectionWithExtSize, RequiredSize, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetActualModelsSectionW( ::PINFCONTEXT Context, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PWSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetActualModelsSectionW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PINFCONTEXT, ::PSP_ALTPLATFORM_INFO, PWSTR, DWORD, PDWORD, ::PVOID >(pFunc, Context, AlternatePlatformInfo, InfSectionWithExt, InfSectionWithExtSize, RequiredSize, Reserved);
        return bResult;
    }

    //SetupDiGetActualSectionToInstall retrieves the actual section name to install from an INF section.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //InfSectionWithExt and Extension are caller-allocated; on ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed size. InfHandle is a caller-held handle passed through verbatim.
    BOOL SetupApi::SetupDiGetActualSectionToInstallA( ::HINF InfHandle, PCSTR InfSectionName, PSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, PSTR* Extension )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetActualSectionToInstallA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, PCSTR, PSTR, DWORD, PDWORD, PSTR* >(pFunc, InfHandle, InfSectionName, InfSectionWithExt, InfSectionWithExtSize, RequiredSize, Extension);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetActualSectionToInstallW( ::HINF InfHandle, PCWSTR InfSectionName, PWSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, PWSTR* Extension )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetActualSectionToInstallW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, PCWSTR, PWSTR, DWORD, PDWORD, PWSTR* >(pFunc, InfHandle, InfSectionName, InfSectionWithExt, InfSectionWithExtSize, RequiredSize, Extension);
        return bResult;
    }

    //SetupDiGetActualSectionToInstallEx retrieves the actual section name to install from an INF section, with alternate platform support.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //InfSectionWithExt and Extension are caller-allocated; on ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed size. InfHandle, AlternatePlatformInfo and Reserved are passed through verbatim.
    BOOL SetupApi::SetupDiGetActualSectionToInstallExA( ::HINF InfHandle, PCSTR InfSectionName, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, PSTR* Extension, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetActualSectionToInstallExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, PCSTR, ::PSP_ALTPLATFORM_INFO, PSTR, DWORD, PDWORD, PSTR*, ::PVOID >(pFunc, InfHandle, InfSectionName, AlternatePlatformInfo, InfSectionWithExt, InfSectionWithExtSize, RequiredSize, Extension, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetActualSectionToInstallExW( ::HINF InfHandle, PCWSTR InfSectionName, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PWSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, PWSTR* Extension, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetActualSectionToInstallExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HINF, PCWSTR, ::PSP_ALTPLATFORM_INFO, PWSTR, DWORD, PDWORD, PWSTR*, ::PVOID >(pFunc, InfHandle, InfSectionName, AlternatePlatformInfo, InfSectionWithExt, InfSectionWithExtSize, RequiredSize, Extension, Reserved);
        return bResult;
    }

}}} //qor::win::api