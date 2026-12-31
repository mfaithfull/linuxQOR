// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/linux/ui/x/qurses/linqor_qurses.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/factory/internalfactory.h"
#include "src/qor/memory/injection/typeregistry.h"
#include "src/qor/memory/injection/typeregentry.h"
#include "src/qor/memory/reference/newref.h"

#include "qursesx11.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Linux Qurses Module", qor_pp_module_ver_string );
	//Register the Linux specific implementation of Qurses
	static qor::TypeRegEntry< qor::ui::lin::x::Qurses, qor::ui::Qurses > regQurses;
	return QORModule;
}