// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/management.md

//Bluetooth device management entry points of bthprops.cpl.
//See management.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "management.h" //management.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api { namespace BthProps {

	//BluetoothUpdateDeviceRecord updates the computer's local cache about the device. Returns DWORD;
	//ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothUpdateDeviceRecord( const BLUETOOTH_DEVICE_INFO* pbtdi )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothUpdateDeviceRecord );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, const BLUETOOTH_DEVICE_INFO* >(pFunc, pbtdi);
		return dwResult;
	}

	//BluetoothRemoveDevice deletes the authentication (bond) between the computer and the device. Returns
	//DWORD; ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothRemoveDevice( const BLUETOOTH_ADDRESS* pAddress )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothRemoveDevice );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, const BLUETOOTH_ADDRESS* >(pFunc, pAddress);
		return dwResult;
	}

	//BluetoothDisplayDeviceProperties invokes the device info property sheet. Returns BOOL; FALSE means the
	//property page was not displayed (a genuine failure), so it is checked with BoolCheck.
	BOOL BluetoothDisplayDeviceProperties( ::HWND hwndParent, BLUETOOTH_DEVICE_INFO* pbtdi )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothDisplayDeviceProperties );
		CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, BLUETOOTH_DEVICE_INFO* >(pFunc, hwndParent, pbtdi);
		return bResult;
	}

}}}}//qor::win::api::BthProps