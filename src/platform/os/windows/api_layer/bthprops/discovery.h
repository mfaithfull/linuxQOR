// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/discovery.md

#ifndef QOR_PP_H_OS_WINDOWS_API_BTHPROPS_DISCOVERY
#define QOR_PP_H_OS_WINDOWS_API_BTHPROPS_DISCOVERY

#include "../kernel/kernel32.h"
//The C level prototypes for the bthprops.cpl device discovery entry points are declared by the Windows SDK in
//bluetoothapis.h - that header is the source of truth for the signatures in this namespace.
#include <bluetoothapis.h>


namespace qor { namespace win { namespace api { namespace BthProps {

	//Bluetooth device discovery and enumeration entry points of bthprops.cpl (import library Bthprops.lib).
	//These are runtime-bound via GetProcAddress in discovery.cpp (qor_pp_useswinapi), so there is no import
	//library and no build-time dependency on bthprops.cpl; the module bootstrap loads it once. The device
	//discovery entry points have no A/W variants in bluetoothapis.h - they are wide-only - so each binds the
	//single bare export name.
	//
	//Handle entry points are spelled void* where the SDK uses HANDLE / HBLUETOOTH_DEVICE_FIND: the SDK declares
	//both as typedefs over void* (winnt.h, bluetoothapis.h), so void* is the SDK-equivalent spelling and keeps
	//the handles opaque here.

	//Enumeration

		//BluetoothFindFirstDevice begins enumeration of Bluetooth devices. Returns the first HBLUETOOTH_DEVICE_FIND
		//handle and fills pbtdi; NULL on failure (ERROR_NO_MORE_ITEMS when no devices are present). Raw
		//pass-through - the caller inspects the handle and GetLastError.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) void* BluetoothFindFirstDevice( const BLUETOOTH_DEVICE_SEARCH_PARAMS* pbtsp, BLUETOOTH_DEVICE_INFO* pbtdi );

		//BluetoothFindNextDevice advances the enumeration to the next device. FALSE past the last device
		//(ERROR_NO_MORE_ITEMS) or on failure. Raw pass-through - the caller inspects the BOOL.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothFindNextDevice( void* hFind, BLUETOOTH_DEVICE_INFO* pbtdi );

		//BluetoothFindDeviceClose closes an HBLUETOOTH_DEVICE_FIND handle. FALSE is a genuine failure.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothFindDeviceClose( void* hFind );

	//Information

		//BluetoothGetDeviceInfo retrieves BLUETOOTH_DEVICE_INFO for a remote device. ERROR_SUCCESS (0) on
		//success, a Win32 error code otherwise (checked with TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothGetDeviceInfo( void* hRadio, BLUETOOTH_DEVICE_INFO* pbtdi );

	//Discovery state

		//BluetoothIsDiscoverable reports whether the radio(s) are discoverable. FALSE when not discoverable (a
		//legitimate state) or the call fails. Raw pass-through - the caller inspects it.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothIsDiscoverable( void* hRadio );

		//BluetoothEnableDiscovery changes the discovery state of the radio(s). FALSE means the state was not
		//changed (a genuine failure), checked with BoolCheck.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothEnableDiscovery( void* hRadio, BOOL fEnabled );

		//BluetoothEnableIncomingConnections enables/disables a radio's acceptance of incoming connections. FALSE
		//means the state was not changed (a genuine failure), checked with BoolCheck.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothEnableIncomingConnections( void* hRadio, BOOL fEnabled );

}}}}//qor::win::api::BthProps

#endif//QOR_PP_H_OS_WINDOWS_API_BTHPROPS_DISCOVERY