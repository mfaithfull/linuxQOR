// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/inffile.md

#include "src/configuration/configuration.h"

#include "inffile.h"
#include "src/platform/os/windows/ui/gui/window.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//The AW-bound setup.h members declare PCSTR buffers while qor_pp_unicode binds their
	//*W exports, so the wide bytes are handed over as-is.
	static PCSTR WideSetupParam(const std::wstring* text)
	{
		if (text == nullptr || text->empty())
		{
			return nullptr;
		}
		return reinterpret_cast<PCSTR>(text->c_str());
	}

	//File-local bridge (D158 section 2): FileQueueProgress -> PSP_FILE_CALLBACK_W. The thunk pins the
	//std::function for the call's duration through the callback's Context parameter. Param1 is a
	//FILEPATHS pointer on the per-file notifications the SDK documents (um/SetupAPI.h:494-496); its
	//Target (or Source) becomes the context info. The bool folds to FILEOP_DOIT/FILEOP_ABORT. Null
	//progress is never wired through this thunk - the install bodies pass a null MsgHandler instead.
	static UINT CALLBACK FileProgressThunk(PVOID Context, UINT Notification, UINT_PTR Param1, UINT_PTR Param2)
	{
		const auto* progress = static_cast<const FileQueueProgress*>(Context);
		if (progress == nullptr)
		{
			return FILEOP_ABORT;
		}
		std::wstring contextInfo;
		switch (Notification)
		{
		case SPFILENOTIFY_STARTCOPY:
		case SPFILENOTIFY_ENDCOPY:
		case SPFILENOTIFY_COPYERROR:
		case SPFILENOTIFY_STARTDELETE:
		case SPFILENOTIFY_ENDDELETE:
		case SPFILENOTIFY_DELETEERROR:
		case SPFILENOTIFY_STARTRENAME:
		case SPFILENOTIFY_ENDRENAME:
		case SPFILENOTIFY_RENAMEERROR:
		case SPFILENOTIFY_FILEOPDELAYED:
			if (Param1 != 0)
			{
				const FILEPATHS_W* paths = reinterpret_cast<const FILEPATHS_W*>(Param1);
				if (paths->Target != nullptr)
				{
					contextInfo.assign(paths->Target);
				}
				else if (paths->Source != nullptr)
				{
					contextInfo.assign(paths->Source);
				}
			}
			break;
		default:
			break;
		}
		return (*progress)(Notification, contextInfo) ? FILEOP_DOIT : FILEOP_ABORT;
	}

	InfFile::InfFile()
		: m_handle(nullptr)
	{
	}

	InfFile::InfFile(const std::wstring& infFileName, const std::wstring* infClass, qor::platform::win::InfStyle style, qor::ref_of<qor::platform::win::Window>::type owner)
		: m_handle(nullptr)
	{
		Open(infFileName, infClass, style, nullptr);
	}

	InfFile::InfFile(void* h)
		: m_handle(h)
	{
	}

	InfFile::InfFile(InfFile&& src) noexcept
		: m_handle(src.m_handle.ptr())
	{
		*src.m_handle.pptr() = nullptr;
	}

	InfFile& InfFile::operator=(InfFile&& src) noexcept
	{
		if (this != &src)
		{
			void* released = m_handle.ptr();
			if (released != nullptr)
			{
				qor::win::api::SetupApi::SetupCloseInfFile(static_cast<HINF>(released));
			}
			*m_handle.pptr() = *src.m_handle.pptr();
			*src.m_handle.pptr() = nullptr;
		}
		return *this;
	}

	InfFile::~InfFile()
	{
		void* h = m_handle.ptr();
		if (h != nullptr)
		{
			qor::win::api::SetupApi::SetupCloseInfFile(static_cast<HINF>(h));
			*m_handle.pptr() = nullptr;
		}
	}

	void* InfFile::Detach()
	{
		void* h = m_handle.ptr();
		*m_handle.pptr() = nullptr;
		return h;
	}

	InfFile::operator bool() const
	{
		return m_handle.ptr() != nullptr;
	}

	bool InfFile::IsNull() const
	{
		return m_handle.ptr() == nullptr;
	}

	void* InfFile::nativeHandle() const
	{
		return m_handle.ptr();
	}

	//Slice 1: INF lifecycle and line search

	bool InfFile::Open(const std::wstring& fileName, const std::wstring* infClass, qor::platform::win::InfStyle style, unsigned long* errorLine)
	{
		UINT errorLineLocal{};
		HINF h = qor::win::api::SetupApi::SetupOpenInfFile(
			WideSetupParam(&fileName),
			WideSetupParam(infClass),
			static_cast<DWORD>(style),
			&errorLineLocal);
		if (h != nullptr && h != INVALID_HANDLE_VALUE)
		{
			*m_handle.pptr() = h;
			if (errorLine != nullptr)
			{
				*errorLine = errorLineLocal;
			}
			return true;
		}
		return false;
	}

	bool InfFile::OpenMaster()
	{
		HINF h = qor::win::api::SetupApi::SetupOpenMasterInf();
		if (h != nullptr && h != INVALID_HANDLE_VALUE)
		{
			*m_handle.pptr() = h;
			return true;
		}
		return false;
	}

	bool InfFile::Append(const std::wstring& fileName, unsigned long* errorLine)
	{
		UINT errorLineLocal{};
		BOOL result = qor::win::api::SetupApi::SetupOpenAppendInfFile(
			WideSetupParam(&fileName),
			static_cast<HINF>(m_handle.ptr()),
			&errorLineLocal);
		if (errorLine != nullptr)
		{
			*errorLine = errorLineLocal;
		}
		return result != FALSE;
	}

	bool InfFile::FindFirstLine(const std::wstring& section, const std::wstring& key, InfLine& line)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::INFCONTEXT context{};
		BOOL result = qor::win::api::SetupApi::SetupFindFirstLine(
			static_cast<HINF>(m_handle.ptr()),
			WideSetupParam(&section),
			WideSetupParam(&key),
			&context);
		if (result != FALSE)
		{
			line.context().Inf = context.Inf;
			line.context().CurrentInf = context.CurrentInf;
			line.context().Section = context.Section;
			line.context().Line = context.Line;
			return true;
		}
		return false;
	}

	bool InfFile::FindNextLine(InfLine& line)
	{
		::INFCONTEXT contextIn{};
		contextIn.Inf = line.context().Inf;
		contextIn.CurrentInf = line.context().CurrentInf;
		contextIn.Section = line.context().Section;
		contextIn.Line = line.context().Line;
		::INFCONTEXT contextOut{};
		BOOL result = qor::win::api::SetupApi::SetupFindNextLine(&contextIn, &contextOut);
		if (result != FALSE)
		{
			line.context().Inf = contextOut.Inf;
			line.context().CurrentInf = contextOut.CurrentInf;
			line.context().Section = contextOut.Section;
			line.context().Line = contextOut.Line;
			return true;
		}
		return false;
	}

	bool InfFile::FindNextMatchLine(const InfLine& current, const std::wstring& key, InfLine& line)
	{
		::INFCONTEXT contextIn{};
		contextIn.Inf = current.context().Inf;
		contextIn.CurrentInf = current.context().CurrentInf;
		contextIn.Section = current.context().Section;
		contextIn.Line = current.context().Line;
		::INFCONTEXT contextOut{};
		BOOL result = qor::win::api::SetupApi::SetupFindNextMatchLine(
			&contextIn,
			WideSetupParam(&key),
			&contextOut);
		if (result != FALSE)
		{
			line.context().Inf = contextOut.Inf;
			line.context().CurrentInf = contextOut.CurrentInf;
			line.context().Section = contextOut.Section;
			line.context().Line = contextOut.Line;
			return true;
		}
		return false;
	}

	//Slice 2: field reads and actual-models section

	unsigned long InfFile::FieldCount(const InfLine& line)
	{
		::INFCONTEXT context{};
		context.Inf = line.context().Inf;
		context.CurrentInf = line.context().CurrentInf;
		context.Section = line.context().Section;
		context.Line = line.context().Line;
		return static_cast<unsigned long>(qor::win::api::SetupApi::SetupGetFieldCount(&context));
	}

	bool InfFile::GetStringField(const InfLine& line, unsigned long fieldIndex, std::wstring& value)
	{
		::INFCONTEXT context{};
		context.Inf = line.context().Inf;
		context.CurrentInf = line.context().CurrentInf;
		context.Section = line.context().Section;
		context.Line = line.context().Line;
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupGetStringField(&context, static_cast<DWORD>(fieldIndex), nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize + 1);
		if (qor::win::api::SetupApi::SetupGetStringField(&context, static_cast<DWORD>(fieldIndex), reinterpret_cast<PSTR>(buffer.data()), requiredSize + 1, &requiredSize) == FALSE)
		{
			return false;
		}
		value.assign(buffer.data());
		return true;
	}

	bool InfFile::GetIntField(const InfLine& line, unsigned long fieldIndex, int& value)
	{
		::INFCONTEXT context{};
		context.Inf = line.context().Inf;
		context.CurrentInf = line.context().CurrentInf;
		context.Section = line.context().Section;
		context.Line = line.context().Line;
		int integerValue{};
		BOOL result = qor::win::api::SetupApi::SetupGetIntField(&context, static_cast<DWORD>(fieldIndex), &integerValue);
		if (result != FALSE)
		{
			value = integerValue;
			return true;
		}
		return false;
	}

	bool InfFile::GetMultiSzField(const InfLine& line, unsigned long fieldIndex, std::vector<std::wstring>& values)
	{
		::INFCONTEXT context{};
		context.Inf = line.context().Inf;
		context.CurrentInf = line.context().CurrentInf;
		context.Section = line.context().Section;
		context.Line = line.context().Line;
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupGetMultiSzField(&context, static_cast<DWORD>(fieldIndex), nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<char> buffer(requiredSize * sizeof(wchar_t));
		if (qor::win::api::SetupApi::SetupGetMultiSzField(&context, static_cast<DWORD>(fieldIndex), buffer.data(), requiredSize, &requiredSize) == FALSE)
		{
			return false;
		}
		values.clear();
		const wchar_t* current = reinterpret_cast<wchar_t*>(buffer.data());
		const wchar_t* end = current + requiredSize;
		while (current < end && *current != L'\0')
		{
			values.emplace_back(current);
			current += wcslen(current) + 1;
		}
		return true;
	}

	bool InfFile::GetBinaryField(const InfLine& line, unsigned long fieldIndex, std::vector<uint8_t>& value)
	{
		::INFCONTEXT context{};
		context.Inf = line.context().Inf;
		context.CurrentInf = line.context().CurrentInf;
		context.Section = line.context().Section;
		context.Line = line.context().Line;
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupGetBinaryField(&context, static_cast<DWORD>(fieldIndex), nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<uint8_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupGetBinaryField(&context, static_cast<DWORD>(fieldIndex), buffer.data(), requiredSize, &requiredSize) == FALSE)
		{
			return false;
		}
		value.assign(buffer.begin(), buffer.begin() + requiredSize);
		return true;
	}

	bool InfFile::GetActualModelsSection(const InfLine& line, std::wstring& sectionWithExt)
	{
		::INFCONTEXT context{};
		context.Inf = line.context().Inf;
		context.CurrentInf = line.context().CurrentInf;
		context.Section = line.context().Section;
		context.Line = line.context().Line;
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupDiGetActualModelsSectionW(&context, nullptr, nullptr, 0, &requiredSize, nullptr);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupDiGetActualModelsSectionW(&context, nullptr, buffer.data(), requiredSize, &requiredSize, nullptr) == FALSE)
		{
			return false;
		}
		sectionWithExt.assign(buffer.data(), requiredSize);
		return true;
	}

	//Slice 3: line metadata and actual-section resolution

	bool InfFile::GetLineByIndex(const std::wstring& section, unsigned long index, InfLine& line)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::INFCONTEXT context{};
		BOOL result = qor::win::api::SetupApi::SetupGetLineByIndex(
			static_cast<HINF>(m_handle.ptr()),
			WideSetupParam(&section),
			static_cast<DWORD>(index),
			&context);
		if (result != FALSE)
		{
			line.context().Inf = context.Inf;
			line.context().CurrentInf = context.CurrentInf;
			line.context().Section = context.Section;
			line.context().Line = context.Line;
			return true;
		}
		return false;
	}

	long InfFile::GetLineCount(const std::wstring& section)
	{
		if (m_handle.ptr() == nullptr)
		{
			return -1;
		}
		return static_cast<long>(qor::win::api::SetupApi::SetupGetLineCount(
			static_cast<HINF>(m_handle.ptr()),
			WideSetupParam(&section)));
	}

	bool InfFile::GetLineText(const InfLine& line, const std::wstring& section, const std::wstring& key, std::wstring& text)
	{
		::INFCONTEXT context{};
		context.Inf = line.context().Inf;
		context.CurrentInf = line.context().CurrentInf;
		context.Section = line.context().Section;
		context.Line = line.context().Line;
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupGetLineText(&context, static_cast<HINF>(m_handle.ptr()), WideSetupParam(&section), WideSetupParam(&key), nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize + 1);
		if (qor::win::api::SetupApi::SetupGetLineText(&context, static_cast<HINF>(m_handle.ptr()), WideSetupParam(&section), WideSetupParam(&key), reinterpret_cast<PSTR>(buffer.data()), requiredSize + 1, &requiredSize) == FALSE)
		{
			return false;
		}
		text.assign(buffer.data());
		return true;
	}

	bool InfFile::GetActualSectionToInstall(const std::wstring& sectionName, std::wstring& sectionWithExt)
	{
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupDiGetActualSectionToInstallW(
			static_cast<HINF>(m_handle.ptr()),
			sectionName.c_str(),
			nullptr, 0, &requiredSize, nullptr);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupDiGetActualSectionToInstallW(
			static_cast<HINF>(m_handle.ptr()),
			sectionName.c_str(),
			buffer.data(), requiredSize, &requiredSize, nullptr) == FALSE)
		{
			return false;
		}
		sectionWithExt.assign(buffer.data(), requiredSize);
		return true;
	}

	bool InfFile::GetActualSectionToInstallEx(const std::wstring& sectionName, std::wstring& sectionWithExt)
	{
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupDiGetActualSectionToInstallExW(
			static_cast<HINF>(m_handle.ptr()),
			sectionName.c_str(),
			nullptr,
			nullptr, 0, &requiredSize, nullptr, nullptr);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupDiGetActualSectionToInstallExW(
			static_cast<HINF>(m_handle.ptr()),
			sectionName.c_str(),
			nullptr,
			buffer.data(), requiredSize, &requiredSize, nullptr, nullptr) == FALSE)
		{
			return false;
		}
		sectionWithExt.assign(buffer.data(), requiredSize);
		return true;
	}

	//Slice 4: section enumeration and verification

	bool InfFile::EnumSections(std::vector<std::wstring>& sections)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		UINT sizeNeeded = 0;
		qor::win::api::SetupApi::SetupEnumInfSectionsW(static_cast<HINF>(m_handle.ptr()), 0, nullptr, 0, &sizeNeeded);
		if (sizeNeeded == 0)
		{
			sections.clear();
			return true;
		}
		sections.clear();
		UINT index = 0;
		UINT bufferSize = sizeNeeded;
		std::vector<wchar_t> buffer(bufferSize);
		while (true)
		{
			if (qor::win::api::SetupApi::SetupEnumInfSectionsW(
				static_cast<HINF>(m_handle.ptr()), index, buffer.data(), bufferSize, &sizeNeeded) != FALSE)
			{
				sections.emplace_back(buffer.data());
				++index;
				continue;
			}
			if (sizeNeeded > bufferSize)
			{
				bufferSize = sizeNeeded;
				buffer.assign(bufferSize, L'\0');
				continue;
			}
			break;
		}
		return true;
	}

	bool InfFile::VerifyInfFile(const std::wstring& infName)
	{
		return qor::win::api::SetupApi::SetupVerifyInfFileW(
			infName.c_str(),
			nullptr,
			nullptr) != FALSE;
	}

	//Install surface (InstallSourceResolution slice 1). The install family declares clean A/W pairs
	//with PCWSTR on the W variants, so the wide strings pass through as-is (no WideSetupParam). All
	//bodies are mutating: compile-verified only, never executed (D151). DeviceInfoSet/DeviceInfoData
	//and the reserved parameters are optional/reserved and pass null - the design assigns these
	//installs to InfFile without a live device (design section 4.3).

	//SetupInstallFromInfSectionW: owner window via nullable ref_of<Window>::type (D149), RelativeKeyRoot
	//via nullable RegKey* (D158 section 2), the file callback bridged through FileProgressThunk.
	bool InfFile::InstallFromInfSection(const std::wstring& sectionName, unsigned long flags, unsigned long copyFlags, RegKey* relativeKeyRoot, const std::wstring* sourceRootPath, const FileQueueProgress* progress, qor::ref_of<qor::platform::win::Window>::type owner)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::HWND hwndOwner = nullptr;
		if (owner.IsNotNull())
		{
			hwndOwner = static_cast<::HWND>(owner->GetHandle().ptr());
		}
		::HKEY hKey = relativeKeyRoot != nullptr ? static_cast<::HKEY>(relativeKeyRoot->ptr()) : nullptr;
		::PSP_FILE_CALLBACK_W msgHandler = nullptr;
		::PVOID callbackContext = nullptr;
		if (progress != nullptr)
		{
			msgHandler = FileProgressThunk;
			callbackContext = const_cast<::PVOID>(static_cast<const void*>(progress));
		}
		return qor::win::api::SetupApi::SetupInstallFromInfSectionW(
			hwndOwner,
			static_cast<HINF>(m_handle.ptr()),
			sectionName.c_str(),
			static_cast<UINT>(flags),
			hKey,
			sourceRootPath != nullptr ? sourceRootPath->c_str() : nullptr,
			static_cast<UINT>(copyFlags),
			msgHandler,
			callbackContext,
			nullptr,
			nullptr) != FALSE;
	}

	//SetupInstallFilesFromInfSectionW: the layout INF is an optional const InfFile& borrow through the
	//native-handle accessor; the file queue is a raw native HSPFILEQ held by the caller (the FileQueue
	//type lands in phase 4 and will expose it through its own native-handle accessor).
	bool InfFile::InstallFilesFromInfSection(const std::wstring& sectionName, unsigned long copyFlags, void* fileQueue, const std::wstring* sourceRootPath, const InfFile* layoutInf)
	{
		if (m_handle.ptr() == nullptr || fileQueue == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupInstallFilesFromInfSectionW(
			static_cast<HINF>(m_handle.ptr()),
			layoutInf != nullptr ? static_cast<HINF>(layoutInf->nativeHandle()) : nullptr,
			static_cast<HSPFILEQ>(fileQueue),
			sectionName.c_str(),
			sourceRootPath != nullptr ? sourceRootPath->c_str() : nullptr,
			static_cast<UINT>(copyFlags)) != FALSE;
	}

	//SetupInstallServicesFromInfSectionW: section name and flags only.
	bool InfFile::InstallServicesFromInfSection(const std::wstring& sectionName, unsigned long flags)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupInstallServicesFromInfSectionW(
			static_cast<HINF>(m_handle.ptr()),
			sectionName.c_str(),
			static_cast<DWORD>(flags)) != FALSE;
	}

	//SetupInstallServicesFromInfSectionExW: the Ex variant carries the device association and reserved
	//parameters; D158 section 2 does not prescribe a device borrow here, so DeviceInfoSet/DeviceInfoData
	//and the reserved parameters pass null and the caller expresses the Ex behaviour through flags.
	bool InfFile::InstallServicesFromInfSectionEx(const std::wstring& sectionName, unsigned long flags)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupInstallServicesFromInfSectionExW(
			static_cast<HINF>(m_handle.ptr()),
			sectionName.c_str(),
			static_cast<DWORD>(flags),
			nullptr,
			nullptr,
			nullptr,
			nullptr) != FALSE;
	}

	//SetupInstallFileW: the InfLine value mirror is passed through as the native PINFCONTEXT - the SDK
	//mutates the context in place, and &context() is a valid native context for the call that produced
	//the line (infline.h). InfContext and INFCONTEXT are layout-identical (D157 mapping).
	bool InfFile::InstallFile(InfLine& line, const std::wstring& sourceFile, const std::wstring& destinationName, qor::platform::win::CopyStyle copyStyle, const std::wstring* sourcePathRoot, const FileQueueProgress* progress)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::PINFCONTEXT context = reinterpret_cast<::PINFCONTEXT>(&line.context());
		::PSP_FILE_CALLBACK_W msgHandler = nullptr;
		::PVOID callbackContext = nullptr;
		if (progress != nullptr)
		{
			msgHandler = FileProgressThunk;
			callbackContext = const_cast<::PVOID>(static_cast<const void*>(progress));
		}
		return qor::win::api::SetupApi::SetupInstallFileW(
			static_cast<HINF>(m_handle.ptr()),
			context,
			sourceFile.c_str(),
			sourcePathRoot != nullptr ? sourcePathRoot->c_str() : nullptr,
			destinationName.c_str(),
			static_cast<DWORD>(copyStyle),
			msgHandler,
			callbackContext) != FALSE;
	}

	//SetupInstallFileExW: as InstallFile plus the FileWasInUse out-param. FileWasInUse is caller-allocated
	//(_Out_ PBOOL), so a local BOOL is always passed and folded into the caller's pointer when given.
	bool InfFile::InstallFileEx(InfLine& line, const std::wstring& sourceFile, const std::wstring& destinationName, qor::platform::win::CopyStyle copyStyle, bool* fileWasInUse, const std::wstring* sourcePathRoot, const FileQueueProgress* progress)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::PINFCONTEXT context = reinterpret_cast<::PINFCONTEXT>(&line.context());
		::PSP_FILE_CALLBACK_W msgHandler = nullptr;
		::PVOID callbackContext = nullptr;
		if (progress != nullptr)
		{
			msgHandler = FileProgressThunk;
			callbackContext = const_cast<::PVOID>(static_cast<const void*>(progress));
		}
		::BOOL wasInUse = FALSE;
		BOOL result = qor::win::api::SetupApi::SetupInstallFileExW(
			static_cast<HINF>(m_handle.ptr()),
			context,
			sourceFile.c_str(),
			sourcePathRoot != nullptr ? sourcePathRoot->c_str() : nullptr,
			destinationName.c_str(),
			static_cast<DWORD>(copyStyle),
			msgHandler,
			callbackContext,
			&wasInUse) != FALSE;
		if (fileWasInUse != nullptr)
		{
			*fileWasInUse = wasInUse != FALSE;
		}
		return result;
	}

	//Source-resolution surface (InstallSourceResolution slices 2-3). The source queries are D151-legal
	//reads; the SetDirectoryId family is Set* and compile-verified only (D151). InfContext is optional
	//on every SDK signature and passes null - the queries resolve by file name and section.

	//SetupGetSourceFileLocationW: buffer/RequiredSize retry, SourceId out-param. The first (null-buffer)
	//call returns FALSE to report the required size, which the api_layer's BoolCheck logs as a continuable
	//issue - the established two-pass precedent (see GetStringField above).
	bool InfFile::GetSourceFileLocation(const std::wstring& fileName, unsigned long* sourceId, std::wstring& path)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		UINT sourceIdLocal{};
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupGetSourceFileLocationW(
			static_cast<HINF>(m_handle.ptr()), nullptr, fileName.c_str(), &sourceIdLocal, nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize + 1);
		if (qor::win::api::SetupApi::SetupGetSourceFileLocationW(
			static_cast<HINF>(m_handle.ptr()), nullptr, fileName.c_str(), &sourceIdLocal, buffer.data(), requiredSize + 1, &requiredSize) == FALSE)
		{
			return false;
		}
		path.assign(buffer.data());
		if (sourceId != nullptr)
		{
			*sourceId = sourceIdLocal;
		}
		return true;
	}

	//SetupGetSourceFileSizeW: FileSize is a direct out-param (no buffer pass), section and rounding optional.
	bool InfFile::GetSourceFileSize(const std::wstring& fileName, unsigned long& fileSize, const std::wstring* section, unsigned long roundingFactor)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		DWORD sizeLocal{};
		BOOL result = qor::win::api::SetupApi::SetupGetSourceFileSizeW(
			static_cast<HINF>(m_handle.ptr()), nullptr, fileName.c_str(),
			section != nullptr ? section->c_str() : nullptr, &sizeLocal, static_cast<UINT>(roundingFactor));
		if (result != FALSE)
		{
			fileSize = sizeLocal;
			return true;
		}
		return false;
	}

	//SetupGetTargetPathW: buffer/RequiredSize retry over the section's target path.
	bool InfFile::GetTargetPath(const std::wstring& section, std::wstring& path)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupGetTargetPathW(
			static_cast<HINF>(m_handle.ptr()), nullptr, section.c_str(), nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize + 1);
		if (qor::win::api::SetupApi::SetupGetTargetPathW(
			static_cast<HINF>(m_handle.ptr()), nullptr, section.c_str(), buffer.data(), requiredSize + 1, &requiredSize) == FALSE)
		{
			return false;
		}
		path.assign(buffer.data());
		return true;
	}

	//SetupSetDirectoryIdW: Set* - compile-verified only, never executed (D151).
	bool InfFile::SetDirectoryId(unsigned long id, const std::wstring& directory)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupSetDirectoryIdW(
			static_cast<HINF>(m_handle.ptr()), static_cast<DWORD>(id), directory.c_str()) != FALSE;
	}

	//SetupSetDirectoryIdExW: the extended directory-id mapper; Flags passes through, the reserved
	//parameters pass null. Set* - compile-verified only, never executed (D151).
	bool InfFile::SetDirectoryIdEx(unsigned long id, const std::wstring& directory, unsigned long flags)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupSetDirectoryIdExW(
			static_cast<HINF>(m_handle.ptr()), static_cast<DWORD>(id), directory.c_str(),
			static_cast<DWORD>(flags), 0, nullptr) != FALSE;
	}

	//SetupGetSourceInfoW: buffer/RequiredSize retry over the source-id information. D151-legal read;
	//an absent source id fails cleanly (returns false) without throwing.
	bool InfFile::GetSourceInfo(unsigned long sourceId, unsigned long infoDesired, std::wstring& value)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupGetSourceInfoW(
			static_cast<HINF>(m_handle.ptr()), static_cast<UINT>(sourceId), static_cast<UINT>(infoDesired), nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize + 1);
		if (qor::win::api::SetupApi::SetupGetSourceInfoW(
			static_cast<HINF>(m_handle.ptr()), static_cast<UINT>(sourceId), static_cast<UINT>(infoDesired), buffer.data(), requiredSize + 1, &requiredSize) == FALSE)
		{
			return false;
		}
		value.assign(buffer.data());
		return true;
	}

}}}} //qor::io::win::devices
