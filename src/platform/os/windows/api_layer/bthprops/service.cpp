// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/service.md

//Bluetooth service discovery (SDP parsing) and installed-service enumeration entry points of bthprops.cpl.
//See service.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "service.h" //service.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api { namespace BthProps {

	//BluetoothSdpEnumAttributes enumerates the attributes of an SDP record stream. Returns BOOL; FALSE means the
	//enumeration failed (a genuine failure), so it is checked with BoolCheck.
	BOOL BluetoothSdpEnumAttributes( LPBYTE pSDPStream, ULONG cbStreamSize, PFN_BLUETOOTH_ENUM_ATTRIBUTES_CALLBACK pfnCallback, LPVOID pvParam )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSdpEnumAttributes );
		CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, LPBYTE, ULONG, PFN_BLUETOOTH_ENUM_ATTRIBUTES_CALLBACK, LPVOID >(pFunc, pSDPStream, cbStreamSize, pfnCallback, pvParam);
		return bResult;
	}

	//BluetoothSdpGetAttributeValue retrieves the value of a given attribute ID. Returns DWORD; ERROR_FILE_NOT_FOUND
	//(attribute not present) is a legitimate lookup miss, so the raw Library::Call pass-through is used with no
	//CheckReturn - the caller inspects the returned code.
	DWORD BluetoothSdpGetAttributeValue( LPBYTE pRecordStream, ULONG cbRecordLength, USHORT usAttributeId, PSDP_ELEMENT_DATA pAttributeData )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSdpGetAttributeValue );
		return Library::Call< DWORD, LPBYTE, ULONG, USHORT, PSDP_ELEMENT_DATA >(pFunc, pRecordStream, cbRecordLength, usAttributeId, pAttributeData);
	}

	//BluetoothSdpGetContainerElementData iterates the elements of a container SDP stream. Returns DWORD;
	//ERROR_NO_MORE_ITEMS is the normal end-of-enumeration stop, so the raw Library::Call pass-through is used
	//with no CheckReturn - the caller inspects the returned code.
	DWORD BluetoothSdpGetContainerElementData( LPBYTE pContainerStream, ULONG cbContainerLength, HBLUETOOTH_CONTAINER_ELEMENT* pElement, PSDP_ELEMENT_DATA pData )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSdpGetContainerElementData );
		return Library::Call< DWORD, LPBYTE, ULONG, HBLUETOOTH_CONTAINER_ELEMENT*, PSDP_ELEMENT_DATA >(pFunc, pContainerStream, cbContainerLength, pElement, pData);
	}

	//BluetoothSdpGetElementData retrieves and parses the element at the start of an SDP stream. Returns DWORD;
	//ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothSdpGetElementData( LPBYTE pSdpStream, ULONG cbSdpStreamLength, PSDP_ELEMENT_DATA pData )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSdpGetElementData );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, LPBYTE, ULONG, PSDP_ELEMENT_DATA >(pFunc, pSdpStream, cbSdpStreamLength, pData);
		return dwResult;
	}

	//BluetoothSdpGetString converts a raw SDP string into a UNICODE string. Returns DWORD; ERROR_MORE_DATA (buffer
	//too small, the caller resizes) is a legitimate outcome, so the raw Library::Call pass-through is used with no
	//CheckReturn - the caller inspects the returned code.
	DWORD BluetoothSdpGetString( LPBYTE pRecordStream, ULONG cbRecordLength, const PSDP_STRING_TYPE_DATA pStringData, USHORT usStringOffset, PWSTR pszString, PULONG pcchStringLength )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSdpGetString );
		return Library::Call< DWORD, LPBYTE, ULONG, const PSDP_STRING_TYPE_DATA, USHORT, PWSTR, PULONG >(pFunc, pRecordStream, cbRecordLength, pStringData, usStringOffset, pszString, pcchStringLength);
	}

	//BluetoothEnumerateInstalledServices enumerates the service GUIDs enabled on a device. Returns DWORD;
	//ERROR_MORE_DATA (incomplete list, the caller resizes) is a legitimate outcome, so the raw Library::Call
	//pass-through is used with no CheckReturn - the caller inspects the returned code.
	DWORD BluetoothEnumerateInstalledServices( void* hRadio, const BLUETOOTH_DEVICE_INFO* pbtdi, DWORD* pcServiceInout, GUID* pGuidServices )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothEnumerateInstalledServices );
		return Library::Call< DWORD, void*, const BLUETOOTH_DEVICE_INFO*, DWORD*, GUID* >(pFunc, hRadio, pbtdi, pcServiceInout, pGuidServices);
	}

}}}}//qor::win::api::BthProps