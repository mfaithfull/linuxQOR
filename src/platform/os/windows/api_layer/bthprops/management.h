// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/management.md

#ifndef QOR_PP_H_OS_WINDOWS_API_BTHPROPS_MANAGEMENT
#define QOR_PP_H_OS_WINDOWS_API_BTHPROPS_MANAGEMENT

#include "../kernel/kernel32.h"
//The C level prototypes for the bthprops.cpl device management entry points are declared by the Windows SDK in
//bluetoothapis.h - that header is the source of truth for the signatures in this namespace.
#include <bluetoothapis.h>


namespace qor { namespace win { namespace api { namespace BthProps {

	//Bluetooth device management entry points of bthprops.cpl (import library Bthprops.lib). These are
	//runtime-bound via GetProcAddress in management.cpp (qor_pp_useswinapi), so there is no import library
	//and no build-time dependency on bthprops.cpl; the module bootstrap loads it once. The management entry
	//points have no A/W variants in bluetoothapis.h - they are wide-only - so each binds the single bare
	//export name.
	//
	//Handle entry points are spelled void* where the SDK uses HANDLE: the SDK declares it as a typedef over
	//void* (winnt.h), so void* is the SDK-equivalent spelling. The window handle stays ::HWND because the SDK
	//declares HWND as a pointer to a distinct struct type (windef.h), not a typedef over void*.

	//Device record

		//BluetoothUpdateDeviceRecord updates the computer's local cache about the device. ERROR_SUCCESS (0) on
		//success, a Win32 error code otherwise (checked with TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothUpdateDeviceRecord( const BLUETOOTH_DEVICE_INFO* pbtdi );

		//BluetoothRemoveDevice deletes the authentication (bond) between the computer and the device and purges
		//cached information. ERROR_SUCCESS (0) on success, a Win32 error code otherwise (TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothRemoveDevice( const BLUETOOTH_ADDRESS* pAddress );

	//Property sheet

		//BluetoothDisplayDeviceProperties invokes the device info property sheet. TRUE when the property page was
		//displayed, FALSE on failure (checked with BoolCheck).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothDisplayDeviceProperties( ::HWND hwndParent, BLUETOOTH_DEVICE_INFO* pbtdi );

}}}}//qor::win::api::BthProps

#endif//QOR_PP_H_OS_WINDOWS_API_BTHPROPS_MANAGEMENT