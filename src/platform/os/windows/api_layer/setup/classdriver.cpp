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

    //SetupDiGetINFClass retrieves the class name and GUID associated with an INF file.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetINFClassA( PCSTR InfName, ::LPGUID ClassGuid, PSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetINFClassA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, ::LPGUID, PSTR, DWORD, PDWORD >(pFunc, InfName, ClassGuid, ClassName, ClassNameSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetINFClassW( PCWSTR InfName, ::LPGUID ClassGuid, PWSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetINFClassW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, ::LPGUID, PWSTR, DWORD, PDWORD >(pFunc, InfName, ClassGuid, ClassName, ClassNameSize, RequiredSize);
        return bResult;
    }

    //SetupDiBuildClassInfoList builds a list of class GUIDs installed on the system.
    //Single export. Returns BOOL, checked with BoolCheck. ClassGuidList is caller-allocated;
    //on failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed GUID count.
    BOOL SetupApi::SetupDiBuildClassInfoList( DWORD Flags, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiBuildClassInfoList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, ::LPGUID, DWORD, PDWORD >(pFunc, Flags, ClassGuidList, ClassGuidListSize, RequiredSize);
        return bResult;
    }

    //SetupDiBuildClassInfoListEx builds a class GUID list, optionally for a remote machine.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiBuildClassInfoListExA( DWORD Flags, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiBuildClassInfoListExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, ::LPGUID, DWORD, PDWORD, PCSTR, ::PVOID >(pFunc, Flags, ClassGuidList, ClassGuidListSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiBuildClassInfoListExW( DWORD Flags, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiBuildClassInfoListExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, DWORD, ::LPGUID, DWORD, PDWORD, PCWSTR, ::PVOID >(pFunc, Flags, ClassGuidList, ClassGuidListSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    //SetupDiGetClassDescriptionEx retrieves the class description, optionally for a remote machine.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetClassDescriptionExA( const ::GUID* ClassGuid, PSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassDescriptionExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PSTR, DWORD, PDWORD, PCSTR, ::PVOID >(pFunc, ClassGuid, ClassDescription, ClassDescriptionSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetClassDescriptionExW( const ::GUID* ClassGuid, PWSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassDescriptionExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PWSTR, DWORD, PDWORD, PCWSTR, ::PVOID >(pFunc, ClassGuid, ClassDescription, ClassDescriptionSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    //SetupDiClassNameFromGuidEx retrieves the class name for a class GUID, optionally for a remote machine.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiClassNameFromGuidExA( const ::GUID* ClassGuid, PSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiClassNameFromGuidExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PSTR, DWORD, PDWORD, PCSTR, ::PVOID >(pFunc, ClassGuid, ClassName, ClassNameSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiClassNameFromGuidExW( const ::GUID* ClassGuid, PWSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiClassNameFromGuidExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PWSTR, DWORD, PDWORD, PCWSTR, ::PVOID >(pFunc, ClassGuid, ClassName, ClassNameSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    //SetupDiClassGuidsFromNameEx retrieves the class GUIDs for a class name, optionally for a remote machine.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //On failure with ERROR_INSUFFICIENT_BUFFER, RequiredSize receives the needed GUID count.
    BOOL SetupApi::SetupDiClassGuidsFromNameExA( PCSTR ClassName, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiClassGuidsFromNameExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, ::LPGUID, DWORD, PDWORD, PCSTR, ::PVOID >(pFunc, ClassName, ClassGuidList, ClassGuidListSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiClassGuidsFromNameExW( PCWSTR ClassName, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiClassGuidsFromNameExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, ::LPGUID, DWORD, PDWORD, PCWSTR, ::PVOID >(pFunc, ClassName, ClassGuidList, ClassGuidListSize, RequiredSize, MachineName, Reserved);
        return bResult;
    }

    //SetupDiInstallClass installs a class from an INF file.
    //A/W variants are separate exports; both are wrapped. FileQueue is an optional file queue handle, passed through verbatim.
    //No A/W stem binding. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiInstallClassA( ::HWND hwndParent, PCSTR InfFileName, DWORD Flags, ::HSPFILEQ FileQueue )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiInstallClassA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, PCSTR, DWORD, ::HSPFILEQ >(pFunc, hwndParent, InfFileName, Flags, FileQueue);
        return bResult;
    }

    BOOL SetupApi::SetupDiInstallClassW( ::HWND hwndParent, PCWSTR InfFileName, DWORD Flags, ::HSPFILEQ FileQueue )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiInstallClassW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, PCWSTR, DWORD, ::HSPFILEQ >(pFunc, hwndParent, InfFileName, Flags, FileQueue);
        return bResult;
    }

    //SetupDiInstallClassEx installs a class from an INF file, optionally targeting an interface class.
    //A/W variants are separate exports; both are wrapped. Reserved1/Reserved2 must be NULL.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiInstallClassExA( ::HWND hwndParent, PCSTR InfFileName, DWORD Flags, ::HSPFILEQ FileQueue, const ::GUID* InterfaceClassGuid, ::PVOID Reserved1, ::PVOID Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiInstallClassExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, PCSTR, DWORD, ::HSPFILEQ, const ::GUID*, ::PVOID, ::PVOID >(pFunc, hwndParent, InfFileName, Flags, FileQueue, InterfaceClassGuid, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupDiInstallClassExW( ::HWND hwndParent, PCWSTR InfFileName, DWORD Flags, ::HSPFILEQ FileQueue, const ::GUID* InterfaceClassGuid, ::PVOID Reserved1, ::PVOID Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiInstallClassExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, PCWSTR, DWORD, ::HSPFILEQ, const ::GUID*, ::PVOID, ::PVOID >(pFunc, hwndParent, InfFileName, Flags, FileQueue, InterfaceClassGuid, Reserved1, Reserved2);
        return bResult;
    }

    //SetupDiOpenClassRegKey opens the registry key for a class.
    //Single export. Returns HKEY, checked with CheckNonZero. ClassGuid is optional (NULL for the machine-wide key).
    HKEY SetupApi::SetupDiOpenClassRegKey( const ::GUID* ClassGuid, REGSAM samDesired )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenClassRegKey );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, const ::GUID*, REGSAM >(pFunc, ClassGuid, samDesired);
        return hResult;
    }

    //SetupDiOpenClassRegKeyEx opens the class installer or interface class registry key, optionally for a remote machine.
    //A/W variants are separate exports; both are wrapped. Returns HKEY, checked with CheckNonZero.
    HKEY SetupApi::SetupDiOpenClassRegKeyExA( const ::GUID* ClassGuid, REGSAM samDesired, DWORD Flags, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenClassRegKeyExA );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, const ::GUID*, REGSAM, DWORD, PCSTR, ::PVOID >(pFunc, ClassGuid, samDesired, Flags, MachineName, Reserved);
        return hResult;
    }

    HKEY SetupApi::SetupDiOpenClassRegKeyExW( const ::GUID* ClassGuid, REGSAM samDesired, DWORD Flags, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiOpenClassRegKeyExW );
        CheckReturn< HKEY, CheckNonZero< HKEY > >::TType hResult = Library::Call< HKEY, const ::GUID*, REGSAM, DWORD, PCWSTR, ::PVOID >(pFunc, ClassGuid, samDesired, Flags, MachineName, Reserved);
        return hResult;
    }

    //SetupDiGetClassPropertyKeys retrieves the property keys supported for a class.
    //Single export. Returns BOOL, checked with BoolCheck. PropertyKeyArray is caller-allocated.
    BOOL SetupApi::SetupDiGetClassPropertyKeys( const ::GUID* ClassGuid, ::DEVPROPKEY* PropertyKeyArray, DWORD PropertyKeyCount, PDWORD RequiredPropertyKeyCount, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassPropertyKeys );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, ::DEVPROPKEY*, DWORD, PDWORD, DWORD >(pFunc, ClassGuid, PropertyKeyArray, PropertyKeyCount, RequiredPropertyKeyCount, Flags);
        return bResult;
    }

    //SetupDiGetClassPropertyKeysExW retrieves the property keys for a class, optionally for a remote machine.
    //Wide-only API; binds the explicit ...W name. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetClassPropertyKeysExW( const ::GUID* ClassGuid, ::DEVPROPKEY* PropertyKeyArray, DWORD PropertyKeyCount, PDWORD RequiredPropertyKeyCount, DWORD Flags, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassPropertyKeysExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, ::DEVPROPKEY*, DWORD, PDWORD, DWORD, PCWSTR, ::PVOID >(pFunc, ClassGuid, PropertyKeyArray, PropertyKeyCount, RequiredPropertyKeyCount, Flags, MachineName, Reserved);
        return bResult;
    }

    //SetupDiGetClassPropertyW retrieves a class property. Wide-only API; binds the explicit ...W name.
    //Returns BOOL, checked with BoolCheck. PropertyBuffer is caller-allocated; on ERROR_INSUFFICIENT_BUFFER,
    //RequiredSize receives the needed buffer size.
    BOOL SetupApi::SetupDiGetClassPropertyW( const ::GUID* ClassGuid, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE* PropertyType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassPropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, const ::DEVPROPKEY*, ::DEVPROPTYPE*, PBYTE, DWORD, PDWORD, DWORD >(pFunc, ClassGuid, PropertyKey, PropertyType, PropertyBuffer, PropertyBufferSize, RequiredSize, Flags);
        return bResult;
    }

    //SetupDiGetClassPropertyExW retrieves a class property, optionally for a remote machine.
    //Wide-only API; binds the explicit ...W name. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetClassPropertyExW( const ::GUID* ClassGuid, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE* PropertyType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, DWORD Flags, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassPropertyExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, const ::DEVPROPKEY*, ::DEVPROPTYPE*, PBYTE, DWORD, PDWORD, DWORD, PCWSTR, ::PVOID >(pFunc, ClassGuid, PropertyKey, PropertyType, PropertyBuffer, PropertyBufferSize, RequiredSize, Flags, MachineName, Reserved);
        return bResult;
    }

    //SetupDiSetClassPropertyW sets a class property. Wide-only API; binds the explicit ...W name.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetClassPropertyW( const ::GUID* ClassGuid, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE PropertyType, const PBYTE PropertyBuffer, DWORD PropertyBufferSize, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetClassPropertyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, const ::DEVPROPKEY*, ::DEVPROPTYPE, const PBYTE, DWORD, DWORD >(pFunc, ClassGuid, PropertyKey, PropertyType, PropertyBuffer, PropertyBufferSize, Flags);
        return bResult;
    }

    //SetupDiSetClassPropertyExW sets a class property, optionally for a remote machine.
    //Wide-only API; binds the explicit ...W name. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiSetClassPropertyExW( const ::GUID* ClassGuid, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE PropertyType, const PBYTE PropertyBuffer, DWORD PropertyBufferSize, DWORD Flags, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiSetClassPropertyExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, const ::DEVPROPKEY*, ::DEVPROPTYPE, const PBYTE, DWORD, DWORD, PCWSTR, ::PVOID >(pFunc, ClassGuid, PropertyKey, PropertyType, PropertyBuffer, PropertyBufferSize, Flags, MachineName, Reserved);
        return bResult;
    }

    //SetupDiLoadClassIcon loads the large icon and mini icon index for a class.
    //Single export. LargeIcon and MiniIconIndex are optional out-params. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiLoadClassIcon( const ::GUID* ClassGuid, ::HICON* LargeIcon, PINT MiniIconIndex )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiLoadClassIcon );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, ::HICON*, PINT >(pFunc, ClassGuid, LargeIcon, MiniIconIndex);
        return bResult;
    }

    //SetupDiLoadDeviceIcon loads the icon for a device information element.
    //Single export. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiLoadDeviceIcon( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, UINT cxIcon, UINT cyIcon, DWORD Flags, ::HICON* hIcon )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiLoadDeviceIcon );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HDEVINFO, ::PSP_DEVINFO_DATA, UINT, UINT, DWORD, ::HICON* >(pFunc, DeviceInfoSet, DeviceInfoData, cxIcon, cyIcon, Flags, hIcon);
        return bResult;
    }

    //SetupDiGetClassBitmapIndex retrieves the index of the class bitmap within the system bitmap.
    //Single export. ClassGuid is optional (NULL for the default class). Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetClassBitmapIndex( const ::GUID* ClassGuid, PINT MiniIconIndex )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassBitmapIndex );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, const ::GUID*, PINT >(pFunc, ClassGuid, MiniIconIndex);
        return bResult;
    }

    //SetupDiGetClassImageList retrieves the class image list for the system.
    //Single export. ClassImageListData is caller-allocated; the caller sets cbSize per the SDK contract.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetClassImageList( ::PSP_CLASSIMAGELIST_DATA ClassImageListData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassImageList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_CLASSIMAGELIST_DATA >(pFunc, ClassImageListData);
        return bResult;
    }

    //SetupDiGetClassImageListEx retrieves the class image list, optionally for a remote machine.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetClassImageListExA( ::PSP_CLASSIMAGELIST_DATA ClassImageListData, PCSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassImageListExA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_CLASSIMAGELIST_DATA, PCSTR, ::PVOID >(pFunc, ClassImageListData, MachineName, Reserved);
        return bResult;
    }

    BOOL SetupApi::SetupDiGetClassImageListExW( ::PSP_CLASSIMAGELIST_DATA ClassImageListData, PCWSTR MachineName, ::PVOID Reserved )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassImageListExW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_CLASSIMAGELIST_DATA, PCWSTR, ::PVOID >(pFunc, ClassImageListData, MachineName, Reserved);
        return bResult;
    }

    //SetupDiGetClassImageIndex retrieves the index of a class image within the class image list.
    //Single export. ClassImageListData is the caller-held structure returned by the list getters.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiGetClassImageIndex( ::PSP_CLASSIMAGELIST_DATA ClassImageListData, const ::GUID* ClassGuid, PINT ImageIndex )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiGetClassImageIndex );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_CLASSIMAGELIST_DATA, const ::GUID*, PINT >(pFunc, ClassImageListData, ClassGuid, ImageIndex);
        return bResult;
    }

    //SetupDiDestroyClassImageList destroys a class image list.
    //Single export. ClassImageListData is the caller-held structure returned by the list getters.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupDiDestroyClassImageList( ::PSP_CLASSIMAGELIST_DATA ClassImageListData )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDiDestroyClassImageList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_CLASSIMAGELIST_DATA >(pFunc, ClassImageListData);
        return bResult;
    }

}}} //qor::win::api