// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/filelog.md

#include "src/configuration/configuration.h"

#include <filesystem>
#include <string>
#include <vector>

#include "filelog.h"
#include "src/qor/memory/reference/newref.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor {

	//TheFileLog() accessor - the SingletonInstancer gives out the one instance; the first call constructs it
	//(running the hybrid-initialization constructor). Follows the qor::platform::ThePlatform() precedent
	//(src/platform/platform.cpp:12-15).
	qor_pp_module_interface(QOR_WINDOWSDEVICES) ref_of<io::win::devices::FileLog>::type TheFileLog()
	{
		return new_ref<io::win::devices::FileLog>();
	}

}//qor

namespace qor { namespace io { namespace win { namespace devices {

	//The hybrid initialization parameters (D160 section 1): Initialize() fixes these before the first
	//TheFileLog(); otherwise the constructor falls back to the temp-directory default.
	std::wstring FileLog::s_path;
	unsigned long FileLog::s_flags = 0;
	bool FileLog::s_explicitInit = false;

	//Lifecycle. The constructor performs the hybrid initialization (D160 section 1): an explicit Initialize()
	//before the first TheFileLog() fixes the log path and flags; otherwise it self-initializes once with a
	//default qor_setupapi.log under the temp directory (standard library - no direct Win32 call) and flags 0.
	//The instance is never destructed by the caller (design section 4.7); Shutdown() terminates the log.

	FileLog::FileLog()
	{
		std::wstring logPath;
		unsigned long flags = 0;
		if (s_explicitInit)
		{
			logPath = s_path;
			flags = s_flags;
		}
		else
		{
			logPath = (std::filesystem::temp_directory_path() / std::filesystem::path(L"qor_setupapi.log")).wstring();
			flags = 0;
		}
		*m_handle.pptr() = qor::win::api::SetupApi::SetupInitializeFileLogW(logPath.c_str(), static_cast<DWORD>(flags));
	}

	FileLog::~FileLog()
	{
		//The instance is never destructed by the caller; Shutdown() terminates the log over
		//SetupTerminateFileLog. Nothing to release here.
	}

	//Hybrid initialization parameters (D160 section 1). Fixes the log path and flags when called before the
	//first TheFileLog(); the constructor then uses them instead of the temp-directory default.

	void FileLog::Initialize(const std::wstring& path, qor::platform::win::FileLogFlags flags)
	{
		s_path = path;
		s_flags = static_cast<unsigned long>(flags);
		s_explicitInit = true;
	}

	void FileLog::Shutdown()
	{
		//Terminate the log over SetupTerminateFileLog. Fetch the instance (self-initializing if needed) and
		//terminate its handle, clearing it so a terminated handle is never reused.
		ref_of<io::win::devices::FileLog>::type log = TheFileLog();
		if (log.IsNotNull())
		{
			FileLog* instance = log;
			if (instance->m_handle.ptr() != nullptr)
			{
				qor::win::api::SetupApi::SetupTerminateFileLog(static_cast<::HSPFILELOG>(instance->m_handle.ptr()));
				*instance->m_handle.pptr() = nullptr;
			}
		}
	}

	//Instance operations over the held HSPFILELOG. All compile-verified only (D160 section 5): the writers
	//write, and Query needs an entry the D151 rule cannot create.

	bool FileLog::WriteLog(const std::wstring& section, const std::wstring& source, const std::wstring& target,
		unsigned long checksum, const std::wstring& tagfile, const std::wstring& description,
		const std::wstring& other, qor::platform::win::FileLogFlags flags)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		//LogSectionName, DiskTagfile, DiskDescription and OtherInfo are optional (_In_opt_): empty maps to null.
		return qor::win::api::SetupApi::SetupLogFileW(
			static_cast<::HSPFILELOG>(m_handle.ptr()),
			section.empty() ? nullptr : section.c_str(),
			source.c_str(),
			target.c_str(),
			static_cast<DWORD>(checksum),
			tagfile.empty() ? nullptr : tagfile.c_str(),
			description.empty() ? nullptr : description.c_str(),
			other.empty() ? nullptr : other.c_str(),
			static_cast<DWORD>(flags)) != FALSE;
	}

	bool FileLog::RemoveEntry(const std::wstring& section, const std::wstring& target)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		//LogSectionName is optional (_In_opt_): empty maps to null.
		return qor::win::api::SetupApi::SetupRemoveFileLogEntryW(
			static_cast<::HSPFILELOG>(m_handle.ptr()),
			section.empty() ? nullptr : section.c_str(),
			target.c_str()) != FALSE;
	}

	std::wstring FileLog::Query(const std::wstring& section, const std::wstring& target, qor::platform::win::FileLogInfo info)
	{
		std::wstring result;
		if (m_handle.ptr() == nullptr)
		{
			return result;
		}
		//Two-pass via RequiredSize (the QueryDrives precedent). The first pass populates RequiredSize; its
		//normal FALSE (ERROR_INSUFFICIENT_BUFFER) is handled by the api_layer's per-call error handler.
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupQueryFileLogW(
			static_cast<::HSPFILELOG>(m_handle.ptr()),
			section.empty() ? nullptr : section.c_str(),
			target.c_str(),
			static_cast<::SetupFileLogInfo>(info),
			nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return result;
		}
		std::vector<wchar_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupQueryFileLogW(
			static_cast<::HSPFILELOG>(m_handle.ptr()),
			section.empty() ? nullptr : section.c_str(),
			target.c_str(),
			static_cast<::SetupFileLogInfo>(info),
			buffer.data(), requiredSize, &requiredSize) == FALSE)
		{
			return result;
		}
		result.assign(buffer.data(), requiredSize);
		return result;
	}

}}}} //qor::io::win::devices