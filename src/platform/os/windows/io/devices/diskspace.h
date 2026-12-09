// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/diskspace.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_DISKSPACE
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_DISKSPACE

#include <string>
#include <vector>

#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/common/structures.h"
#include "inffile.h"

namespace qor { namespace io { namespace win { namespace devices {

	//DiskSpaceList: move-only RAII over the native HDSKSPC held as PrimitiveHandle. The full design Â§4.6
	//surface declared here; the family bodies land in the DiskSpaceFamilies slices. The constructor takes the
	//phase-2 DiskSpaceListFlags enum (SPDSL_*); the Add/Remove operation stays a plain unsigned (D152 section
	//3 - DiskSpaceOperation is the Reserved = 0 placeholder); QuerySpaceRequired returns long long (LONGLONG).
	//The INF borrows are const InfFile& (phase 3). No system or winqor_api* include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) DiskSpaceList
	{
	public:

		explicit DiskSpaceList(qor::platform::win::DiskSpaceListFlags flags);
		DiskSpaceList(void* h);

		DiskSpaceList(const DiskSpaceList&) = delete;
		DiskSpaceList& operator=(const DiskSpaceList&) = delete;

		DiskSpaceList(DiskSpaceList&& src) noexcept;
		DiskSpaceList& operator=(DiskSpaceList&& src) noexcept;

		~DiskSpaceList();

		//Static duplicate over SetupDuplicateDiskSpaceListW - not on the D151 allow-list, compile-verified
		//only (D159 section 5). Reserved parameters pass null; the flags carry through.
		static DiskSpaceList Duplicate(const DiskSpaceList& source, qor::platform::win::DiskSpaceListFlags flags = qor::platform::win::DiskSpaceListFlags(0));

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

		//Native handle accessor for cross-file .cpp use
		void* nativeHandle() const;

		//Disk space list lifecycle and queries (slice 1). QueryDrives is D151-legal (live shape test on a
		//fresh list); QuerySpaceRequired is host-dependent and compile-verified only (D158 section 3).
		std::vector<std::wstring> QueryDrives();
		long long QuerySpaceRequired(const std::wstring& driveSpec);

		//Disk space adjust and add (slice 2). All mutating - compile-verified only (D151).
		bool Adjust(const std::wstring& driveRoot, long long amount);
		bool Add(const std::wstring& targetFilespec, long long fileSize, unsigned operation);
		bool AddSection(const InfFile& inf, const InfFile* listInf, const std::wstring& sectionName, unsigned operation);
		bool AddInstallSection(const InfFile& inf, const InfFile* layoutInf, const std::wstring& sectionName);

		//Disk space remove (slice 3). All mutating - compile-verified only (D151).
		bool Remove(const std::wstring& targetFilespec, unsigned operation);
		bool RemoveSection(const InfFile& inf, const InfFile* listInf, const std::wstring& sectionName, unsigned operation);
		bool RemoveInstallSection(const InfFile& inf, const InfFile* layoutInf, const std::wstring& sectionName);

	private:

		qor::platform::win::PrimitiveHandle m_handle;
	};

}}}} //qor::io::win::devices

#endif //QOR_PP_H_OS_WINDOWS_IO_DEVICES_DISKSPACE