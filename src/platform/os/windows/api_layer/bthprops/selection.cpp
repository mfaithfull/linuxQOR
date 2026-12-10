// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/selection.md

//Bluetooth device selection dialog entry points of bthprops.cpl.
//See selection.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "selection.h" //selection.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api { namespace BthProps {

	//BluetoothSelectDevices invokes the common device-selection dialog. Returns BOOL; FALSE can mean
	//ERROR_CANCELLED (the user cancelled, a legitimate outcome) as well as call failure, so the raw Library::Call
	//pass-through is used with no CheckReturn - the caller inspects the BOOL and GetLastError.
	BOOL BluetoothSelectDevices( BLUETOOTH_SELECT_DEVICE_PARAMS* pbtsdp )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSelectDevices );
		return Library::Call< BOOL, BLUETOOTH_SELECT_DEVICE_PARAMS* >(pFunc, pbtsdp);
	}

	//BluetoothSelectDevicesFree frees the memory returned by BluetoothSelectDevices. Returns BOOL; FALSE means
	//"nothing to free" (a legitimate no-op), so the raw Library::Call pass-through is used with no CheckReturn -
	//the caller inspects the BOOL.
	BOOL BluetoothSelectDevicesFree( BLUETOOTH_SELECT_DEVICE_PARAMS* pbtsdp )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSelectDevicesFree );
		return Library::Call< BOOL, BLUETOOTH_SELECT_DEVICE_PARAMS* >(pFunc, pbtsdp);
	}

}}}}//qor::win::api::BthProps