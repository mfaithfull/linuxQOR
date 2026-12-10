// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/authentication.md

//Bluetooth authentication and pairing entry points of bthprops.cpl.
//See authentication.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "authentication.h" //authentication.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api { namespace BthProps {

	//BluetoothAuthenticateDevice sends an authentication request to a remote device. Returns DWORD; ERROR_SUCCESS
	//(0) signals success and any other Win32 code is a failure, so it is checked with TSuccessCheck<DWORD>.
	DWORD BluetoothAuthenticateDevice( ::HWND hwndParent, void* hRadio, BLUETOOTH_DEVICE_INFO* pbtbi, PWSTR pszPasskey, ULONG ulPasskeyLength )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothAuthenticateDevice );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, ::HWND, void*, BLUETOOTH_DEVICE_INFO*, PWSTR, ULONG >(pFunc, hwndParent, hRadio, pbtbi, pszPasskey, ulPasskeyLength);
		return dwResult;
	}

	//BluetoothAuthenticateDeviceEx sends an authentication request using out-of-band data. Returns DWORD;
	//ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothAuthenticateDeviceEx( ::HWND hwndParentIn, void* hRadioIn, BLUETOOTH_DEVICE_INFO* pbtdiInout, PBLUETOOTH_OOB_DATA_INFO pbtOobData, AUTHENTICATION_REQUIREMENTS authenticationRequirement )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothAuthenticateDeviceEx );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, ::HWND, void*, BLUETOOTH_DEVICE_INFO*, PBLUETOOTH_OOB_DATA_INFO, AUTHENTICATION_REQUIREMENTS >(pFunc, hwndParentIn, hRadioIn, pbtdiInout, pbtOobData, authenticationRequirement);
		return dwResult;
	}

	//BluetoothAuthenticateMultipleDevices prompts for multiple devices within a single wizard instance. Returns
	//DWORD; ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothAuthenticateMultipleDevices( ::HWND hwndParent, void* hRadio, DWORD cDevices, BLUETOOTH_DEVICE_INFO* rgbtdi )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothAuthenticateMultipleDevices );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, ::HWND, void*, DWORD, BLUETOOTH_DEVICE_INFO* >(pFunc, hwndParent, hRadio, cDevices, rgbtdi);
		return dwResult;
	}

	//BluetoothRegisterForAuthentication registers a callback for when a device requests authentication. Returns
	//DWORD; ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothRegisterForAuthentication( const BLUETOOTH_DEVICE_INFO* pbtdi, HBLUETOOTH_AUTHENTICATION_REGISTRATION* phRegHandle, PFN_AUTHENTICATION_CALLBACK pfnCallback, PVOID pvParam )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothRegisterForAuthentication );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, const BLUETOOTH_DEVICE_INFO*, HBLUETOOTH_AUTHENTICATION_REGISTRATION*, PFN_AUTHENTICATION_CALLBACK, PVOID >(pFunc, pbtdi, phRegHandle, pfnCallback, pvParam);
		return dwResult;
	}

	//BluetoothRegisterForAuthenticationEx registers an extended callback for authentication requests. Returns
	//DWORD; ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothRegisterForAuthenticationEx( const BLUETOOTH_DEVICE_INFO* pbtdiIn, HBLUETOOTH_AUTHENTICATION_REGISTRATION* phRegHandleOut, PFN_AUTHENTICATION_CALLBACK_EX pfnCallbackIn, PVOID pvParam )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothRegisterForAuthenticationEx );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, const BLUETOOTH_DEVICE_INFO*, HBLUETOOTH_AUTHENTICATION_REGISTRATION*, PFN_AUTHENTICATION_CALLBACK_EX, PVOID >(pFunc, pbtdiIn, phRegHandleOut, pfnCallbackIn, pvParam);
		return dwResult;
	}

	//BluetoothUnregisterAuthentication unregisters an authentication callback and closes the handle. Returns BOOL;
	//FALSE is a genuine failure (the handle was not closed), so it is checked with BoolCheck.
	BOOL BluetoothUnregisterAuthentication( void* hRegHandle )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothUnregisterAuthentication );
		CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, void* >(pFunc, hRegHandle);
		return bResult;
	}

	//BluetoothSendAuthenticationResponse sends the passkey response to the authenticating device. Returns DWORD;
	//ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothSendAuthenticationResponse( void* hRadio, const BLUETOOTH_DEVICE_INFO* pbtdi, LPCWSTR pszPasskey )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSendAuthenticationResponse );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, void*, const BLUETOOTH_DEVICE_INFO*, LPCWSTR >(pFunc, hRadio, pbtdi, pszPasskey);
		return dwResult;
	}

	//BluetoothSendAuthenticationResponseEx sends the authentication response (Bluetooth 2.1 and above). Returns
	//DWORD; ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothSendAuthenticationResponseEx( void* hRadioIn, PBLUETOOTH_AUTHENTICATE_RESPONSE pauthResponse )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSendAuthenticationResponseEx );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, void*, PBLUETOOTH_AUTHENTICATE_RESPONSE >(pFunc, hRadioIn, pauthResponse);
		return dwResult;
	}

}}}}//qor::win::api::BthProps