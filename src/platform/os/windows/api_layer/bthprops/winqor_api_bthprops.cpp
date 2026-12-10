// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/bthprops/winqor_api_bthprops.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "../kernel/kernel32.h"

//qor_pp_useswinapi resolves through GetModuleHandle, which only sees modules the process has already
//loaded. Nothing imports bthprops.cpl directly - every wrapper binds through GetProcAddress - so listing
//Bthprops.lib on the link line is stripped by the linker and the DLL never loads. Load it once here so
//the bindings resolve. bthprops.cpl (not bthprops.dll) is the loadable image name for these exports.
namespace
{
	struct BthPropsLoader
	{
		BthPropsLoader()
		{
			::LoadLibrary(TEXT("bthprops.cpl"));
		}
	};

	const BthPropsLoader bthPropsLoader;
}

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Windows API Bluetooth Props Module", qor_pp_module_ver_string );
	return QORModule;
}