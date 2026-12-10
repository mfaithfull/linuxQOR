// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/radio.md

#ifndef QOR_PP_H_OS_WINDOWS_API_BTHPROPS_RADIO
#define QOR_PP_H_OS_WINDOWS_API_BTHPROPS_RADIO

#include "../kernel/kernel32.h"
//The C level prototypes for the bthprops.cpl radio entry points are declared by the Windows SDK in
//bluetoothapis.h - that header is the source of truth for the signatures in this namespace. The SDK
//declares all of bluetoothapis.h inside WINAPI_FAMILY_PARTITION(WINAPI_PARTITION_DESKTOP).
#include <bluetoothapis.h>


namespace qor { namespace win { namespace api { namespace BthProps {

	//Bluetooth radio enumeration and information entry points of bthprops.cpl (import library
	//Bthprops.lib). These are runtime-bound via GetProcAddress in radio.cpp
	//(qor_pp_useswinapi), so there is no import library and no build-time dependency on bthprops.cpl;
	//the module bootstrap loads it once. The radio entry points have no A/W variants in bluetoothapis.h
	//- they are wide-only - so each binds the single bare export name.
	//
	//Handle entry points are spelled void* where the SDK uses HANDLE / HBLUETOOTH_RADIO_FIND: the SDK
	//declares both as typedefs over void* (winnt.h:712, bluetoothapis.h:103), so void* is the
	//SDK-equivalent spelling and keeps the handles opaque here. The radio out-parameter stays an SDK
	//pointer-to-handle (HANDLE* == void**) because the SDK writes the radio handle through it.

	//Enumeration

		//BluetoothFindFirstRadio begins enumeration of the local Bluetooth radios. Returns the first
		//radio handle and an HBLUETOOTH_RADIO_FIND handle; NULL on failure (ERROR_NO_MORE_ITEMS when
		//no radios are present). Raw pass-through - the caller inspects the handle and GetLastError.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) void* BluetoothFindFirstRadio( const BLUETOOTH_FIND_RADIO_PARAMS* pbtfrp, HANDLE* phRadio );

		//BluetoothFindNextRadio advances the enumeration to the next radio. FALSE past the last radio
		//(ERROR_NO_MORE_ITEMS) or on failure. Raw pass-through - the caller inspects the BOOL.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothFindNextRadio( void* hFind, HANDLE* phRadio );

		//BluetoothFindRadioClose closes an HBLUETOOTH_RADIO_FIND handle. FALSE is a genuine failure.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothFindRadioClose( void* hFind );

	//Information

		//BluetoothGetRadioInfo retrieves BLUETOOTH_RADIO_INFO for the radio. ERROR_SUCCESS (0) on
		//success, a Win32 error code otherwise (checked with TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothGetRadioInfo( void* hRadio, PBLUETOOTH_RADIO_INFO pRadioInfo );

	//System state

		//BluetoothIsConnectable reports whether the radio is connectable. FALSE when the radio is not
		//connectable (a legitimate state) or the call fails. Raw pass-through - the caller inspects it.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothIsConnectable( void* hRadio );

}}}}//qor::win::api::BthProps

#endif//QOR_PP_H_OS_WINDOWS_API_BTHPROPS_RADIO