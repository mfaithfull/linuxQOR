// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/servicemgmt.md

#ifndef QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SERVICEMGMT
#define QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SERVICEMGMT

#include "../kernel/kernel32.h"
//The C level prototypes for the bthprops.cpl service management entry points are declared by the Windows SDK in
//bluetoothapis.h - that header is the source of truth for the signatures in this namespace.
#include <bluetoothapis.h>


namespace qor { namespace win { namespace api { namespace BthProps {

	//Bluetooth service management entry points of bthprops.cpl (import library Bthprops.lib). These are
	//runtime-bound via GetProcAddress in servicemgmt.cpp (qor_pp_useswinapi), so there is no import library and
	//no build-time dependency on bthprops.cpl; the module bootstrap loads it once.
	//
	//Handle entry points are spelled void* where the SDK uses HANDLE: the SDK declares it as a typedef over void*
	//(winnt.h), so void* is the SDK-equivalent spelling.

		//BluetoothSetLocalServiceInfo changes the local service information advertised by the radio(s).
		//ERROR_SUCCESS (0) on success, a Win32 error code otherwise (checked with TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSetLocalServiceInfo( void* hRadioIn, const GUID* pClassGuid, ULONG ulInstance, const BLUETOOTH_LOCAL_SERVICE_INFO* pServiceInfoIn );

		//BluetoothSetServiceState enables or disables a service for a device. ERROR_SUCCESS (0) on success, a Win32
		//error code otherwise (checked with TSuccessCheck<DWORD>).
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) DWORD BluetoothSetServiceState( void* hRadio, const BLUETOOTH_DEVICE_INFO* pbtdi, const GUID* pGuidService, DWORD dwServiceFlags );

}}}}//qor::win::api::BthProps

#endif//QOR_PP_H_OS_WINDOWS_API_BTHPROPS_SERVICEMGMT