// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/current/qor_current.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"
#include "src/qor/essentials/current/currentthread.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Current Process/Thread Module", qor_pp_module_ver_string );
	return QORModule;
}
