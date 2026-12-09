// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/inffile.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_INFFILE
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_INFFILE

#include <cstddef>
#include <string>
#include <vector>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/qor/memory/reference/reference.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/common/structures.h"
#include "infline.h"
#include "types.h"

namespace qor { namespace platform { namespace win { class Window; } } }

namespace qor { namespace io { namespace win { namespace devices {

	//InfFile: move-only RAII over the native HINF held as PrimitiveHandle. The full design Â§4.3 surface
	//declared here; the family bodies land in the parse/readers and install/source-resolution slices.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) InfFile
	{
	public:

		InfFile();
		InfFile(const std::wstring& infFileName, const std::wstring* infClass, qor::platform::win::InfStyle style, qor::ref_of<qor::platform::win::Window>::type owner = {});
		InfFile(void* h);

		InfFile(const InfFile&) = delete;
		InfFile& operator=(const InfFile&) = delete;

		InfFile(InfFile&& src) noexcept;
		InfFile& operator=(InfFile&& src) noexcept;

		~InfFile();

		void* Detach();

		operator bool() const;
		bool IsNull() const;

		void* ptr() const
		{
			return m_handle.ptr();
		}

		void** pptr()
		{
			return m_handle.pptr();
		}

		//Native handle accessor for cross-file .cpp use (item 4 and phase 4 consume it)
		void* nativeHandle() const;

		//Slice 1: INF lifecycle and line search
		bool Open(const std::wstring& fileName, const std::wstring* infClass, qor::platform::win::InfStyle style, unsigned long* errorLine = nullptr);
		bool OpenMaster();
		bool Append(const std::wstring& fileName, unsigned long* errorLine = nullptr);
		bool FindFirstLine(const std::wstring& section, const std::wstring& key, InfLine& line);
		bool FindNextLine(InfLine& line);
		bool FindNextMatchLine(const InfLine& current, const std::wstring& key, InfLine& line);

		//Slice 2: field reads and actual-models section
		unsigned long FieldCount(const InfLine& line);
		bool GetStringField(const InfLine& line, unsigned long fieldIndex, std::wstring& value);
		bool GetIntField(const InfLine& line, unsigned long fieldIndex, int& value);
		bool GetMultiSzField(const InfLine& line, unsigned long fieldIndex, std::vector<std::wstring>& values);
		bool GetBinaryField(const InfLine& line, unsigned long fieldIndex, std::vector<uint8_t>& value);
		bool GetActualModelsSection(const InfLine& line, std::wstring& sectionWithExt);

		//Slice 3: line metadata and actual-section resolution
		bool GetLineByIndex(const std::wstring& section, unsigned long index, InfLine& line);
		long GetLineCount(const std::wstring& section);
		bool GetLineText(const InfLine& line, const std::wstring& section, const std::wstring& key, std::wstring& text);
		bool GetActualSectionToInstall(const std::wstring& sectionName, std::wstring& sectionWithExt);
		bool GetActualSectionToInstallEx(const std::wstring& sectionName, std::wstring& sectionWithExt);

		//Slice 4: section enumeration and verification
		bool EnumSections(std::vector<std::wstring>& sections);
		bool VerifyInfFile(const std::wstring& infName);

	private:

		qor::platform::win::PrimitiveHandle m_handle;
	};

}}}} //qor::io::win::devices

#endif //QOR_PP_H_OS_WINDOWS_IO_DEVICES_INFFILE
