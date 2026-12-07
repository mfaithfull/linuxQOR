// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/setup.md

#ifndef QOR_PP_H_OS_WINDOWS_API_SETUP
#define QOR_PP_H_OS_WINDOWS_API_SETUP

#include "src/platform/os/windows/api_layer/kernel/kernel32.h"
//The C level prototypes for the setupapi.dll entry points are declared by the Windows SDK in setupapi.h - that header is
//the source of truth for the signatures in this class. The SDK declares all of setupapi.h inside
//WINAPI_FAMILY_PARTITION(WINAPI_PARTITION_DESKTOP).
#include <setupapi.h>

//The two thread text-log writer members below are header-inline (DECISIONS.md D20) and their bodies call
//Library::voidCall, so unlike every other member here they need the call facility at their definition point
//rather than at a TU's use site.
#include "../library.h"


namespace qor { namespace win { namespace api {

	class qor_pp_module_interface(QOR_WINAPISETUP) SetupApi
	{
	public:

		//Device information set lifecycle

		 static HDEVINFO SetupDiGetClassDevs( const ::GUID* ClassGuid, PCSTR Enumerator, ::HWND hwndParent, DWORD Flags );
		 static HDEVINFO SetupDiGetClassDevsEx( const ::GUID* ClassGuid, PCSTR Enumerator, ::HWND hwndParent, DWORD Flags, HDEVINFO DeviceInfoSet, PCSTR MachineName, PVOID Reserved );
		 static HDEVINFO SetupDiCreateDeviceInfoList( const ::GUID* ClassGuid, ::HWND hwndParent );
		 static HDEVINFO SetupDiCreateDeviceInfoListEx( const ::GUID* ClassGuid, ::HWND hwndParent, PCSTR MachineName, PVOID Reserved );
		 static BOOL SetupDiDestroyDeviceInfoList( HDEVINFO DeviceInfoSet );

		//Device enumeration

		 static BOOL SetupDiEnumDeviceInfo( HDEVINFO DeviceInfoSet, DWORD MemberIndex, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiEnumDeviceInterfaces( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, const ::GUID* InterfaceClassGuid, DWORD MemberIndex, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData );

		//Device information list queries

		 static BOOL SetupDiGetDeviceInfoListClass( HDEVINFO DeviceInfoSet, ::LPGUID ClassGuid );
		 static BOOL SetupDiGetDeviceInfoListDetailA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_LIST_DETAIL_DATA_A DeviceInfoSetDetailData );
		 static BOOL SetupDiGetDeviceInfoListDetailW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_LIST_DETAIL_DATA_W DeviceInfoSetDetailData );

		//Device information element management

		 static BOOL SetupDiCreateDeviceInfoA( HDEVINFO DeviceInfoSet, PCSTR DeviceName, const ::GUID* ClassGuid, PCSTR DeviceDescription, ::HWND hwndParent, DWORD CreationFlags, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiCreateDeviceInfoW( HDEVINFO DeviceInfoSet, PCWSTR DeviceName, const ::GUID* ClassGuid, PCWSTR DeviceDescription, ::HWND hwndParent, DWORD CreationFlags, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiDeleteDeviceInfo( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiOpenDeviceInfoA( HDEVINFO DeviceInfoSet, PCSTR DeviceInstanceId, ::HWND hwndParent, DWORD Flags, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiOpenDeviceInfoW( HDEVINFO DeviceInfoSet, PCWSTR DeviceInstanceId, ::HWND hwndParent, DWORD Flags, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiRegisterDeviceInfo( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Flags, ::PSP_DETSIG_CMPPROC CompareProc, ::PVOID CompareContext, ::PSP_DEVINFO_DATA DupDeviceInfoData );
		 static BOOL SetupDiCancelDriverInfoSearch( HDEVINFO DeviceInfoSet );

		//Device properties

		 static BOOL SetupDiGetDeviceRegistryPropertyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetDeviceRegistryPropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize );
		 static BOOL SetupDiSetDeviceRegistryPropertyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, const PBYTE PropertyBuffer, DWORD PropertyBufferSize );
		 static BOOL SetupDiSetDeviceRegistryPropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, const PBYTE PropertyBuffer, DWORD PropertyBufferSize );
		 static BOOL SetupDiGetDeviceInstanceIdA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, PSTR DeviceInstanceId, DWORD DeviceInstanceIdSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetDeviceInstanceIdW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, PWSTR DeviceInstanceId, DWORD DeviceInstanceIdSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetDevicePropertyKeys( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::DEVPROPKEY* PropertyKeyArray, DWORD PropertyKeyCount, PDWORD RequiredPropertyKeyCount, DWORD Flags );
		 static BOOL SetupDiGetDevicePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE* PropertyType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, DWORD Flags );
		 static BOOL SetupDiSetDevicePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE PropertyType, const PBYTE PropertyBuffer, DWORD PropertyBufferSize, DWORD Flags );

		//Device interface management

