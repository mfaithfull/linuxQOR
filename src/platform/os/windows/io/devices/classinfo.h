// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/classinfo.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_CLASSINFO
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_CLASSINFO

#include <string>
#include <vector>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/platform/os/windows/common/structures.h"
#include "regkey.h"
#include "types.h"

namespace qor { namespace io { namespace win { namespace devices {

	//ClassInfo: stateless statics over the class-information families (design section 4.11). The
	//machine-qualified Ex variants fold into the base wide-only methods as a trailing optional
	//machineName parameter (D161 section 1 - the SDK Reserved parameters are dropped; the Ex call runs
	//only when machineName is non-null). GetINFClass returns the InfClassInfo value by value (D161
	//section 2). OpenClassRegKey returns the phase-1 RegKey close-handle RAII (D148). The property
	//surface follows the phase-2 device-property shapes: getters drop the SDK Flags parameter (passed 0
	//internally), the setter takes it explicitly. No system or winqor_api* include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) ClassInfo
	{
	public:

		//Class information and the Ex fold (D161 section 1). Host-dependent - compile-verified only.
		static std::wstring ClassNameFromGuid(const qor::GUID& classGuid, const std::wstring* machineName = nullptr);
		static std::vector<qor::GUID> ClassGuidsFromName(const std::wstring& className, const std::wstring* machineName = nullptr);
		static std::wstring GetClassDescription(const qor::GUID& classGuid, const std::wstring* machineName = nullptr);

		//INF class lookup returns the InfClassInfo value (D161 section 2); the class information list
		//returns the GUID vector. BuildClassInfoList is D161 section 6 live-tested; GetINFClass is
		//INF-file dependent - compile-verified only.
		static InfClassInfo GetINFClass(const std::wstring& infName);
		static std::vector<qor::GUID> BuildClassInfoList(unsigned long flags, const std::wstring* machineName = nullptr);

		//Class property surface (+Ex fold). SetClassProperty mutates - compile-verified only (D151).
		static std::vector<qor::platform::win::DevPropKey> GetClassPropertyKeys(const qor::GUID& classGuid, const std::wstring* machineName = nullptr);
		static RegProperty GetClassProperty(const qor::GUID& classGuid, const qor::platform::win::DevPropKey& key, const std::wstring* machineName = nullptr);
		static bool SetClassProperty(const qor::GUID& classGuid, const qor::platform::win::DevPropKey& key, const RegProperty& property, unsigned long flags, const std::wstring* machineName = nullptr);

		//Class reg keys (+Ex fold). Returns the RegKey close-handle RAII (D148); a null HKEY folds
		//into a null RegKey.
		static RegKey OpenClassRegKey(const qor::GUID& classGuid, unsigned long access, const std::wstring* machineName = nullptr);

		//Class registry property - machine-qualified in its only form, so the same optional
		//machineName (D161 section 1). Host-dependent/mutating - compile-verified only.
		static RegProperty GetClassRegistryProperty(const qor::GUID& classGuid, unsigned long propertyCode, const std::wstring* machineName = nullptr);
		static bool SetClassRegistryProperty(const qor::GUID& classGuid, unsigned long propertyCode, const RegProperty& property, const std::wstring* machineName = nullptr);
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_CLASSINFO