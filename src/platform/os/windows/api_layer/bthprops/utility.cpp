// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/utility.md

//Bluetooth utility entry points of bthprops.cpl.
//See utility.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "utility.h" //utility.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api { namespace BthProps {

	//BluetoothIsVersionAvailable reports whether the installed Bluetooth binaries support the given major and minor
	//versions. Returns BOOL; FALSE means the version is not available (a legitimate answer) as well as call
	//failure, so the raw Library::Call pass-through is used with no CheckReturn - the caller inspects the BOOL.
	BOOL BluetoothIsVersionAvailable( UCHAR MajorVersion, UCHAR MinorVersion )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(bthprops.cpl, BluetoothIsVersionAvailable );
		return Library::Call< BOOL, UCHAR, UCHAR >(pFunc, MajorVersion, MinorVersion);
	}

}}}}//qor::win::api::BthProps