		 static BOOL SetupDiGetDeviceInterfaceDetailA( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, ::PSP_DEVICE_INTERFACE_DETAIL_DATA_A DeviceInterfaceDetailData, DWORD DeviceInterfaceDetailDataSize, PDWORD RequiredSize, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiGetDeviceInterfaceDetailW( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, ::PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData, DWORD DeviceInterfaceDetailDataSize, PDWORD RequiredSize, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiGetDeviceInterfaceAlias( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, const ::GUID* AliasInterfaceClassGuid, ::PSP_DEVICE_INTERFACE_DATA AliasInterfaceData );
		 static BOOL SetupDiOpenDeviceInterfaceA( HDEVINFO DeviceInfoSet, PCSTR DevicePath, DWORD Flags, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData );
		 static BOOL SetupDiOpenDeviceInterfaceW( HDEVINFO DeviceInfoSet, PCWSTR DevicePath, DWORD Flags, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData );
		 static BOOL SetupDiCreateDeviceInterfaceA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, const ::GUID* InterfaceClassGuid, PCSTR ReferenceString, DWORD Flags, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData );
		 static BOOL SetupDiCreateDeviceInterfaceW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, const ::GUID* InterfaceClassGuid, PCWSTR ReferenceString, DWORD Flags, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData );
		 static BOOL SetupDiRemoveDeviceInterface( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData );
		 static BOOL SetupDiDeleteDeviceInterfaceData( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData );
		 static BOOL SetupDiInstallDeviceInterfaces( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiSetDeviceInterfaceDefault( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Flags, ::PVOID Reserved );

		//Device interface registry keys

		 static HKEY SetupDiCreateDeviceInterfaceRegKeyA( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Reserved, REGSAM samDesired, ::HINF InfHandle, PCSTR InfSectionName );
		 static HKEY SetupDiCreateDeviceInterfaceRegKeyW( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Reserved, REGSAM samDesired, ::HINF InfHandle, PCWSTR InfSectionName );
		 static HKEY SetupDiOpenDeviceInterfaceRegKey( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Reserved, REGSAM samDesired );
		 static BOOL SetupDiDeleteDeviceInterfaceRegKey( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, DWORD Reserved );
		 static BOOL SetupDiGetDeviceInterfacePropertyKeys( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, ::DEVPROPKEY* PropertyKeyArray, DWORD PropertyKeyCount, PDWORD RequiredPropertyKeyCount, DWORD Flags );
		 static BOOL SetupDiGetDeviceInterfacePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE* PropertyType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, DWORD Flags );
		 static BOOL SetupDiSetDeviceInterfacePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVICE_INTERFACE_DATA DeviceInterfaceData, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE PropertyType, const PBYTE PropertyBuffer, DWORD PropertyBufferSize, DWORD Flags );

		//Driver information list

