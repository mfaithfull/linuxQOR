// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/servicemgmt.md

//Bluetooth service management entry points of bthprops.cpl.
//See servicemgmt.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "servicemgmt.h" //servicemgmt.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api { namespace BthProps {

	//BluetoothSetLocalServiceInfo changes the local service information advertised by the radio(s). Returns DWORD;
	//ERROR_SUCCESS (0) signals success and any other Win32 code is a failure, so it is checked with
	//TSuccessCheck<DWORD>.
	DWORD BluetoothSetLocalServiceInfo( void* hRadioIn, const GUID* pClassGuid, ULONG ulInstance, const BLUETOOTH_LOCAL_SERVICE_INFO* pServiceInfoIn )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSetLocalServiceInfo );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, void*, const GUID*, ULONG, const BLUETOOTH_LOCAL_SERVICE_INFO* >(pFunc, hRadioIn, pClassGuid, ulInstance, pServiceInfoIn);
		return dwResult;
	}

	//BluetoothSetServiceState enables or disables a service for a device. Returns DWORD; ERROR_SUCCESS (0) signals
	//success and any other Win32 code is a failure, so it is checked with TSuccessCheck<DWORD>.
	DWORD BluetoothSetServiceState( void* hRadio, const BLUETOOTH_DEVICE_INFO* pbtdi, const GUID* pGuidService, DWORD dwServiceFlags )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothSetServiceState );
		CheckReturn< DWORD, TSuccessCheck< DWORD > >::TType dwResult = Library::Call< DWORD, void*, const BLUETOOTH_DEVICE_INFO*, const GUID*, DWORD >(pFunc, hRadio, pbtdi, pGuidService, dwServiceFlags);
		return dwResult;
	}

}}}}//qor::win::api::BthProps