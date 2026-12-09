// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/diskspace.md

#include "src/configuration/configuration.h"

#include <vector>

#include "diskspace.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//Lifecycle (slice 1). The constructor creates via SetupCreateDiskSpaceListW (reserved params null, the
	//DiskSpaceListFlags marshalled); the destructor destroys via SetupDestroyDiskSpaceList unless Detach()ed.
	//Duplicate folds SetupDuplicateDiskSpaceListW - compile-verified only (D159 section 5).

	DiskSpaceList::DiskSpaceList(qor::platform::win::DiskSpaceListFlags flags)
		: m_handle(qor::win::api::SetupApi::SetupCreateDiskSpaceListW(nullptr, 0, static_cast<DWORD>(flags)))
	{
	}

	DiskSpaceList::DiskSpaceList(void* h)
		: m_handle(h)
	{
	}

	DiskSpaceList::DiskSpaceList(DiskSpaceList&& src) noexcept
		: m_handle(src.m_handle.ptr())
	{
		*src.m_handle.pptr() = nullptr;
	}

	DiskSpaceList& DiskSpaceList::operator=(DiskSpaceList&& src) noexcept
	{
		if (this != &src)
		{
			void* released = Detach();
			if (released != nullptr)
			{
				qor::win::api::SetupApi::SetupDestroyDiskSpaceList(static_cast<HDSKSPC>(released));
			}
			*m_handle.pptr() = *src.m_handle.pptr();
			*src.m_handle.pptr() = nullptr;
		}
		return *this;
	}

	DiskSpaceList::~DiskSpaceList()
	{
		void* released = Detach();
		if (released != nullptr)
		{
			qor::win::api::SetupApi::SetupDestroyDiskSpaceList(static_cast<HDSKSPC>(released));
		}
	}

	DiskSpaceList DiskSpaceList::Duplicate(const DiskSpaceList& source, qor::platform::win::DiskSpaceListFlags flags)
	{
		return DiskSpaceList(qor::win::api::SetupApi::SetupDuplicateDiskSpaceListW(
			static_cast<HDSKSPC>(source.m_handle.ptr()), nullptr, 0, static_cast<DWORD>(flags)));
	}

	void* DiskSpaceList::Detach()
	{
		void* h = m_handle.ptr();
		*m_handle.pptr() = nullptr;
		return h;
	}

	DiskSpaceList::operator bool() const
	{
		return m_handle.ptr() != nullptr;
	}

	bool DiskSpaceList::IsNull() const
	{
		return m_handle.ptr() == nullptr;
	}

	void* DiskSpaceList::nativeHandle() const
	{
		return m_handle.ptr();
	}

	//Queries (slice 1). QueryDrives is a D151-legal read (two-pass via RequiredSize into a vector); on a
	//fresh list the required size is 0 and the result is empty. QuerySpaceRequired is host-dependent and
	//compile-verified only (D158 section 3).

	std::vector<std::wstring> DiskSpaceList::QueryDrives()
	{
		std::vector<std::wstring> drives;
		if (m_handle.ptr() == nullptr)
		{
			return drives;
		}
		DWORD requiredSize = 0;
		qor::win::api::SetupApi::SetupQueryDrivesInDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), nullptr, 0, &requiredSize);
		if (requiredSize == 0)
		{
			return drives;
		}
		std::vector<wchar_t> buffer(requiredSize);
		if (qor::win::api::SetupApi::SetupQueryDrivesInDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), buffer.data(), requiredSize, &requiredSize) == FALSE)
		{
			return drives;
		}
		const wchar_t* current = buffer.data();
		const wchar_t* end = current + requiredSize;
		while (current < end && *current != L'\0')
		{
			drives.emplace_back(current);
			current += wcslen(current) + 1;
		}
		return drives;
	}

	long long DiskSpaceList::QuerySpaceRequired(const std::wstring& driveSpec)
	{
		if (m_handle.ptr() == nullptr)
		{
			return -1;
		}
		LONGLONG spaceRequired = 0;
		qor::win::api::SetupApi::SetupQuerySpaceRequiredOnDriveW(
			static_cast<HDSKSPC>(m_handle.ptr()), driveSpec.c_str(), &spaceRequired, nullptr, 0);
		return static_cast<long long>(spaceRequired);
	}

	//Adjust and add (slice 2). All mutating - compile-verified only (D151).

	bool DiskSpaceList::Adjust(const std::wstring& driveRoot, long long amount)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupAdjustDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), driveRoot.c_str(), static_cast<LONGLONG>(amount), nullptr, 0) != FALSE;
	}

	bool DiskSpaceList::Add(const std::wstring& targetFilespec, long long fileSize, unsigned operation)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupAddToDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), targetFilespec.c_str(), static_cast<LONGLONG>(fileSize),
			static_cast<UINT>(operation), nullptr, 0) != FALSE;
	}

	bool DiskSpaceList::AddSection(const InfFile& inf, const InfFile* listInf, const std::wstring& sectionName, unsigned operation)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupAddSectionToDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), static_cast<HINF>(inf.nativeHandle()),
			listInf != nullptr ? static_cast<HINF>(listInf->nativeHandle()) : nullptr,
			sectionName.c_str(), static_cast<UINT>(operation), nullptr, 0) != FALSE;
	}

	bool DiskSpaceList::AddInstallSection(const InfFile& inf, const InfFile* layoutInf, const std::wstring& sectionName)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupAddInstallSectionToDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), static_cast<HINF>(inf.nativeHandle()),
			layoutInf != nullptr ? static_cast<HINF>(layoutInf->nativeHandle()) : nullptr,
			sectionName.c_str(), nullptr, 0) != FALSE;
	}

	//Remove (slice 3). All mutating - compile-verified only (D151).

	bool DiskSpaceList::Remove(const std::wstring& targetFilespec, unsigned operation)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupRemoveFromDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), targetFilespec.c_str(), static_cast<UINT>(operation), nullptr, 0) != FALSE;
	}

	bool DiskSpaceList::RemoveSection(const InfFile& inf, const InfFile* listInf, const std::wstring& sectionName, unsigned operation)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupRemoveSectionFromDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), static_cast<HINF>(inf.nativeHandle()),
			listInf != nullptr ? static_cast<HINF>(listInf->nativeHandle()) : nullptr,
			sectionName.c_str(), static_cast<UINT>(operation), nullptr, 0) != FALSE;
	}

	bool DiskSpaceList::RemoveInstallSection(const InfFile& inf, const InfFile* layoutInf, const std::wstring& sectionName)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupRemoveInstallSectionFromDiskSpaceListW(
			static_cast<HDSKSPC>(m_handle.ptr()), static_cast<HINF>(inf.nativeHandle()),
			layoutInf != nullptr ? static_cast<HINF>(layoutInf->nativeHandle()) : nullptr,
			sectionName.c_str(), nullptr, 0) != FALSE;
	}

}}}} //qor::io::win::devices