		 static BOOL SetupDiBuildDriverInfoList( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType );
		 static BOOL SetupDiDestroyDriverInfoList( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType );
		 static BOOL SetupDiEnumDriverInfoA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType, DWORD MemberIndex, ::PSP_DRVINFO_DATA_A DriverInfoData );
		 static BOOL SetupDiEnumDriverInfoW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType, DWORD MemberIndex, ::PSP_DRVINFO_DATA_W DriverInfoData );
		 static BOOL SetupDiGetDriverInfoDetailA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData, ::PSP_DRVINFO_DETAIL_DATA_A DriverInfoDetailData, DWORD DriverInfoDetailDataSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetDriverInfoDetailW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData, ::PSP_DRVINFO_DETAIL_DATA_W DriverInfoDetailData, DWORD DriverInfoDetailDataSize, PDWORD RequiredSize );

		//Selected device and driver

		 static BOOL SetupDiGetSelectedDriverA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData );
		 static BOOL SetupDiGetSelectedDriverW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData );
		 static BOOL SetupDiSetSelectedDriverA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData );
		 static BOOL SetupDiSetSelectedDriverW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData );
		 static BOOL SetupDiGetSelectedDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiSetSelectedDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );

		//Class installer and device install/state

		 static BOOL SetupDiCallClassInstaller( ::DI_FUNCTION InstallFunction, HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiSelectDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiSelectBestCompatDrv( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiInstallDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiInstallDriverFiles( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiRegisterCoDeviceInstallers( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiRemoveDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiUnremoveDevice( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiRestartDevices( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiChangeState( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );

		//Device registry keys

		 static HKEY SetupDiCreateDevRegKeyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Scope, DWORD HwProfile, DWORD KeyType, ::HINF InfHandle, PCSTR InfSectionName );
		 static HKEY SetupDiCreateDevRegKeyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Scope, DWORD HwProfile, DWORD KeyType, ::HINF InfHandle, PCWSTR InfSectionName );
		 static HKEY SetupDiOpenDevRegKey( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Scope, DWORD HwProfile, DWORD KeyType, REGSAM samDesired );
		 static BOOL SetupDiDeleteDevRegKey( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, DWORD Scope, DWORD HwProfile, DWORD KeyType );

		//Class information

		 static BOOL SetupDiClassNameFromGuidA( const ::GUID* ClassGuid, PSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize );
		 static BOOL SetupDiClassNameFromGuidW( const ::GUID* ClassGuid, PWSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize );
		 static BOOL SetupDiClassGuidsFromNameA( PCSTR ClassName, ::GUID* ClassGuidArray, DWORD ClassGuidArraySize, PDWORD RequiredSize );
		 static BOOL SetupDiClassGuidsFromNameW( PCWSTR ClassName, ::GUID* ClassGuidArray, DWORD ClassGuidArraySize, PDWORD RequiredSize );
		 static BOOL SetupDiGetClassDescriptionA( const ::GUID* ClassGuid, PSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetClassDescriptionW( const ::GUID* ClassGuid, PWSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize );

		//INF class lookup and class information list

		 static BOOL SetupDiGetINFClassA( PCSTR InfName, ::LPGUID ClassGuid, PSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetINFClassW( PCWSTR InfName, ::LPGUID ClassGuid, PWSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize );
		 static BOOL SetupDiBuildClassInfoList( DWORD Flags, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize );
		 static BOOL SetupDiBuildClassInfoListExA( DWORD Flags, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiBuildClassInfoListExW( DWORD Flags, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved );

		//Class information Ex (machine-qualified)

		 static BOOL SetupDiGetClassDescriptionExA( const ::GUID* ClassGuid, PSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetClassDescriptionExW( const ::GUID* ClassGuid, PWSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiClassNameFromGuidExA( const ::GUID* ClassGuid, PSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiClassNameFromGuidExW( const ::GUID* ClassGuid, PWSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiClassGuidsFromNameExA( PCSTR ClassName, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiClassGuidsFromNameExW( PCWSTR ClassName, ::LPGUID ClassGuidList, DWORD ClassGuidListSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved );

		//Class install and class registry keys

		 static BOOL SetupDiInstallClassA( ::HWND hwndParent, PCSTR InfFileName, DWORD Flags, ::HSPFILEQ FileQueue );
		 static BOOL SetupDiInstallClassW( ::HWND hwndParent, PCWSTR InfFileName, DWORD Flags, ::HSPFILEQ FileQueue );
		 static BOOL SetupDiInstallClassExA( ::HWND hwndParent, PCSTR InfFileName, DWORD Flags, ::HSPFILEQ FileQueue, const ::GUID* InterfaceClassGuid, ::PVOID Reserved1, ::PVOID Reserved2 );
		 static BOOL SetupDiInstallClassExW( ::HWND hwndParent, PCWSTR InfFileName, DWORD Flags, ::HSPFILEQ FileQueue, const ::GUID* InterfaceClassGuid, ::PVOID Reserved1, ::PVOID Reserved2 );
		 static HKEY SetupDiOpenClassRegKey( const ::GUID* ClassGuid, REGSAM samDesired );
		 static HKEY SetupDiOpenClassRegKeyExA( const ::GUID* ClassGuid, REGSAM samDesired, DWORD Flags, PCSTR MachineName, ::PVOID Reserved );
		 static HKEY SetupDiOpenClassRegKeyExW( const ::GUID* ClassGuid, REGSAM samDesired, DWORD Flags, PCWSTR MachineName, ::PVOID Reserved );

		//Class property

		 static BOOL SetupDiGetClassPropertyKeys( const ::GUID* ClassGuid, ::DEVPROPKEY* PropertyKeyArray, DWORD PropertyKeyCount, PDWORD RequiredPropertyKeyCount, DWORD Flags );
		 static BOOL SetupDiGetClassPropertyKeysExW( const ::GUID* ClassGuid, ::DEVPROPKEY* PropertyKeyArray, DWORD PropertyKeyCount, PDWORD RequiredPropertyKeyCount, DWORD Flags, PCWSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetClassPropertyW( const ::GUID* ClassGuid, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE* PropertyType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, DWORD Flags );
		 static BOOL SetupDiGetClassPropertyExW( const ::GUID* ClassGuid, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE* PropertyType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, DWORD Flags, PCWSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiSetClassPropertyW( const ::GUID* ClassGuid, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE PropertyType, const PBYTE PropertyBuffer, DWORD PropertyBufferSize, DWORD Flags );
		 static BOOL SetupDiSetClassPropertyExW( const ::GUID* ClassGuid, const ::DEVPROPKEY* PropertyKey, ::DEVPROPTYPE PropertyType, const PBYTE PropertyBuffer, DWORD PropertyBufferSize, DWORD Flags, PCWSTR MachineName, ::PVOID Reserved );

		//Class registry and custom device property

		 static BOOL SetupDiGetClassRegistryPropertyA( const ::GUID* ClassGuid, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetClassRegistryPropertyW( const ::GUID* ClassGuid, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiSetClassRegistryPropertyA( const ::GUID* ClassGuid, DWORD Property, const BYTE* PropertyBuffer, DWORD PropertyBufferSize, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiSetClassRegistryPropertyW( const ::GUID* ClassGuid, DWORD Property, const BYTE* PropertyBuffer, DWORD PropertyBufferSize, PCWSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetCustomDevicePropertyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, PCSTR CustomPropertyName, DWORD Flags, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetCustomDevicePropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, PCWSTR CustomPropertyName, DWORD Flags, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize );

		//Hardware profile

		 static BOOL SetupDiGetHwProfileList( PDWORD HwProfileList, DWORD HwProfileListSize, PDWORD RequiredSize, PDWORD CurrentlyActiveIndex );
		 static BOOL SetupDiGetHwProfileListExA( PDWORD HwProfileList, DWORD HwProfileListSize, PDWORD RequiredSize, PDWORD CurrentlyActiveIndex, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetHwProfileListExW( PDWORD HwProfileList, DWORD HwProfileListSize, PDWORD RequiredSize, PDWORD CurrentlyActiveIndex, PCWSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetHwProfileFriendlyNameA( DWORD HwProfile, PSTR FriendlyName, DWORD FriendlyNameSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetHwProfileFriendlyNameW( DWORD HwProfile, PWSTR FriendlyName, DWORD FriendlyNameSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetHwProfileFriendlyNameExA( DWORD HwProfile, PSTR FriendlyName, DWORD FriendlyNameSize, PDWORD RequiredSize, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetHwProfileFriendlyNameExW( DWORD HwProfile, PWSTR FriendlyName, DWORD FriendlyNameSize, PDWORD RequiredSize, PCWSTR MachineName, ::PVOID Reserved );

		//Class icon and image list

		 static BOOL SetupDiLoadClassIcon( const ::GUID* ClassGuid, ::HICON* LargeIcon, PINT MiniIconIndex );
		 static BOOL SetupDiLoadDeviceIcon( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, UINT cxIcon, UINT cyIcon, DWORD Flags, ::HICON* hIcon );
		 static BOOL SetupDiGetClassBitmapIndex( const ::GUID* ClassGuid, PINT MiniIconIndex );
		 static BOOL SetupDiGetClassImageList( ::PSP_CLASSIMAGELIST_DATA ClassImageListData );
		 static BOOL SetupDiGetClassImageListExA( ::PSP_CLASSIMAGELIST_DATA ClassImageListData, PCSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetClassImageListExW( ::PSP_CLASSIMAGELIST_DATA ClassImageListData, PCWSTR MachineName, ::PVOID Reserved );
		 static BOOL SetupDiGetClassImageIndex( ::PSP_CLASSIMAGELIST_DATA ClassImageListData, const ::GUID* ClassGuid, PINT ImageIndex );
		 static BOOL SetupDiDestroyClassImageList( ::PSP_CLASSIMAGELIST_DATA ClassImageListData );

		//Device install params

		 static BOOL SetupDiGetDeviceInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DEVINSTALL_PARAMS_A DeviceInstallParams );
		 static BOOL SetupDiGetDeviceInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DEVINSTALL_PARAMS_W DeviceInstallParams );
		 static BOOL SetupDiSetDeviceInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DEVINSTALL_PARAMS_A DeviceInstallParams );
		 static BOOL SetupDiSetDeviceInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DEVINSTALL_PARAMS_W DeviceInstallParams );

		//Class install params

		 static BOOL SetupDiGetClassInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_CLASSINSTALL_HEADER ClassInstallParams, DWORD ClassInstallParamsSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetClassInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_CLASSINSTALL_HEADER ClassInstallParams, DWORD ClassInstallParamsSize, PDWORD RequiredSize );
		 static BOOL SetupDiSetClassInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_CLASSINSTALL_HEADER ClassInstallParams, DWORD ClassInstallParamsSize );
		 static BOOL SetupDiSetClassInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_CLASSINSTALL_HEADER ClassInstallParams, DWORD ClassInstallParamsSize );

		//Driver install params

		 static BOOL SetupDiGetDriverInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData, ::PSP_DRVINSTALL_PARAMS DriverInstallParams );
		 static BOOL SetupDiGetDriverInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData, ::PSP_DRVINSTALL_PARAMS DriverInstallParams );
		 static BOOL SetupDiSetDriverInstallParamsA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData, ::PSP_DRVINSTALL_PARAMS DriverInstallParams );
		 static BOOL SetupDiSetDriverInstallParamsW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData, ::PSP_DRVINSTALL_PARAMS DriverInstallParams );

		//OEM disk and driver

		 static BOOL SetupDiAskForOEMDisk( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupDiSelectOEMDrv( ::HWND hwndParent, HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );

		//Actual models and section

		 static BOOL SetupDiGetActualModelsSectionA( ::PINFCONTEXT Context, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, ::PVOID Reserved );
		 static BOOL SetupDiGetActualModelsSectionW( ::PINFCONTEXT Context, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PWSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, ::PVOID Reserved );
		 static BOOL SetupDiGetActualSectionToInstallA( ::HINF InfHandle, PCSTR InfSectionName, PSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, PSTR* Extension );
		 static BOOL SetupDiGetActualSectionToInstallW( ::HINF InfHandle, PCWSTR InfSectionName, PWSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, PWSTR* Extension );
		 static BOOL SetupDiGetActualSectionToInstallExA( ::HINF InfHandle, PCSTR InfSectionName, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, PSTR* Extension, ::PVOID Reserved );
		 static BOOL SetupDiGetActualSectionToInstallExW( ::HINF InfHandle, PCWSTR InfSectionName, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PWSTR InfSectionWithExt, DWORD InfSectionWithExtSize, PDWORD RequiredSize, PWSTR* Extension, ::PVOID Reserved );

		//INF query and driver store information

		 static BOOL SetupGetInfInformationA( ::LPCVOID InfSpec, DWORD SearchControl, ::PSP_INF_INFORMATION ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetInfInformationW( ::LPCVOID InfSpec, DWORD SearchControl, ::PSP_INF_INFORMATION ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupQueryInfFileInformationA( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupQueryInfFileInformationW( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupQueryInfOriginalFileInformationA( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, ::PSP_ORIGINAL_FILE_INFO_A OriginalFileInfo );
		 static BOOL SetupQueryInfOriginalFileInformationW( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, ::PSP_ORIGINAL_FILE_INFO_W OriginalFileInfo );
		 static BOOL SetupQueryInfVersionInformationA( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, PCSTR Key, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupQueryInfVersionInformationW( ::PSP_INF_INFORMATION InfInformation, UINT InfIndex, PCWSTR Key, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetInfDriverStoreLocationA( PCSTR FileName, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PCSTR LocaleName, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetInfDriverStoreLocationW( PCWSTR FileName, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PCWSTR LocaleName, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetInfPublishedNameA( PCSTR DriverStoreLocation, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetInfPublishedNameW( PCWSTR DriverStoreLocation, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetInfFileListA( PCSTR DirectoryPath, DWORD InfStyle, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetInfFileListW( PCWSTR DirectoryPath, DWORD InfStyle, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );

		//INF file parsing

		 static HINF SetupOpenInfFile( PCSTR FileName, PCSTR InfClass, DWORD InfStyle, PUINT ErrorLine );
		 static HINF SetupOpenMasterInf( void );
		 static BOOL SetupOpenAppendInfFile( PCSTR FileName, HINF InfHandle, PUINT ErrorLine );
		 static VOID SetupCloseInfFile( HINF InfHandle );
		 static BOOL SetupFindFirstLine( HINF InfHandle, PCSTR Section, PCSTR Key, PINFCONTEXT Context );
		 static BOOL SetupFindNextLine( PINFCONTEXT ContextIn, PINFCONTEXT ContextOut );
		 static BOOL SetupFindNextMatchLine( PINFCONTEXT ContextIn, PCSTR Key, PINFCONTEXT ContextOut );
		 static BOOL SetupGetLineByIndex( HINF InfHandle, PCSTR Section, DWORD Index, PINFCONTEXT Context );
		 static LONG SetupGetLineCount( HINF InfHandle, PCSTR Section );
		 static BOOL SetupGetLineText( PINFCONTEXT Context, HINF InfHandle, PCSTR Section, PCSTR Key, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static DWORD SetupGetFieldCount( PINFCONTEXT Context );
		 static BOOL SetupGetStringField( PINFCONTEXT Context, DWORD FieldIndex, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetIntField( PINFCONTEXT Context, DWORD FieldIndex, PINT IntegerValue );
		 static BOOL SetupGetMultiSzField( PINFCONTEXT Context, DWORD FieldIndex, PSTR ReturnBuffer, DWORD ReturnBufferSize, LPDWORD RequiredSize );
		 static BOOL SetupGetBinaryField( PINFCONTEXT Context, DWORD FieldIndex, PBYTE ReturnBuffer, DWORD ReturnBufferSize, LPDWORD RequiredSize );

		//File queue lifecycle

		 static ::HSPFILEQ SetupOpenFileQueue( VOID );
		 static BOOL SetupCloseFileQueue( ::HSPFILEQ QueueHandle );
		 static BOOL SetupSetFileQueueAlternatePlatformA( ::HSPFILEQ QueueHandle, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PCSTR AlternateDefaultCatalogFile );
		 static BOOL SetupSetFileQueueAlternatePlatformW( ::HSPFILEQ QueueHandle, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PCWSTR AlternateDefaultCatalogFile );
		 static BOOL SetupSetPlatformPathOverrideA( PCSTR Override );
		 static BOOL SetupSetPlatformPathOverrideW( PCWSTR Override );
		 static BOOL SetupGetFileQueueCount( ::HSPFILEQ FileQueue, UINT SubQueueFileOp, PUINT NumOperations );
		 static BOOL SetupGetFileQueueFlags( ::HSPFILEQ FileQueue, PDWORD Flags );
		 static BOOL SetupSetFileQueueFlags( ::HSPFILEQ FileQueue, DWORD FlagMask, DWORD Flags );

		//File queue copy

		 static BOOL SetupQueueCopyA( ::HSPFILEQ QueueHandle, PCSTR SourceRootPath, PCSTR SourcePath, PCSTR SourceFilename, PCSTR SourceDescription, PCSTR SourceTagfile, PCSTR TargetDirectory, PCSTR TargetFilename, DWORD CopyStyle );
		 static BOOL SetupQueueCopyW( ::HSPFILEQ QueueHandle, PCWSTR SourceRootPath, PCWSTR SourcePath, PCWSTR SourceFilename, PCWSTR SourceDescription, PCWSTR SourceTagfile, PCWSTR TargetDirectory, PCWSTR TargetFilename, DWORD CopyStyle );
		 static BOOL SetupQueueCopyIndirectA( ::PSP_FILE_COPY_PARAMS_A CopyParams );
		 static BOOL SetupQueueCopyIndirectW( ::PSP_FILE_COPY_PARAMS_W CopyParams );
		 static BOOL SetupQueueDefaultCopyA( ::HSPFILEQ QueueHandle, ::HINF InfHandle, PCSTR SourceRootPath, PCSTR SourceFilename, PCSTR TargetFilename, DWORD CopyStyle );
		 static BOOL SetupQueueDefaultCopyW( ::HSPFILEQ QueueHandle, ::HINF InfHandle, PCWSTR SourceRootPath, PCWSTR SourceFilename, PCWSTR TargetFilename, DWORD CopyStyle );
		 static BOOL SetupQueueCopySectionA( ::HSPFILEQ QueueHandle, PCSTR SourceRootPath, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR Section, DWORD CopyStyle );
		 static BOOL SetupQueueCopySectionW( ::HSPFILEQ QueueHandle, PCWSTR SourceRootPath, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR Section, DWORD CopyStyle );

		//File queue delete and rename

		 static BOOL SetupQueueDeleteA( ::HSPFILEQ QueueHandle, PCSTR PathPart1, PCSTR PathPart2 );
		 static BOOL SetupQueueDeleteW( ::HSPFILEQ QueueHandle, PCWSTR PathPart1, PCWSTR PathPart2 );
		 static BOOL SetupQueueDeleteSectionA( ::HSPFILEQ QueueHandle, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR Section );
		 static BOOL SetupQueueDeleteSectionW( ::HSPFILEQ QueueHandle, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR Section );
		 static BOOL SetupQueueRenameA( ::HSPFILEQ QueueHandle, PCSTR SourcePath, PCSTR SourceFilename, PCSTR TargetPath, PCSTR TargetFilename );
		 static BOOL SetupQueueRenameW( ::HSPFILEQ QueueHandle, PCWSTR SourcePath, PCWSTR SourceFilename, PCWSTR TargetPath, PCWSTR TargetFilename );
		 static BOOL SetupQueueRenameSectionA( ::HSPFILEQ QueueHandle, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR Section );
		 static BOOL SetupQueueRenameSectionW( ::HSPFILEQ QueueHandle, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR Section );

		//File queue commit, scan and callbacks

		 static BOOL SetupCommitFileQueueA( ::HWND Owner, ::HSPFILEQ QueueHandle, ::PSP_FILE_CALLBACK_A MsgHandler, ::PVOID Context );
		 static BOOL SetupCommitFileQueueW( ::HWND Owner, ::HSPFILEQ QueueHandle, ::PSP_FILE_CALLBACK_W MsgHandler, ::PVOID Context );
		 static BOOL SetupScanFileQueueA( ::HSPFILEQ FileQueue, DWORD Flags, ::HWND Window, ::PSP_FILE_CALLBACK_A CallbackRoutine, ::PVOID CallbackContext, PDWORD Result );
		 static BOOL SetupScanFileQueueW( ::HSPFILEQ FileQueue, DWORD Flags, ::HWND Window, ::PSP_FILE_CALLBACK_W CallbackRoutine, ::PVOID CallbackContext, PDWORD Result );
		 static ::PVOID SetupInitDefaultQueueCallback( ::HWND OwnerWindow );
		 static ::PVOID SetupInitDefaultQueueCallbackEx( ::HWND OwnerWindow, ::HWND AlternateProgressWindow, UINT ProgressMessage, DWORD Reserved1, ::PVOID Reserved2 );
		 static VOID SetupTermDefaultQueueCallback( ::PVOID Context );
		 static UINT SetupDefaultQueueCallbackA( ::PVOID Context, UINT Notification, UINT_PTR Param1, UINT_PTR Param2 );
		 static UINT SetupDefaultQueueCallbackW( ::PVOID Context, UINT Notification, UINT_PTR Param1, UINT_PTR Param2 );

		//INF section install

		 static BOOL SetupInstallFromInfSectionA( ::HWND Owner, ::HINF InfHandle, PCSTR SectionName, UINT Flags, ::HKEY RelativeKeyRoot, PCSTR SourceRootPath, UINT CopyFlags, ::PSP_FILE_CALLBACK_A MsgHandler, ::PVOID Context, ::HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupInstallFromInfSectionW( ::HWND Owner, ::HINF InfHandle, PCWSTR SectionName, UINT Flags, ::HKEY RelativeKeyRoot, PCWSTR SourceRootPath, UINT CopyFlags, ::PSP_FILE_CALLBACK_W MsgHandler, ::PVOID Context, ::HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData );
		 static BOOL SetupInstallFilesFromInfSectionA( ::HINF InfHandle, ::HINF LayoutInfHandle, ::HSPFILEQ FileQueue, PCSTR SectionName, PCSTR SourceRootPath, UINT CopyFlags );
		 static BOOL SetupInstallFilesFromInfSectionW( ::HINF InfHandle, ::HINF LayoutInfHandle, ::HSPFILEQ FileQueue, PCWSTR SectionName, PCWSTR SourceRootPath, UINT CopyFlags );
		 static BOOL SetupInstallServicesFromInfSectionA( ::HINF InfHandle, PCSTR SectionName, DWORD Flags );
		 static BOOL SetupInstallServicesFromInfSectionW( ::HINF InfHandle, PCWSTR SectionName, DWORD Flags );
		 static BOOL SetupInstallServicesFromInfSectionExA( ::HINF InfHandle, PCSTR SectionName, DWORD Flags, ::HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PVOID Reserved1, ::PVOID Reserved2 );
		 static BOOL SetupInstallServicesFromInfSectionExW( ::HINF InfHandle, PCWSTR SectionName, DWORD Flags, ::HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DeviceInfoData, ::PVOID Reserved1, ::PVOID Reserved2 );

		//File install

		 static BOOL SetupInstallFileA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR SourceFile, PCSTR SourcePathRoot, PCSTR DestinationName, DWORD CopyStyle, ::PSP_FILE_CALLBACK_A CopyMsgHandler, ::PVOID Context );
		 static BOOL SetupInstallFileW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR SourceFile, PCWSTR SourcePathRoot, PCWSTR DestinationName, DWORD CopyStyle, ::PSP_FILE_CALLBACK_W CopyMsgHandler, ::PVOID Context );
		 static BOOL SetupInstallFileExA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR SourceFile, PCSTR SourcePathRoot, PCSTR DestinationName, DWORD CopyStyle, ::PSP_FILE_CALLBACK_A CopyMsgHandler, ::PVOID Context, PBOOL FileWasInUse );
		 static BOOL SetupInstallFileExW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR SourceFile, PCWSTR SourcePathRoot, PCWSTR DestinationName, DWORD CopyStyle, ::PSP_FILE_CALLBACK_W CopyMsgHandler, ::PVOID Context, PBOOL FileWasInUse );

		//OEM INF, cabinet and reboot

		 static BOOL SetupCopyOEMInfA( PCSTR SourceInfFileName, PCSTR OEMSourceMediaLocation, DWORD OEMSourceMediaType, DWORD CopyStyle, PSTR DestinationInfFileName, DWORD DestinationInfFileNameSize, PDWORD RequiredSize, PSTR* DestinationInfFileNameComponent );
		 static BOOL SetupCopyOEMInfW( PCWSTR SourceInfFileName, PCWSTR OEMSourceMediaLocation, DWORD OEMSourceMediaType, DWORD CopyStyle, PWSTR DestinationInfFileName, DWORD DestinationInfFileNameSize, PDWORD RequiredSize, PWSTR* DestinationInfFileNameComponent );
		 static BOOL SetupUninstallOEMInfA( PCSTR InfFileName, DWORD Flags, ::PVOID Reserved );
		 static BOOL SetupUninstallOEMInfW( PCWSTR InfFileName, DWORD Flags, ::PVOID Reserved );
		 static BOOL SetupUninstallNewlyCopiedInfs( ::HSPFILEQ FileQueue, DWORD Flags, ::PVOID Reserved );
		 static BOOL SetupIterateCabinetA( PCSTR CabinetFile, DWORD Reserved, ::PSP_FILE_CALLBACK_A MsgHandler, ::PVOID Context );
		 static BOOL SetupIterateCabinetW( PCWSTR CabinetFile, DWORD Reserved, ::PSP_FILE_CALLBACK_W MsgHandler, ::PVOID Context );
		 static INT SetupPromptReboot( ::HSPFILEQ FileQueue, ::HWND Owner, BOOL ScanOnly );
		//Compression info and decompress
		 static DWORD SetupGetFileCompressionInfoA( PCSTR SourceFileName, PSTR* ActualSourceFileName, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType );
		 static DWORD SetupGetFileCompressionInfoW( PCWSTR SourceFileName, PWSTR* ActualSourceFileName, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType );
		 static BOOL SetupGetFileCompressionInfoExA( PCSTR SourceFileName, PSTR ActualSourceFileNameBuffer, DWORD ActualSourceFileNameBufferLen, PDWORD RequiredBufferLen, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType );
		 static BOOL SetupGetFileCompressionInfoExW( PCWSTR SourceFileName, PWSTR ActualSourceFileNameBuffer, DWORD ActualSourceFileNameBufferLen, PDWORD RequiredBufferLen, PDWORD SourceFileSize, PDWORD TargetFileSize, PUINT CompressionType );
		 static DWORD SetupDecompressOrCopyFileA( PCSTR SourceFileName, PCSTR TargetFileName, PUINT CompressionType );
		 static DWORD SetupDecompressOrCopyFileW( PCWSTR SourceFileName, PCWSTR TargetFileName, PUINT CompressionType );
		//Source file location, size and target
		 static BOOL SetupGetSourceFileLocationA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR FileName, PUINT SourceId, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetSourceFileLocationW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR FileName, PUINT SourceId, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetSourceFileSizeA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR FileName, PCSTR Section, PDWORD FileSize, UINT RoundingFactor );
		 static BOOL SetupGetSourceFileSizeW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR FileName, PCWSTR Section, PDWORD FileSize, UINT RoundingFactor );
		 static BOOL SetupGetTargetPathA( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCSTR Section, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetTargetPathW( ::HINF InfHandle, ::PINFCONTEXT InfContext, PCWSTR Section, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		//Source list set, cancel, add and remove
		 static BOOL SetupSetSourceListA( DWORD Flags, PCSTR* SourceList, UINT SourceCount );
		 static BOOL SetupSetSourceListW( DWORD Flags, PCWSTR* SourceList, UINT SourceCount );
		 static BOOL SetupCancelTemporarySourceList( VOID );
		 static BOOL SetupAddToSourceListA( DWORD Flags, PCSTR Source );
		 static BOOL SetupAddToSourceListW( DWORD Flags, PCWSTR Source );
		 static BOOL SetupRemoveFromSourceListA( DWORD Flags, PCSTR Source );
		 static BOOL SetupRemoveFromSourceListW( DWORD Flags, PCWSTR Source );
		//Source list query, free and prompt
		 static BOOL SetupQuerySourceListA( DWORD Flags, PCSTR** List, PUINT Count );
		 static BOOL SetupQuerySourceListW( DWORD Flags, PCWSTR** List, PUINT Count );
		 static BOOL SetupFreeSourceListA( PCSTR** List, UINT Count );
		 static BOOL SetupFreeSourceListW( PCWSTR** List, UINT Count );
		 static UINT SetupPromptForDiskA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR DiskName, PCSTR PathToSource, PCSTR FileSought, PCSTR TagFile, DWORD DiskPromptStyle, PSTR PathBuffer, DWORD PathBufferSize, PDWORD PathRequiredSize );
		 static UINT SetupPromptForDiskW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR DiskName, PCWSTR PathToSource, PCWSTR FileSought, PCWSTR TagFile, DWORD DiskPromptStyle, PWSTR PathBuffer, DWORD PathBufferSize, PDWORD PathRequiredSize );
		//Error dialogs
		 static UINT SetupCopyErrorA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR DiskName, PCSTR PathToSource, PCSTR SourceFile, PCSTR TargetPathFile, UINT Win32ErrorCode, DWORD Style, PSTR PathBuffer, DWORD PathBufferSize, PDWORD PathRequiredSize );
		 static UINT SetupCopyErrorW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR DiskName, PCWSTR PathToSource, PCWSTR SourceFile, PCWSTR TargetPathFile, UINT Win32ErrorCode, DWORD Style, PWSTR PathBuffer, DWORD PathBufferSize, PDWORD PathRequiredSize );
		 static UINT SetupRenameErrorA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR SourceFile, PCSTR TargetFile, UINT Win32ErrorCode, DWORD Style );
		 static UINT SetupRenameErrorW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR SourceFile, PCWSTR TargetFile, UINT Win32ErrorCode, DWORD Style );
		 static UINT SetupDeleteErrorA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR File, UINT Win32ErrorCode, DWORD Style );
		 static UINT SetupDeleteErrorW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR File, UINT Win32ErrorCode, DWORD Style );
		 static UINT SetupBackupErrorA( ::HWND hwndParent, PCSTR DialogTitle, PCSTR SourceFile, PCSTR TargetFile, UINT Win32ErrorCode, DWORD Style );
		 static UINT SetupBackupErrorW( ::HWND hwndParent, PCWSTR DialogTitle, PCWSTR SourceFile, PCWSTR TargetFile, UINT Win32ErrorCode, DWORD Style );
		//Directory id and source info
		 static BOOL SetupSetDirectoryIdA( ::HINF InfHandle, DWORD Id, PCSTR Directory );
		 static BOOL SetupSetDirectoryIdW( ::HINF InfHandle, DWORD Id, PCWSTR Directory );
		 static BOOL SetupSetDirectoryIdExA( ::HINF InfHandle, DWORD Id, PCSTR Directory, DWORD Flags, DWORD Reserved1, ::PVOID Reserved2 );
		 static BOOL SetupSetDirectoryIdExW( ::HINF InfHandle, DWORD Id, PCWSTR Directory, DWORD Flags, DWORD Reserved1, ::PVOID Reserved2 );
		 static BOOL SetupGetSourceInfoA( ::HINF InfHandle, UINT SourceId, UINT InfoDesired, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupGetSourceInfoW( ::HINF InfHandle, UINT SourceId, UINT InfoDesired, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		//INF section enumeration and verification
		 static BOOL SetupEnumInfSectionsA( ::HINF InfHandle, UINT Index, PSTR Buffer, UINT Size, UINT* SizeNeeded );
		 static BOOL SetupEnumInfSectionsW( ::HINF InfHandle, UINT Index, PWSTR Buffer, UINT Size, UINT* SizeNeeded );
		 static BOOL SetupVerifyInfFileA( PCSTR InfName, ::PSP_ALTPLATFORM_INFO AltPlatformInfo, ::PSP_INF_SIGNER_INFO_A InfSignerInfo );
		 static BOOL SetupVerifyInfFileW( PCWSTR InfName, ::PSP_ALTPLATFORM_INFO AltPlatformInfo, ::PSP_INF_SIGNER_INFO_W InfSignerInfo );

		//Disk space list lifecycle and queries

		 static ::HDSKSPC SetupCreateDiskSpaceListA( ::PVOID Reserved1, DWORD Reserved2, UINT Flags );
		 static ::HDSKSPC SetupCreateDiskSpaceListW( ::PVOID Reserved1, DWORD Reserved2, UINT Flags );
		 static ::HDSKSPC SetupDuplicateDiskSpaceListA( ::HDSKSPC DiskSpace, ::PVOID Reserved1, DWORD Reserved2, UINT Flags );
		 static ::HDSKSPC SetupDuplicateDiskSpaceListW( ::HDSKSPC DiskSpace, ::PVOID Reserved1, DWORD Reserved2, UINT Flags );
		 static BOOL SetupDestroyDiskSpaceList( ::HDSKSPC DiskSpace );
		 static BOOL SetupQueryDrivesInDiskSpaceListA( ::HDSKSPC DiskSpace, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupQueryDrivesInDiskSpaceListW( ::HDSKSPC DiskSpace, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupQuerySpaceRequiredOnDriveA( ::HDSKSPC DiskSpace, PCSTR DriveSpec, LONGLONG* SpaceRequired, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupQuerySpaceRequiredOnDriveW( ::HDSKSPC DiskSpace, PCWSTR DriveSpec, LONGLONG* SpaceRequired, ::PVOID Reserved1, UINT Reserved2 );

		//Disk space adjust and add

		 static BOOL SetupAdjustDiskSpaceListA( ::HDSKSPC DiskSpace, LPCSTR DriveRoot, LONGLONG Amount, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupAdjustDiskSpaceListW( ::HDSKSPC DiskSpace, LPCWSTR DriveRoot, LONGLONG Amount, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupAddToDiskSpaceListA( ::HDSKSPC DiskSpace, PCSTR TargetFilespec, LONGLONG FileSize, UINT Operation, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupAddToDiskSpaceListW( ::HDSKSPC DiskSpace, PCWSTR TargetFilespec, LONGLONG FileSize, UINT Operation, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupAddSectionToDiskSpaceListA( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR SectionName, UINT Operation, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupAddSectionToDiskSpaceListW( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR SectionName, UINT Operation, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupAddInstallSectionToDiskSpaceListA( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF LayoutInfHandle, PCSTR SectionName, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupAddInstallSectionToDiskSpaceListW( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF LayoutInfHandle, PCWSTR SectionName, ::PVOID Reserved1, UINT Reserved2 );

		//Disk space remove

		 static BOOL SetupRemoveFromDiskSpaceListA( ::HDSKSPC DiskSpace, PCSTR TargetFilespec, UINT Operation, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupRemoveFromDiskSpaceListW( ::HDSKSPC DiskSpace, PCWSTR TargetFilespec, UINT Operation, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupRemoveSectionFromDiskSpaceListA( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR SectionName, UINT Operation, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupRemoveSectionFromDiskSpaceListW( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR SectionName, UINT Operation, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupRemoveInstallSectionFromDiskSpaceListA( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF LayoutInfHandle, PCSTR SectionName, ::PVOID Reserved1, UINT Reserved2 );
		 static BOOL SetupRemoveInstallSectionFromDiskSpaceListW( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF LayoutInfHandle, PCWSTR SectionName, ::PVOID Reserved1, UINT Reserved2 );

		//File log

		 static ::HSPFILELOG SetupInitializeFileLogA( PCSTR LogFileName, DWORD Flags );
		 static ::HSPFILELOG SetupInitializeFileLogW( PCWSTR LogFileName, DWORD Flags );
		 static BOOL SetupTerminateFileLog( ::HSPFILELOG FileLogHandle );
		 static BOOL SetupLogFileA( ::HSPFILELOG FileLogHandle, PCSTR LogSectionName, PCSTR SourceFilename, PCSTR TargetFilename, DWORD Checksum, PCSTR DiskTagfile, PCSTR DiskDescription, PCSTR OtherInfo, DWORD Flags );
		 static BOOL SetupLogFileW( ::HSPFILELOG FileLogHandle, PCWSTR LogSectionName, PCWSTR SourceFilename, PCWSTR TargetFilename, DWORD Checksum, PCWSTR DiskTagfile, PCWSTR DiskDescription, PCWSTR OtherInfo, DWORD Flags );
		 static BOOL SetupRemoveFileLogEntryA( ::HSPFILELOG FileLogHandle, PCSTR LogSectionName, PCSTR TargetFilename );
		 static BOOL SetupRemoveFileLogEntryW( ::HSPFILELOG FileLogHandle, PCWSTR LogSectionName, PCWSTR TargetFilename );
		 static BOOL SetupQueryFileLogA( ::HSPFILELOG FileLogHandle, PCSTR LogSectionName, PCSTR TargetFilename, ::SetupFileLogInfo DesiredInfo, PSTR DataOut, DWORD ReturnBufferSize, PDWORD RequiredSize );
		 static BOOL SetupQueryFileLogW( ::HSPFILELOG FileLogHandle, PCWSTR LogSectionName, PCWSTR TargetFilename, ::SetupFileLogInfo DesiredInfo, PWSTR DataOut, DWORD ReturnBufferSize, PDWORD RequiredSize );

		//API log and thread text log

		 static BOOL SetupOpenLog( BOOL Erase );
		 static BOOL SetupLogErrorA( LPCSTR MessageString, DWORD Severity );
		 static BOOL SetupLogErrorW( LPCWSTR MessageString, DWORD Severity );
		 static VOID SetupCloseLog( VOID );
		 static ::SP_LOG_TOKEN SetupGetThreadLogToken( VOID );
		 static VOID SetupSetThreadLogToken( ::SP_LOG_TOKEN LogToken );
		 //The two text-log writers below are variadic in the SDK (a `...` tail), so they bind as header-inline
		 //member templates declared AND defined here (DECISIONS.md D20 - a one-TU definition leaves every
		 //consumer with unresolved symbols). The bodies carry no qor_pp_fcontext and no Win32ErrorHandler and
		 //call Library::voidCall with the full argument pack; the wsprintfT precedent is user/user32.h.
		 template< class ...VarArgs >
		 static void SetupWriteTextLog( ::SP_LOG_TOKEN LogToken, DWORD Category, DWORD Flags, PCSTR MessageStr, VarArgs... varArgs )
		 {
			 qor_pp_useswinapi(setupapi, SetupWriteTextLog );
			 Library::voidCall< ::SP_LOG_TOKEN, DWORD, DWORD, PCSTR, VarArgs... >(pFunc, LogToken, Category, Flags, MessageStr, varArgs...);
		 }

		 template< class ...VarArgs >
		 static void SetupWriteTextLogError( ::SP_LOG_TOKEN LogToken, DWORD Category, DWORD LogFlags, DWORD Error, PCSTR MessageStr, VarArgs... varArgs )
		 {
			 qor_pp_useswinapi(setupapi, SetupWriteTextLogError );
			 Library::voidCall< ::SP_LOG_TOKEN, DWORD, DWORD, DWORD, PCSTR, VarArgs... >(pFunc, LogToken, Category, LogFlags, Error, MessageStr, varArgs...);
		 }

		 static VOID SetupWriteTextLogInfLine( ::SP_LOG_TOKEN LogToken, DWORD Flags, ::HINF InfHandle, ::PINFCONTEXT Context );

		//Backup and non-interactive

		 static BOOL SetupGetBackupInformationA( ::HSPFILEQ QueueHandle, ::PSP_BACKUP_QUEUE_PARAMS_A BackupParams );
		 static BOOL SetupGetBackupInformationW( ::HSPFILEQ QueueHandle, ::PSP_BACKUP_QUEUE_PARAMS_W BackupParams );
		 static BOOL SetupPrepareQueueForRestoreA( ::HSPFILEQ QueueHandle, PCSTR BackupPath, DWORD RestoreFlags );
		 static BOOL SetupPrepareQueueForRestoreW( ::HSPFILEQ QueueHandle, PCWSTR BackupPath, DWORD RestoreFlags );
		 static BOOL SetupSetNonInteractiveMode( BOOL NonInteractiveFlag );
		 static BOOL SetupGetNonInteractiveMode( VOID );

    };

}}}//qor::win::api

#endif//QOR_PP_H_OS_WINDOWS_API_SETUP