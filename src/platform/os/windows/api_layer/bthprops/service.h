// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/service.md

#ifndef QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SERVICE
#define QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SERVICE

#include "../kernel/kernel32.h"
//The C level prototypes for the bthprops.cpl service discovery (SDP) entry points are declared by the Windows SDK
//in bluetoothapis.h - that header is the source of truth for the signatures in this namespace.
#include <bluetoothapis.h>


namespace qor { namespace win { namespace api { namespace BthProps {

	//Bluetooth service discovery (SDP parsing) and installed-service enumeration entry points of bthprops.cpl
	//(import library Bthprops.lib). These are runtime-bound via GetProcAddress in service.cpp
	//(qor_pp_useswinapi), so there is no import library and no build-time dependency on bthprops.cpl; the module
	//bootstrap loads it once. The SDP entry points have no A/W variants in bluetoothapis.h - they are wide-only -
	//so each binds the single bare export name.
	//
	//Handle entry points are spelled void* where the SDK uses HANDLE: the SDK declares it as a typedef over void*
	//(winnt.h), so void* is the SDK-equivalent spelling.

	//SDP parsing

		//BluetoothSdpEnumAttributes enumerates the attributes of an SDP record stream, calling the callback for
		//each. TRUE when something was enumerated, FALSE on failure (checked with BoolCheck).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothSdpEnumAttributes( LPBYTE pSDPStream, ULONG cbStreamSize, PFN_BLUETOOTH_ENUM_ATTRIBUTES_CALLBACK pfnCallback, LPVOID pvParam );

		//BluetoothSdpGetAttributeValue retrieves the value of a given attribute ID from an SDP record stream. Raw
		//pass-through - ERROR_FILE_NOT_FOUND (attribute not present) is a legitimate lookup miss the caller
		//inspects, so no CheckReturn is applied.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSdpGetAttributeValue( LPBYTE pRecordStream, ULONG cbRecordLength, USHORT usAttributeId, PSDP_ELEMENT_DATA pAttributeData );

		//BluetoothSdpGetContainerElementData iterates the elements of a container SDP stream. Raw pass-through -
		//ERROR_NO_MORE_ITEMS is the normal end-of-enumeration stop, not a failure, so no CheckReturn is applied.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSdpGetContainerElementData( LPBYTE pContainerStream, ULONG cbContainerLength, HBLUETOOTH_CONTAINER_ELEMENT* pElement, PSDP_ELEMENT_DATA pData );

		//BluetoothSdpGetElementData retrieves and parses the element at the start of an SDP stream. ERROR_SUCCESS
		//(0) on success, a Win32 error code otherwise (checked with TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSdpGetElementData( LPBYTE pSdpStream, ULONG cbSdpStreamLength, PSDP_ELEMENT_DATA pData );

		//BluetoothSdpGetString converts a raw SDP string into a UNICODE string. Raw pass-through - ERROR_MORE_DATA
		//(buffer too small, caller resizes) is a legitimate outcome, so no CheckReturn is applied.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSdpGetString( LPBYTE pRecordStream, ULONG cbRecordLength, const PSDP_STRING_TYPE_DATA pStringData, USHORT usStringOffset, PWSTR pszString, PULONG pcchStringLength );

	//Installed services

		//BluetoothEnumerateInstalledServices enumerates the service GUIDs enabled on a device. Raw pass-through -
		//ERROR_MORE_DATA (incomplete list, caller resizes) is a legitimate outcome, so no CheckReturn is applied.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothEnumerateInstalledServices( void* hRadio, const BLUETOOTH_DEVICE_INFO* pbtdi, DWORD* pcServiceInout, GUID* pGuidServices );

}}}}//qor::win::api::BthProps

#endif//QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SERVICE