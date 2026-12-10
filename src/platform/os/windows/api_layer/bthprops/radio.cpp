// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/radio.md

//Bluetooth radio enumeration and information entry points of bthprops.cpl.
//See radio.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "radio.h" //radio.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api { namespace BthProps {

	//BluetoothFindFirstRadio begins the enumeration of local Bluetooth radios. The export takes a
	//BLUETOOTH_FIND_RADIO_PARAMS pointer and a HANDLE* out-parameter. Returns HBLUETOOTH_RADIO_FIND
	//(void*); NULL on failure, including ERROR_NO_MORE_ITEMS when no radios are present, so the raw
	//Library::Call pass-through is used with no CheckReturn - the caller inspects the handle.
	void* BluetoothFindFirstRadio( const BLUETOOTH_FIND_RADIO_PARAMS* pbtfrp, HANDLE* phRadio )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothFindFirstRadio );
		return Library::Call< void*, const BLUETOOTH_FIND_RADIO_PARAMS*, HANDLE* >(pFunc, pbtfrp, phRadio);
	}

	//BluetoothFindNextRadio advances the enumeration. Returns BOOL; FALSE past the last radio
	//(ERROR_NO_MORE_ITEMS, the normal enumeration stop) or on failure, so the raw Library::Call
	//pass-through is used with no CheckReturn - the caller inspects the BOOL.
	BOOL BluetoothFindNextRadio( void* hFind, HANDLE* phRadio )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothFindNextRadio );
		return Library::Call< BOOL, void*, HANDLE* >(pFunc, hFind, phRadio);
	}

	//BluetoothFindRadioClose closes an HBLUETOOTH_RADIO_FIND handle. Returns BOOL; FALSE is a genuine
	//failure (the close failed), so it is checked with BoolCheck.
	BOOL BluetoothFindRadioClose( void* hFind )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothFindRadioClose );
		CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, void* >(pFunc, hFind);
		return bResult;
	}

	//BluetoothGetRadioInfo retrieves BLUETOOTH_RADIO_INFO for the radio. Returns DWORD; ERROR_SUCCESS
	//(0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD> (passes on 0), not BoolCheck (which would invert the test).
	DWORD BluetoothGetRadioInfo( void* hRadio, PBLUETOOTH_RADIO_INFO pRadioInfo )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothGetRadioInfo );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, void*, PBLUETOOTH_RADIO_INFO >(pFunc, hRadio, pRadioInfo);
		return dwResult;
	}

	//BluetoothIsConnectable reports whether the radio is connectable. Returns BOOL; FALSE means the
	//radio is not connectable (a legitimate state) as well as call failure, so the raw Library::Call
	//pass-through is used with no CheckReturn - the caller inspects the BOOL.
	BOOL BluetoothIsConnectable( void* hRadio )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothIsConnectable );
		return Library::Call< BOOL, void* >(pFunc, hRadio);
	}

}}}}//qor::win::api::BthProps