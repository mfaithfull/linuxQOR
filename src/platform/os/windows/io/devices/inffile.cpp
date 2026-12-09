// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/inffile.md

#include "src/configuration/configuration.h"

#include "inffile.h"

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

}}}} //qor::io::win::devices
