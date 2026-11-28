// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/io/network/qor_sockets.md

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
#include "securesocket.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Network Sockets Module", qor_pp_module_ver_string );

	//SecureSocket is concrete and portable, so it registers itself for
	//new_ref<SecureSocket>(innerSocket, config, role) construction.
	static qor::TypeRegEntryWithParams< qor::io::network::SecureSocket, qor::io::network::SecureSocket, qor::ref_of<qor::io::network::Socket>::type&, qor::io::network::TlsConfig&, qor::io::network::Role& > regSecureSocket;
	return QORModule;
}
