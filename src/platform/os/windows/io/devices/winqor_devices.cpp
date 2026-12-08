// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/winqor_devices.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"
#include "deviceinfolist.h"
#include "deviceinfo.h"
#include "deviceinterface.h"
#include "driverinfo.h"
#include "types.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Windows Devices Module", qor_pp_module_ver_string );
	return QORModule;
}