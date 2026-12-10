// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/discovery.md

//Bluetooth device discovery and enumeration entry points of bthprops.cpl.
//See discovery.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "discovery.h" //discovery.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api { namespace BthProps {

	//BluetoothFindFirstDevice begins the enumeration of Bluetooth devices. Returns HBLUETOOTH_DEVICE_FIND
	//(void*); NULL on failure, including ERROR_NO_MORE_ITEMS when no devices are present, so the raw
	//Library::Call pass-through is used with no CheckReturn - the caller inspects the handle.
	void* BluetoothFindFirstDevice( const BLUETOOTH_DEVICE_SEARCH_PARAMS* pbtsp, BLUETOOTH_DEVICE_INFO* pbtdi )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothFindFirstDevice );
		return Library::Call< void*, const BLUETOOTH_DEVICE_SEARCH_PARAMS*, BLUETOOTH_DEVICE_INFO* >(pFunc, pbtsp, pbtdi);
	}

	//BluetoothFindNextDevice advances the enumeration. Returns BOOL; FALSE past the last device
	//(ERROR_NO_MORE_ITEMS, the normal enumeration stop) or on failure, so the raw Library::Call
	//pass-through is used with no CheckReturn - the caller inspects the BOOL.
	BOOL BluetoothFindNextDevice( void* hFind, BLUETOOTH_DEVICE_INFO* pbtdi )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothFindNextDevice );
		return Library::Call< BOOL, void*, BLUETOOTH_DEVICE_INFO* >(pFunc, hFind, pbtdi);
	}

	//BluetoothFindDeviceClose closes an HBLUETOOTH_DEVICE_FIND handle. Returns BOOL; FALSE is a genuine
	//failure (the close failed), so it is checked with BoolCheck.
	BOOL BluetoothFindDeviceClose( void* hFind )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothFindDeviceClose );
		CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, void* >(pFunc, hFind);
		return bResult;
	}

	//BluetoothGetDeviceInfo retrieves BLUETOOTH_DEVICE_INFO for a remote device. Returns DWORD; ERROR_SUCCESS
	//(0) signals success and any other Win32 code is a failure, so it is checked with TSuccessCheck<DWORD>.
	DWORD BluetoothGetDeviceInfo( void* hRadio, BLUETOOTH_DEVICE_INFO* pbtdi )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothGetDeviceInfo );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, void*, BLUETOOTH_DEVICE_INFO* >(pFunc, hRadio, pbtdi);
		return dwResult;
	}

	//BluetoothIsDiscoverable reports whether the radio(s) are discoverable. Returns BOOL; FALSE means not
	//discoverable (a legitimate state) as well as call failure, so the raw Library::Call pass-through is used
	//with no CheckReturn - the caller inspects the BOOL.
	BOOL BluetoothIsDiscoverable( void* hRadio )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothIsDiscoverable );
		return Library::Call< BOOL, void* >(pFunc, hRadio);
	}

	//BluetoothEnableDiscovery changes the discovery state of the radio(s). Returns BOOL; FALSE means the state
	//was not changed (a genuine failure), so it is checked with BoolCheck.
	BOOL BluetoothEnableDiscovery( void* hRadio, BOOL fEnabled )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothEnableDiscovery );
		CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, void*, BOOL >(pFunc, hRadio, fEnabled);
		return bResult;
	}

	//BluetoothEnableIncomingConnections enables/disables a radio's acceptance of incoming connections. Returns
	//BOOL; FALSE means the state was not changed (a genuine failure), so it is checked with BoolCheck.
	BOOL BluetoothEnableIncomingConnections( void* hRadio, BOOL fEnabled )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothEnableIncomingConnections );
		CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, void*, BOOL >(pFunc, hRadio, fEnabled);
		return bResult;
	}

}}}}//qor::win::api::BthProps