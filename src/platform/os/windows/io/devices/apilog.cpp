// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/apilog.md

#include "src/configuration/configuration.h"

#include <string>

#include "apilog.h"
#include "inffile.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

//setupapi.h:4901 defines the LogSeverity macro as DWORD, which would expand the phase-2
//qor::platform::win::LogSeverity enum in the bodies below (messagebox.cpp:33 precedent).
#undef LogSeverity

namespace qor { namespace io { namespace win { namespace devices {

	//The SDK text-log writers are ANSI-only (PCSTR MessageStr, setupapi.h - no W export), and
	//kernel32.h wraps MultiByteToWideChar but not WideCharToMultiByte. The formatted-writer hop
	//narrows the wide message here in plain C++ - one char per wchar - so non-ASCII text is a
	//lossy boundary (D161 section 4).
	static std::string NarrowToAnsi(const std::wstring& message)
	{
		std::string narrow;
		narrow.reserve(message.size());
		for (const wchar_t ch : message)
		{
			narrow.push_back(static_cast<char>(ch));
		}
		return narrow;
	}

	bool ApiLog::OpenLog(bool erase)
	{
		return qor::win::api::SetupApi::SetupOpenLog(erase ? TRUE : FALSE) != FALSE;
	}

	void ApiLog::CloseLog()
	{
		qor::win::api::SetupApi::SetupCloseLog();
	}

	bool ApiLog::LogError(const std::wstring& message, qor::platform::win::LogSeverity severity)
	{
		return qor::win::api::SetupApi::SetupLogErrorW(message.c_str(), static_cast<DWORD>(severity)) != FALSE;
	}

	//SP_LOG_TOKEN is DWORDLONG (spapidef.h:28, 64-bit); the plan pins the portable token to
	//std::uint32_t (D161 section 4). Defined LOGTOKEN_* values are small, so the 32-bit carry is
	//lossless for them - the discrepancy is recorded as a finding.
	std::uint32_t ApiLog::ThreadLogToken()
	{
		return static_cast<std::uint32_t>(qor::win::api::SetupApi::SetupGetThreadLogToken());
	}

	void ApiLog::SetThreadLogToken(std::uint32_t token)
	{
		qor::win::api::SetupApi::SetupSetThreadLogToken(static_cast<::SP_LOG_TOKEN>(token));
	}

	void ApiLog::WriteTextLogFormatted(std::uint32_t token, unsigned long category, unsigned long flags, const std::wstring& message)
	{
		const std::string narrow = NarrowToAnsi(message);
		qor::win::api::SetupApi::SetupWriteTextLog(static_cast<::SP_LOG_TOKEN>(token), static_cast<DWORD>(category), static_cast<DWORD>(flags), narrow.c_str());
	}

	void ApiLog::WriteTextLogErrorFormatted(std::uint32_t token, unsigned long category, unsigned long flags, unsigned long error, const std::wstring& message)
	{
		const std::string narrow = NarrowToAnsi(message);
		qor::win::api::SetupApi::SetupWriteTextLogError(static_cast<::SP_LOG_TOKEN>(token), static_cast<DWORD>(category), static_cast<DWORD>(flags), static_cast<DWORD>(error), narrow.c_str());
	}

	//Borrows the INF handle and a field-for-field copy of the line's context. The SDK may mutate the
	//context in place, so the copy keeps the borrowed InfLine untouched (inffile.cpp FindNextLine
	//precedent); InfContext and INFCONTEXT are layout-identical (D157 mapping).
	void ApiLog::WriteTextLogInfLine(std::uint32_t token, unsigned long flags, const InfFile& inf, const InfLine& line)
	{
		::INFCONTEXT context{};
		context.Inf = line.context().Inf;
		context.CurrentInf = line.context().CurrentInf;
		context.Section = line.context().Section;
		context.Line = line.context().Line;
		qor::win::api::SetupApi::SetupWriteTextLogInfLine(static_cast<::SP_LOG_TOKEN>(token), static_cast<DWORD>(flags), static_cast<::HINF>(inf.nativeHandle()), &context);
	}

}}}}//qor::io::win::devices