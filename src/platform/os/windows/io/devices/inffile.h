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
#include "regkey.h"
#include "types.h"

namespace qor { namespace platform { namespace win { class Window; } } }

namespace qor { namespace io { namespace win { namespace devices {

	class FileQueue;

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

		//Install surface (InstallSourceResolution slice 1): the INF-driven installs. Owner window is
		//nullable ref_of<Window>::type (D149); RelativeKeyRoot is a nullable RegKey* (D158 section 2);
		//the file callback is a nullable FileQueueProgress* bridged to PSP_FILE_CALLBACK_W by the
		//file-local thunk in inffile.cpp (D158 section 2). All mutating - compile-verified only,
		//never executed (D151).
		bool InstallFromInfSection(const std::wstring& sectionName, unsigned long flags, unsigned long copyFlags, RegKey* relativeKeyRoot = nullptr, const std::wstring* sourceRootPath = nullptr, const FileQueueProgress* progress = nullptr, qor::ref_of<qor::platform::win::Window>::type owner = {});
		bool InstallFilesFromInfSection(const std::wstring& sectionName, unsigned long copyFlags, const FileQueue& fileQueue, const std::wstring* sourceRootPath = nullptr, const InfFile* layoutInf = nullptr);
		bool InstallServicesFromInfSection(const std::wstring& sectionName, unsigned long flags);
		bool InstallServicesFromInfSectionEx(const std::wstring& sectionName, unsigned long flags);
		bool InstallFile(InfLine& line, const std::wstring& sourceFile, const std::wstring& destinationName, qor::platform::win::CopyStyle copyStyle, const std::wstring* sourcePathRoot = nullptr, const FileQueueProgress* progress = nullptr);
		bool InstallFileEx(InfLine& line, const std::wstring& sourceFile, const std::wstring& destinationName, qor::platform::win::CopyStyle copyStyle, bool* fileWasInUse = nullptr, const std::wstring* sourcePathRoot = nullptr, const FileQueueProgress* progress = nullptr);

		//Source-resolution surface (InstallSourceResolution slices 2-3). The source queries are
		//D151-legal reads over the synthetic disk fixture; the SetDirectoryId family is Set* and
		//compile-verified only (D151). InfContext is optional on every SDK signature and passes null.
		bool GetSourceFileLocation(const std::wstring& fileName, unsigned long* sourceId, std::wstring& path);
		bool GetSourceFileSize(const std::wstring& fileName, unsigned long& fileSize, const std::wstring* section = nullptr, unsigned long roundingFactor = 0);
		bool GetTargetPath(const std::wstring& section, std::wstring& path);
		bool SetDirectoryId(unsigned long id, const std::wstring& directory);
		bool SetDirectoryIdEx(unsigned long id, const std::wstring& directory, unsigned long flags);
		bool GetSourceInfo(unsigned long sourceId, unsigned long infoDesired, std::wstring& value);

	private:

		qor::platform::win::PrimitiveHandle m_handle;
	};

}}}} //qor::io::win::devices

#endif //QOR_PP_H_OS_WINDOWS_IO_DEVICES_INFFILE
