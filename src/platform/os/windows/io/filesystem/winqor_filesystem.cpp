// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/filesystem/winqor_filesystem.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"
#include "src/qor/memory/injection/typeidentity.h"
#include "src/framework/io/filesystem/ifilesystem.h"
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/factory/internalfactory.h"
#include "src/qor/memory/injection/typeregistry.h"
#include "src/qor/memory/injection/typeregentry.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/io/filesystem/stat.h"

#include <sys/stat.h>
#include "filesystem.h"
#include "file.h"
#include "pipe.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: Windows FileSystem Module", qor_pp_module_ver_string );

	//Register the Windows specific implementations
	static qor::TypeRegEntry< qor::io::win::FileSystem, qor::io::IFileSystem > regIFileSystem;
	static qor::TypeRegEntryWithParams< qor::io::win::File, qor::io::File, const qor::io::filesystem::Index&, int&, int& > regFile;
	static qor::TypeRegEntryWithParams< qor::io::win::Pipe, qor::io::Pipe, const string_t&, int&, int& > regPipe;
	return QORModule;
}
