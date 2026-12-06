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

		//Device information element management

		 static BOOL SetupDiCreateDeviceInfoA( HDEVINFO DeviceInfoSet, PCSTR DeviceName, const ::GUID* ClassGuid, PCSTR DeviceDescription, ::HWND hwndParent, DWORD CreationFlags, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiCreateDeviceInfoW( HDEVINFO DeviceInfoSet, PCWSTR DeviceName, const ::GUID* ClassGuid, PCWSTR DeviceDescription, ::HWND hwndParent, DWORD CreationFlags, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiDeleteDeviceInfo( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiOpenDeviceInfoA( HDEVINFO DeviceInfoSet, PCSTR DeviceInstanceId, ::HWND hwndParent, DWORD Flags, ::PSP_DEVINFO_DATA DevInfoData );
		 static BOOL SetupDiOpenDeviceInfoW( HDEVINFO DeviceInfoSet, PCWSTR DeviceInstanceId, ::HWND hwndParent, DWORD Flags, ::PSP_DEVINFO_DATA DevInfoData );

		//Device properties

		 static BOOL SetupDiGetDeviceRegistryPropertyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetDeviceRegistryPropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, PDWORD PropertyRegDataType, PBYTE PropertyBuffer, DWORD PropertyBufferSize, PDWORD RequiredSize );
		 static BOOL SetupDiSetDeviceRegistryPropertyA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, const PBYTE PropertyBuffer, DWORD PropertyBufferSize );
		 static BOOL SetupDiSetDeviceRegistryPropertyW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD Property, const PBYTE PropertyBuffer, DWORD PropertyBufferSize );
		 static BOOL SetupDiGetDeviceInstanceIdA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, PSTR DeviceInstanceId, DWORD DeviceInstanceIdSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetDeviceInstanceIdW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, PWSTR DeviceInstanceId, DWORD DeviceInstanceIdSize, PDWORD RequiredSize );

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

		//Driver information list

		 static BOOL SetupDiBuildDriverInfoList( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType );
		 static BOOL SetupDiDestroyDriverInfoList( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType );
		 static BOOL SetupDiEnumDriverInfoA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType, DWORD MemberIndex, ::PSP_DRVINFO_DATA_A DriverInfoData );
		 static BOOL SetupDiEnumDriverInfoW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, DWORD DriverType, DWORD MemberIndex, ::PSP_DRVINFO_DATA_W DriverInfoData );
		 static BOOL SetupDiGetDriverInfoDetailA( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_A DriverInfoData, ::PSP_DRVINFO_DETAIL_DATA_A DriverInfoDetailData, DWORD DriverInfoDetailDataSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetDriverInfoDetailW( HDEVINFO DeviceInfoSet, ::PSP_DEVINFO_DATA DevInfoData, ::PSP_DRVINFO_DATA_W DriverInfoData, ::PSP_DRVINFO_DETAIL_DATA_W DriverInfoDetailData, DWORD DriverInfoDetailDataSize, PDWORD RequiredSize );

		//Class information

		 static BOOL SetupDiClassNameFromGuidA( const ::GUID* ClassGuid, PSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize );
		 static BOOL SetupDiClassNameFromGuidW( const ::GUID* ClassGuid, PWSTR ClassName, DWORD ClassNameSize, PDWORD RequiredSize );
		 static BOOL SetupDiClassGuidsFromNameA( PCSTR ClassName, ::GUID* ClassGuidArray, DWORD ClassGuidArraySize, PDWORD RequiredSize );
		 static BOOL SetupDiClassGuidsFromNameW( PCWSTR ClassName, ::GUID* ClassGuidArray, DWORD ClassGuidArraySize, PDWORD RequiredSize );
		 static BOOL SetupDiGetClassDescriptionA( const ::GUID* ClassGuid, PSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize );
		 static BOOL SetupDiGetClassDescriptionW( const ::GUID* ClassGuid, PWSTR ClassDescription, DWORD ClassDescriptionSize, PDWORD RequiredSize );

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

    };

}}}//qor::win::api

#endif//QOR_PP_H_OS_WINDOWS_API_SETUP