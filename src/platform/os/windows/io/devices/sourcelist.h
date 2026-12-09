// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/sourcelist.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_SOURCELIST
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_SOURCELIST

#include <string>
#include <vector>

namespace qor { namespace io { namespace win { namespace devices {

	//SourceList: stateless statics over the process-global source list (design section 4.9). Query
	//folds SetupQuerySourceListW + SetupFreeSourceListW into one RAII-in-cpp call returning
	//std::vector<std::wstring> (D161 section 3 - the raw PCWSTR** never crosses the boundary). The
	//SSF_* flag family has no phase-2 mirrored enum, so flags pass through as unsigned long (D159
	//section 1 precedent). Set/Add/Remove/CancelTemporary mutate the process-global list -
	//compile-verified only (D151). No system or winqor_api* include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) SourceList
	{
	public:

		static bool Set(unsigned long flags, const std::vector<std::wstring>& sources);
		static bool CancelTemporary();
		static bool Add(unsigned long flags, const std::wstring& source);
		static bool Remove(unsigned long flags, const std::wstring& source);

		//Folds SetupQuerySourceListW + SetupFreeSourceListW: the free runs on every exit path.
		//D161 section 6 live case - succeeds on any host; the vector may be empty.
		static std::vector<std::wstring> Query(unsigned long flags);
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_SOURCELIST