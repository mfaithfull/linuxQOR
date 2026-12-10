// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/utility.md

#ifndef QOR_PP_H_OS_WINDOWS_API_BTHPROPS_UTILITY
#define QOR_PP_H_OS_WINDOWS_API_BTHPROPS_UTILITY

#include "../kernel/kernel32.h"
//The C level prototype for the bthprops.cpl utility entry points is declared by the Windows SDK in
//bluetoothapis.h - that header is the source of truth for the signatures in this namespace.
#include <bluetoothapis.h>


namespace qor { namespace win { namespace api { namespace BthProps {

	//Bluetooth utility entry points of bthprops.cpl (import library Bthprops.lib). These are runtime-bound via
	//GetProcAddress in utility.cpp (qor_pp_useswinapi), so there is no import library and no build-time dependency
	//on bthprops.cpl; the module bootstrap loads it once.
	//
	//BluetoothIsVersionAvailable is declared inside the KB942567 conditional in bluetoothapis.h (NTDDI_VERSION >
	//NTDDI_VISTASP1); this module pins NTDDI_VERSION to NTDDI_WIN11_GE, so it is available. It is only exported
	//by Bluetooth stacks version 2.1 and later.

		//BluetoothIsVersionAvailable reports whether the installed Bluetooth binaries support the given major and
		//minor versions. Raw pass-through - FALSE means the version is not available (a legitimate answer), so no
		//CheckReturn is applied and the caller inspects the BOOL.
		qor_pp_module_interface(QOR_WINDOWSAPITHPROPS) BOOL BluetoothIsVersionAvailable( UCHAR MajorVersion, UCHAR MinorVersion );

}}}}//qor::win::api::BthProps

#endif//QOR_PP_H_OS_WINDOWS_API_BTHPROPS_UTILITY