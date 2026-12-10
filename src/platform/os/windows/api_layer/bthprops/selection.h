// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/selection.md

#ifndef QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SELECTION
#define QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SELECTION

#include "../kernel/kernel32.h"
//The C level prototypes for the bthprops.cpl device selection dialog entry points are declared by the Windows SDK
//in bluetoothapis.h - that header is the source of truth for the signatures in this namespace.
#include <bluetoothapis.h>


namespace qor { namespace win { namespace api { namespace BthProps {

	//Bluetooth device selection dialog entry points of bthprops.cpl (import library Bthprops.lib). These are
	//runtime-bound via GetProcAddress in selection.cpp (qor_pp_useswinapi), so there is no import library and no
	//build-time dependency on bthprops.cpl; the module bootstrap loads it once.
	//
	//These entry points are declared inside !defined(_ARM_) in bluetoothapis.h; this module targets x64 desktop,
	//so they are available.

		//BluetoothSelectDevices invokes the common device-selection dialog. Raw pass-through - FALSE can mean
		//ERROR_CANCELLED (the user cancelled, a legitimate outcome), so no CheckReturn is applied and the caller
		//inspects the BOOL and GetLastError.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothSelectDevices( BLUETOOTH_SELECT_DEVICE_PARAMS* pbtsdp );

		//BluetoothSelectDevicesFree frees the memory returned by BluetoothSelectDevices. Raw pass-through - FALSE
		//means "nothing to free" (a legitimate no-op), so no CheckReturn is applied.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothSelectDevicesFree( BLUETOOTH_SELECT_DEVICE_PARAMS* pbtsdp );

}}}}//qor::win::api::BthProps

#endif//QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SELECTION