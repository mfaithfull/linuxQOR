// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/sgml.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"

#include "src/components/data/formats/sgml/sgml.h"
#include "src/components/data/formats/sgml/config/profiles.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: SGML Module", qor_pp_module_ver_string );
	return QORModule;
}
