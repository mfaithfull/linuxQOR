// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/apilog.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_APILOG
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_APILOG

#include <cstdint>
#include <format>
#include <string>
#include <utility>

#include "src/platform/os/windows/common/structures.h"
#include "infline.h"

namespace qor { namespace io { namespace win { namespace devices {

	class InfFile;

	//ApiLog: stateless statics over the process-global API log (design section 4.10).
	//ThreadLogToken/SetThreadLogToken carry std::uint32_t per D161 section 4 even though SP_LOG_TOKEN
	//is DWORDLONG (spapidef.h:28) - the defined LOGTOKEN_* values are small, so the carry is lossless.
	//The WriteTextLog/WriteTextLogError writers are std::format templates (D161 section 4) whose body
	//never names SetupApi: each formats to a std::wstring and forwards to the non-template formatted-writer
	//hop declared here and defined in apilog.cpp, which calls the setup.h variadic member with the
	//finished string and an empty varargs tail. WriteTextLogInfLine borrows const InfFile& +
	//const InfLine& through the phase-3 native-handle/context accessor. No system or winqor_api*
	//include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) ApiLog
	{
	public:

		//Log lifecycle and error reporting. OpenLog/LogError/CloseLog mutate process-global state or
		//write the log - compile-verified only (D151).
		static bool OpenLog(bool erase);
		static void CloseLog();
		static bool LogError(const std::wstring& message, qor::platform::win::LogSeverity severity);

		//Thread text-log token. D161 section 6 live case - returns without error on any host.
		static std::uint32_t ThreadLogToken();
		static void SetThreadLogToken(std::uint32_t token);

		//std::format writers (D161 section 4): the format string must be a compile-time constant.
		//Each formats to a std::wstring and forwards to the formatted-writer hop below.
		template <typename... Args>
		static void WriteTextLog(std::uint32_t token, unsigned long category, unsigned long flags, const std::format_string<Args...>& fmt, Args&&... args)
		{
			WriteTextLogFormatted(token, category, flags, std::format(fmt, std::forward<Args>(args)...));
		}

		template <typename... Args>
		static void WriteTextLogError(std::uint32_t token, unsigned long category, unsigned long flags, unsigned long error, const std::format_string<Args...>& fmt, Args&&... args)
		{
			WriteTextLogErrorFormatted(token, category, flags, error, std::format(fmt, std::forward<Args>(args)...));
		}

		//Borrows the INF handle and context through the phase-3 native-handle/context accessor.
		static void WriteTextLogInfLine(std::uint32_t token, unsigned long flags, const InfFile& inf, const InfLine& line);

		//Formatted-writer hop (D161 section 4): declared here, defined in apilog.cpp, where the setup.h
		//variadic member is called - no winqor_api* header appears in the template body above.
		static void WriteTextLogFormatted(std::uint32_t token, unsigned long category, unsigned long flags, const std::wstring& message);
		static void WriteTextLogErrorFormatted(std::uint32_t token, unsigned long category, unsigned long flags, unsigned long error, const std::wstring& message);
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_APILOG