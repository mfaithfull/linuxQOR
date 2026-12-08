// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/registry/winqor_api_registry.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "registry.h" //registry.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Windows API Registry Module", qor_pp_module_ver_string );
	return QORModule;
}

namespace qor { namespace win { namespace api {

	//advapi32 is loaded by the process on most installs, but the binding resolves
	//through GetModuleHandle, so load it explicitly the same way winqor_api_setup
	//loads setupapi - the link line alone is stripped by the linker.
	namespace
	{
		struct AdvApi32Loader
		{
			AdvApi32Loader()
			{
				::LoadLibrary(TEXT("advapi32"));
			}
		};

		const AdvApi32Loader advApi32Loader;
	}

	//RegCloseKey closes an open registry key handle. The SDK declares it at winreg.h:244 as
	//LSTATUS APIENTRY RegCloseKey(_In_ HKEY hKey); LSTATUS signals success with ERROR_SUCCESS (0),
	//so the return is checked with TSuccessCheck<LSTATUS> (D163), not BoolCheck - BoolCheck passes
	//on nonzero, which would invert the success test for an LSTATUS return.
	LSTATUS RegistryApi::RegCloseKey( HKEY hKey )
	{
		qor_pp_fcontext;
		Win32ErrorHandler _;
		qor_pp_useswinapi(advapi32, RegCloseKey );
		CheckReturn< LSTATUS, TSuccessCheck< LSTATUS > >::TType lStatus = Library::Call< LSTATUS, HKEY >(pFunc, hKey);
		return lStatus;
	}

}}}//qor::win::api