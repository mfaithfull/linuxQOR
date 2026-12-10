// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/authentication.md

#ifndef QOR_PP_H_OS_WINDOWS_API_BTHPROPS_AUTHENTICATION
#define QOR_PP_H_OS_WINDOWS_API_BTHPROPS_AUTHENTICATION

#include "../kernel/kernel32.h"
//The C level prototypes for the bthprops.cpl authentication and pairing entry points are declared by the Windows
//SDK in bluetoothapis.h - that header is the source of truth for the signatures in this namespace.
#include <bluetoothapis.h>


namespace qor { namespace win { namespace api { namespace BthProps {

	//Bluetooth authentication and pairing entry points of bthprops.cpl (import library Bthprops.lib). These are
	//runtime-bound via GetProcAddress in authentication.cpp (qor_pp_useswinapi), so there is no import library
	//and no build-time dependency on bthprops.cpl; the module bootstrap loads it once. The authentication entry
	//points have no A/W variants in bluetoothapis.h - they are wide-only - so each binds the single bare export
	//name.
	//
	//Handle entry points are spelled void* where the SDK uses HANDLE: the SDK declares it as a typedef over void*
	//(winnt.h), so void* is the SDK-equivalent spelling. The window handle stays ::HWND because the SDK declares
	//HWND as a pointer to a distinct struct type (windef.h), not a typedef over void*. The registration
	//out-parameter keeps the SDK pointer-to-handle spelling (HBLUETOOTH_AUTHENTICATION_REGISTRATION*) because the
	//SDK writes the registration handle through it.

	//Authentication requests

		//BluetoothAuthenticateDevice sends an authentication request to a remote device. ERROR_SUCCESS (0) on
		//success, a Win32 error code otherwise (checked with TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothAuthenticateDevice( ::HWND hwndParent, void* hRadio, BLUETOOTH_DEVICE_INFO* pbtbi, PWSTR pszPasskey, ULONG ulPasskeyLength );

		//BluetoothAuthenticateDeviceEx sends an authentication request using out-of-band data. ERROR_SUCCESS (0)
		//on success, a Win32 error code otherwise (TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothAuthenticateDeviceEx( ::HWND hwndParentIn, void* hRadioIn, BLUETOOTH_DEVICE_INFO* pbtdiInout, PBLUETOOTH_OOB_DATA_INFO pbtOobData, AUTHENTICATION_REQUIREMENTS authenticationRequirement );

		//BluetoothAuthenticateMultipleDevices prompts for multiple devices within a single wizard instance.
		//ERROR_SUCCESS (0) on success, a Win32 error code otherwise (TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothAuthenticateMultipleDevices( ::HWND hwndParent, void* hRadio, DWORD cDevices, BLUETOOTH_DEVICE_INFO* rgbtdi );

	//Authentication registration

		//BluetoothRegisterForAuthentication registers a callback for when a device requests authentication.
		//ERROR_SUCCESS (0) on success, a Win32 error code otherwise (TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothRegisterForAuthentication( const BLUETOOTH_DEVICE_INFO* pbtdi, HBLUETOOTH_AUTHENTICATION_REGISTRATION* phRegHandle, PFN_AUTHENTICATION_CALLBACK pfnCallback, PVOID pvParam );

		//BluetoothRegisterForAuthenticationEx registers an extended callback for authentication requests.
		//ERROR_SUCCESS (0) on success, a Win32 error code otherwise (TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothRegisterForAuthenticationEx( const BLUETOOTH_DEVICE_INFO* pbtdiIn, HBLUETOOTH_AUTHENTICATION_REGISTRATION* phRegHandleOut, PFN_AUTHENTICATION_CALLBACK_EX pfnCallbackIn, PVOID pvParam );

		//BluetoothUnregisterAuthentication unregisters an authentication callback and closes the handle. FALSE is
		//a genuine failure (checked with BoolCheck).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothUnregisterAuthentication( void* hRegHandle );

	//Authentication responses

		//BluetoothSendAuthenticationResponse sends the passkey response to the authenticating device. ERROR_SUCCESS
		//(0) on success, a Win32 error code otherwise (TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSendAuthenticationResponse( void* hRadio, const BLUETOOTH_DEVICE_INFO* pbtdi, LPCWSTR pszPasskey );

		//BluetoothSendAuthenticationResponseEx sends the authentication response (Bluetooth 2.1 and above).
		//ERROR_SUCCESS (0) on success, a Win32 error code otherwise (TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSendAuthenticationResponseEx( void* hRadioIn, PBLUETOOTH_AUTHENTICATE_RESPONSE pauthResponse );

}}}}//qor::win::api::BthProps

#endif//QOR_PP_H_OS_WINDOWS_API_BTHPROPS_AUTHENTICATION