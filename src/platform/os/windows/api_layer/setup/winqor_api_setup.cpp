// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/winqor_api_setup.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "../kernel/kernel32.h"

//qor_pp_useswinapi resolves through GetModuleHandle, which only sees modules the
//process has already loaded. Nothing imports setupapi directly - every wrapper binds
//through GetProcAddress - so listing setupapi.lib on the link line is stripped by
//the linker and the DLL never loads. Load it once here so the bindings resolve.
namespace
{
	struct SetupApiLoader
	{
		SetupApiLoader()
		{
			::LoadLibrary(TEXT("setupapi"));
		}
	};

	const SetupApiLoader setupApiLoader;
}

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Windows API Setup Module", qor_pp_module_ver_string );
	return QORModule;
}