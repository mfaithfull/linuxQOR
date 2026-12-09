// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/sourcelist.md

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "sourcelist.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//Set/Add/Remove/CancelTemporary mutate the process-global source list - compile-verified only
	//(D151); the A/W pairs collapse to wide-only (root Context) and the .cpp selects W. The SSF_* flag
	//family has no phase-2 mirrored enum, so flags pass through as unsigned long (D159 section 1).

	bool SourceList::Set(unsigned long flags, const std::vector<std::wstring>& sources)
	{
		std::vector<PCWSTR> pointers;
		pointers.reserve(sources.size());
		for (const std::wstring& source : sources)
		{
			pointers.push_back(source.c_str());
		}
		return qor::win::api::SetupApi::SetupSetSourceListW(static_cast<DWORD>(flags), pointers.data(),
			static_cast<UINT>(pointers.size())) != FALSE;
	}

	bool SourceList::CancelTemporary()
	{
		return qor::win::api::SetupApi::SetupCancelTemporarySourceList() != FALSE;
	}

	bool SourceList::Add(unsigned long flags, const std::wstring& source)
	{
		return qor::win::api::SetupApi::SetupAddToSourceListW(static_cast<DWORD>(flags), source.c_str()) != FALSE;
	}

	bool SourceList::Remove(unsigned long flags, const std::wstring& source)
	{
		return qor::win::api::SetupApi::SetupRemoveFromSourceListW(static_cast<DWORD>(flags), source.c_str()) != FALSE;
	}

	//Query folds SetupQuerySourceListW + SetupFreeSourceListW into one RAII-in-cpp call (D161 section
	//3): the raw PCWSTR** never crosses the boundary, and the free runs on every exit path via the
	//guard's destructor. D161 section 6 live case - succeeds on any host, the vector may be empty.
	struct SourceListFreeGuard
	{
		PCWSTR* m_list;
		UINT m_count;

		SourceListFreeGuard(PCWSTR* list, UINT count) : m_list(list), m_count(count)
		{
		}

		SourceListFreeGuard(const SourceListFreeGuard&) = delete;
		SourceListFreeGuard& operator=(const SourceListFreeGuard&) = delete;

		~SourceListFreeGuard()
		{
			if (m_list != nullptr)
			{
				qor::win::api::SetupApi::SetupFreeSourceListW(&m_list, m_count);
			}
		}
	};

	std::vector<std::wstring> SourceList::Query(unsigned long flags)
	{
		std::vector<std::wstring> result;
		PCWSTR* list = nullptr;
		UINT count = 0;
		qor::win::api::SetupApi::SetupQuerySourceListW(static_cast<DWORD>(flags), &list, &count);
		SourceListFreeGuard guard(list, count);
		if (list != nullptr)
		{
			result.reserve(count);
			for (UINT i = 0; i < count; ++i)
			{
				result.emplace_back(list[i]);
			}
		}
		return result;
	}

}}}}//qor::io::win::devices