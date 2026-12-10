// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/bluetooth/qor_bthdeviceservice.md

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
#include "deviceservice.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Bluetooth Device Service Module", qor_pp_module_ver_string );

	static qor::TypeRegEntry< qor::io::bluetooth::DeviceService, qor::io::bluetooth::DeviceService > regDeviceService;
	return QORModule;
}