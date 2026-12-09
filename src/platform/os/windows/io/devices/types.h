// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/types.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_TYPES
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_TYPES

#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/platform/os/windows/common/structures.h"

namespace qor { namespace io { namespace win { namespace devices {

	struct RegProperty
	{
		qor::platform::win::RegPropertyType type{qor::platform::win::RegNone};
		std::wstring text;
		std::vector<uint8_t> binary;
		unsigned long numeric;
	};

	//The {GUID, className} pair SetupDiGetINFClassA/W yields (D161 section 2): a composite std-library
	//type per design section 2 - structures.h holds plain no-function structs only.
	struct InfClassInfo
	{
		qor::GUID ClassGuid;
		std::wstring ClassName;
	};

	typedef std::function<bool(unsigned, const std::wstring&)> FileQueueProgress;

	//The four SetupGetFileCompressionInfoA/W out-parameter groups as one value (D162 section 4). The non-Ex
	//PWSTR* actual-source-name out folds into ActualSourceFileName (D162 section 2); the Ex caller-buffer form
	//is the primary path.
	struct FileCompressionInfo
	{
		std::wstring ActualSourceFileName;
		unsigned long SourceFileSize;
		unsigned long TargetFileSize;
		unsigned long CompressionType;
	};

	//Value descriptor over the variable-length PSP_INF_INFORMATION blob (D162 section 3): the buffer is owned
	//here as std::vector<uint8_t> and DriverStore::GetInfInformation builds it. The SetupQueryInf* members
	//surface as the FileName/OriginalFile/Version value methods, which route back through the DriverStore
	//statics defined in driverstore.cpp - the design section 3 DeviceInfo/DriverInfo precedent.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) InfInformation
	{
	public:

		InfInformation() : m_infStyle(0), m_infCount(0)
		{
		}

		InfInformation(unsigned long infStyle, unsigned long infCount, std::vector<uint8_t>&& buffer)
			: m_infStyle(infStyle), m_infCount(infCount), m_buffer(std::move(buffer))
		{
		}

		bool IsNull() const
		{
			return m_buffer.empty();
		}

		unsigned long InfStyle() const
		{
			return m_infStyle;
		}

		unsigned long InfCount() const
		{
			return m_infCount;
		}

		//The blob the SetupQueryInf* members read through; driverstore.cpp owns the marshalling.
		const std::vector<uint8_t>& Buffer() const
		{
			return m_buffer;
		}

		std::vector<uint8_t>& Buffer()
		{
			return m_buffer;
		}

		//Value methods routing back through the DriverStore statics (D162 section 3).
		std::wstring FileName(unsigned long infIndex) const;

		qor::platform::win::OriginalFileInfo OriginalFile(unsigned long infIndex, const qor::platform::win::AlternatePlatformInfo* alternatePlatform = nullptr) const;

		std::wstring Version(unsigned long infIndex, const std::wstring& key) const;

	private:

		unsigned long m_infStyle;
		unsigned long m_infCount;
		std::vector<uint8_t> m_buffer;
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_TYPES