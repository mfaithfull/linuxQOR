// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/filelog.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_FILELOG
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_FILELOG

#include <string>

#include "src/qor/memory/instance/singleton.h"
#include "src/qor/memory/reference/reference.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/common/structures.h"

namespace qor { namespace io { namespace win { namespace devices {

	//FileLog: singleton over the native HSPFILELOG held as PrimitiveHandle, wrapping the process-wide setup
	//file log (design section 4.7). Hybrid initialization (D160 section 1): a static Initialize(path, flags)
	//called before the first TheFileLog() fixes the log path and flags; otherwise TheFileLog() self-initializes
	//once with a default qor_setupapi.log under std::filesystem::temp_directory_path() and flags 0. Shutdown()
	//terminates the log. The instance operations WriteLog, RemoveEntry and Query run over the held handle and
	//are compile-verified only (D160 section 5). Singleton mechanics follow the qor::platform::Platform
	//precedent (src/platform/platform.h:54-57). No system or winqor_api* include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) FileLog
	{
	public:

		FileLog();
		~FileLog();

		FileLog(const FileLog&) = delete;
		FileLog& operator=(const FileLog&) = delete;

		//Hybrid initialization parameters (D160 section 1). Fixes the log path and flags when called before
		//the first TheFileLog(); otherwise the singleton self-initializes with the temp-directory default.
		static void Initialize(const std::wstring& path, qor::platform::win::FileLogFlags flags);

		//Terminates the log over SetupTerminateFileLog. The instance is never destructed by the caller.
		static void Shutdown();

		//Instance operations over the held HSPFILELOG. All compile-verified only (D160 section 5): the writers
		//write, and Query needs an entry the D151 rule cannot create.
		bool WriteLog(const std::wstring& section, const std::wstring& source, const std::wstring& target,
			unsigned long checksum, const std::wstring& tagfile, const std::wstring& description,
			const std::wstring& other, qor::platform::win::FileLogFlags flags);

		bool RemoveEntry(const std::wstring& section, const std::wstring& target);

		std::wstring Query(const std::wstring& section, const std::wstring& target, qor::platform::win::FileLogInfo info);

	private:

		qor::platform::win::PrimitiveHandle m_handle;

		static std::wstring s_path;
		static unsigned long s_flags;
		static bool s_explicitInit;
	};

}}}} //qor::io::win::devices

namespace qor {
	qor_pp_declare_instancer_of(io::win::devices::FileLog, SingletonInstancer);
	qor_pp_module_interface(QOR_WINDOWSDEVICES) ref_of<io::win::devices::FileLog>::type TheFileLog();
}//qor

#endif //QOR_PP_H_OS_WINDOWS_IO_DEVICES_FILELOG