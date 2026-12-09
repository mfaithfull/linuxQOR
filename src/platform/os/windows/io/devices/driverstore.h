// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/driverstore.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_DRIVERSTORE
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_DRIVERSTORE

#include <string>
#include <vector>

#include "src/platform/os/windows/common/structures.h"
#include "types.h"

namespace qor { namespace io { namespace win { namespace devices {

	//DriverStore: stateless statics over the INF query and driver-store family (design section 4.12, the D147
	//partition's 14 setup.h members at :241-254). GetInfInformation returns the InfInformation value descriptor,
	//which owns the variable-length PSP_INF_INFORMATION blob as std::vector<uint8_t> (D162 section 3); the
	//SetupQueryInf* members surface as that descriptor's FileName/OriginalFile/Version value methods, which route
	//back through the statics declared here - the design section 3 DeviceInfo/DriverInfo precedent. A/W pairs
	//collapse to one wide-only method; the .cpp selects W. GetInfFileList's null-terminated list with a trailing
	//extra null folds into the vector. No system or winqor_api* include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) DriverStore
	{
	public:

		//INF query. Host/INF-dependent - compile-verified only (D162 section 7).
		static InfInformation GetInfInformation(const std::wstring& infSpec, unsigned long searchControl);

		//The SetupQueryInf* members, as the InfInformation descriptor's routing targets (D162 section 3).
		static std::wstring QueryInfFileInformation(const InfInformation& infInformation, unsigned long infIndex);

		static qor::platform::win::OriginalFileInfo QueryInfOriginalFileInformation(const InfInformation& infInformation, unsigned long infIndex, const qor::platform::win::AlternatePlatformInfo* alternatePlatform = nullptr);

		static std::wstring QueryInfVersionInformation(const InfInformation& infInformation, unsigned long infIndex, const std::wstring& key);

		//Driver-store location, published name and INF file list queries. Host-dependent - compile-verified only.
		static std::wstring GetInfDriverStoreLocation(const std::wstring& fileName, const qor::platform::win::AlternatePlatformInfo* alternatePlatform = nullptr, const std::wstring* localeName = nullptr);

		static std::wstring GetInfPublishedName(const std::wstring& driverStoreLocation);

		static std::vector<std::wstring> GetInfFileList(const std::wstring* directoryPath = nullptr, unsigned long infStyle = 0);
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_DRIVERSTORE