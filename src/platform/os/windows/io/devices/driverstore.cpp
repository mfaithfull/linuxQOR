// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/driverstore.md

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "bufferlengthhandler.h"
#include "deviceinfo.h"
#include "driverstore.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//INF query and driver store information (design section 4.12, the D147 partition's 14 setup.h members at
	//:241-254). Every member is host/INF-dependent and mutating or process-stateful, so each is
	//compile-verified only - referenced from the build, never executed (D162 section 7, D151 hard constraint).
	//A/W pairs collapse to one wide-only method and the .cpp selects W (root Context).

	//The AW-bound setup.h members declare PCSTR buffers while qor_pp_unicode binds their *W exports, so the wide
	//bytes are handed over as-is. WideOpt folds an empty/absent optional string to null.
	static PCWSTR WideOpt(const std::wstring* text)
	{
		if (text == nullptr || text->empty())
		{
			return nullptr;
		}
		return text->c_str();
	}

	//The alternate-platform mirror marshals field-for-field into the SDK SP_ALTPLATFORM_INFO. This build does not
	//define USE_SP_ALTPLATFORM_INFO_V3, so the SDK type is the V2 shape and the mirror's V3-only
	//ProductType/SuiteMask/BuildNumber fields are not carried - the filequeue.cpp SetAlternatePlatform precedent.
	static ::SP_ALTPLATFORM_INFO ToNativeAltPlatformInfo(const qor::platform::win::AlternatePlatformInfo& alternatePlatformInfo)
	{
		::SP_ALTPLATFORM_INFO sdkInfo{};
		sdkInfo.cbSize = static_cast<DWORD>(sizeof(::SP_ALTPLATFORM_INFO));
		sdkInfo.Platform = alternatePlatformInfo.Platform;
		sdkInfo.MajorVersion = alternatePlatformInfo.MajorVersion;
		sdkInfo.MinorVersion = alternatePlatformInfo.MinorVersion;
		sdkInfo.ProcessorArchitecture = alternatePlatformInfo.ProcessorArchitecture;
		sdkInfo.Flags = alternatePlatformInfo.Flags;
		sdkInfo.FirstValidatedMajorVersion = alternatePlatformInfo.FirstValidatedMajorVersion;
		sdkInfo.FirstValidatedMinorVersion = alternatePlatformInfo.FirstValidatedMinorVersion;
		return sdkInfo;
	}

	//Two-pass wide string read: the probe (null buffer, zero size) reports RequiredSize under
	//ExpectedBufferLengthHandler, which swallows the recoverable ERROR_INSUFFICIENT_BUFFER so the sizing probe
	//populates RequiredSize; a genuine failure still propagates. RequiredSize for these wide string reads is in
	//characters. The file-local copy follows the D159 section 1 precedent rather than a shared helper header.
	template <typename Read>
	static std::wstring ReadWideString(Read read)
	{
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			read(nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			return std::wstring();
		}
		std::vector<wchar_t> buffer(requiredSize + 1, L'\0');
		if (read(buffer.data(), requiredSize + 1, &requiredSize))
		{
			return std::wstring(buffer.data());
		}
		return std::wstring();
	}

	//The blob the SetupQueryInf* members read through: the descriptor owns it as std::vector<uint8_t>
	//(D162 section 3), so the SDK PSP_INF_INFORMATION pointer is recovered from the buffer's front. An empty
	//descriptor yields null rather than a pointer into nothing.
	static ::PSP_INF_INFORMATION NativeBlob(const InfInformation& infInformation)
	{
		const std::vector<uint8_t>& buffer = infInformation.Buffer();
		if (buffer.empty())
		{
			return nullptr;
		}
		return reinterpret_cast<::PSP_INF_INFORMATION>(const_cast<uint8_t*>(buffer.data()));
	}

	//GetInfInformation over SetupGetInfInformationW (:242). RequiredSize here is in BYTES, not characters, and
	//the returned blob is the variable-length SP_INF_INFORMATION; InfStyle and InfCount are read back out of the
	//filled header and the whole buffer moves into the InfInformation descriptor (D162 section 3).
	InfInformation DriverStore::GetInfInformation(const std::wstring& infSpec, unsigned long searchControl)
	{
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupGetInfInformationW(
				infSpec.c_str(), static_cast<DWORD>(searchControl), nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			return InfInformation();
		}
		std::vector<uint8_t> buffer(requiredSize, 0);
		if (!qor::win::api::SetupApi::SetupGetInfInformationW(
			infSpec.c_str(), static_cast<DWORD>(searchControl),
			reinterpret_cast<::PSP_INF_INFORMATION>(buffer.data()), requiredSize, &requiredSize))
		{
			return InfInformation();
		}
		const ::SP_INF_INFORMATION* filled = reinterpret_cast<const ::SP_INF_INFORMATION*>(buffer.data());
		return InfInformation(
			static_cast<unsigned long>(filled->InfStyle),
			static_cast<unsigned long>(filled->InfCount),
			std::move(buffer));
	}

	//FileName over SetupQueryInfFileInformationW (:244): the constituent INF file name at InfIndex, RequiredSize
	//in characters including the null terminator.
	std::wstring DriverStore::QueryInfFileInformation(const InfInformation& infInformation, unsigned long infIndex)
	{
		::PSP_INF_INFORMATION blob = NativeBlob(infInformation);
		if (blob == nullptr)
		{
			return std::wstring();
		}
		return ReadWideString([&blob, infIndex](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			return qor::win::api::SetupApi::SetupQueryInfFileInformationW(
				blob, static_cast<UINT>(infIndex), buffer, size, requiredSize) != FALSE;
		});
	}

	//OriginalFile over SetupQueryInfOriginalFileInformationW (:246): no caller buffer and no RequiredSize, so
	//there is no sizing probe - the SP_ORIGINAL_FILE_INFO_W is filled in place with cbSize set from the SDK
	//sizeof, then copied field-for-field back into the OriginalFileInfo mirror (D157 mapping).
	qor::platform::win::OriginalFileInfo DriverStore::QueryInfOriginalFileInformation(const InfInformation& infInformation, unsigned long infIndex, const qor::platform::win::AlternatePlatformInfo* alternatePlatform)
	{
		qor::platform::win::OriginalFileInfo result{};
		result.OriginalInfName[0] = L'\0';
		result.OriginalCatalogName[0] = L'\0';
		::PSP_INF_INFORMATION blob = NativeBlob(infInformation);
		if (blob == nullptr)
		{
			return result;
		}
		::SP_ALTPLATFORM_INFO sdkAlternatePlatform{};
		::SP_ALTPLATFORM_INFO* nativeAlternatePlatform = nullptr;
		if (alternatePlatform != nullptr)
		{
			sdkAlternatePlatform = ToNativeAltPlatformInfo(*alternatePlatform);
			nativeAlternatePlatform = &sdkAlternatePlatform;
		}
		::SP_ORIGINAL_FILE_INFO_W sdkOriginalFileInfo{};
		sdkOriginalFileInfo.cbSize = static_cast<DWORD>(sizeof(::SP_ORIGINAL_FILE_INFO_W));
		if (!qor::win::api::SetupApi::SetupQueryInfOriginalFileInformationW(
			blob, static_cast<UINT>(infIndex), nativeAlternatePlatform, &sdkOriginalFileInfo))
		{
			return result;
		}
		//The mirror fields are fixed TCHAR[MaxPathName] arrays (D157 mapping), so the copy is bounded by the
		//mirror's own capacity rather than the source length.
		wcscpy_s(result.OriginalInfName, sdkOriginalFileInfo.OriginalInfName);
		wcscpy_s(result.OriginalCatalogName, sdkOriginalFileInfo.OriginalCatalogName);
		return result;
	}

	//Version over SetupQueryInfVersionInformationW (:248): RequiredSize in characters including the null
	//terminator. An empty key passes null, which per the SDK copies every resource key as a null-terminated list
	//with an extra null at the end; the read then yields the first key.
	std::wstring DriverStore::QueryInfVersionInformation(const InfInformation& infInformation, unsigned long infIndex, const std::wstring& key)
	{
		::PSP_INF_INFORMATION blob = NativeBlob(infInformation);
		if (blob == nullptr)
		{
			return std::wstring();
		}
		const wchar_t* nativeKey = WideOpt(&key);
		return ReadWideString([&blob, infIndex, nativeKey](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			return qor::win::api::SetupApi::SetupQueryInfVersionInformationW(
				blob, static_cast<UINT>(infIndex), nativeKey, buffer, size, requiredSize) != FALSE;
		});
	}

	//GetInfDriverStoreLocation over SetupGetInfDriverStoreLocationW (:250): the fully qualified driver-store name
	//for the supplied INF, RequiredSize in characters. Both the alternate-platform and locale parameters are
	//optional and nullable.
	std::wstring DriverStore::GetInfDriverStoreLocation(const std::wstring& fileName, const qor::platform::win::AlternatePlatformInfo* alternatePlatform, const std::wstring* localeName)
	{
		::SP_ALTPLATFORM_INFO sdkAlternatePlatform{};
		::SP_ALTPLATFORM_INFO* nativeAlternatePlatform = nullptr;
		if (alternatePlatform != nullptr)
		{
			sdkAlternatePlatform = ToNativeAltPlatformInfo(*alternatePlatform);
			nativeAlternatePlatform = &sdkAlternatePlatform;
		}
		const wchar_t* nativeLocaleName = WideOpt(localeName);
		return ReadWideString([fileName, nativeAlternatePlatform, nativeLocaleName](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			return qor::win::api::SetupApi::SetupGetInfDriverStoreLocationW(
				fileName.c_str(), nativeAlternatePlatform, nativeLocaleName, buffer, size, requiredSize) != FALSE;
		});
	}

	//GetInfPublishedName over SetupGetInfPublishedNameW (:252): the system INF directory name (OEMnnn.inf form)
	//for the supplied driver-store location, RequiredSize in characters.
	std::wstring DriverStore::GetInfPublishedName(const std::wstring& driverStoreLocation)
	{
		return ReadWideString([driverStoreLocation](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			return qor::win::api::SetupApi::SetupGetInfPublishedNameW(
				driverStoreLocation.c_str(), buffer, size, requiredSize) != FALSE;
		});
	}

	//GetInfFileList over SetupGetInfFileListW (:254): the INF files in a directory, returned as null-terminated
	//names with an extra null at the end of the list (RequiredSize in characters, including the terminators). The
	//list is walked to its trailing double null and folded into the vector; a null directoryPath searches
	//%windir%\inf.
	std::vector<std::wstring> DriverStore::GetInfFileList(const std::wstring* directoryPath, unsigned long infStyle)
	{
		std::vector<std::wstring> files;
		const wchar_t* nativeDirectoryPath = WideOpt(directoryPath);
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupGetInfFileListW(
				nativeDirectoryPath, static_cast<DWORD>(infStyle), nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			return files;
		}
		std::vector<wchar_t> buffer(requiredSize, L'\0');
		if (!qor::win::api::SetupApi::SetupGetInfFileListW(
			nativeDirectoryPath, static_cast<DWORD>(infStyle), buffer.data(), requiredSize, &requiredSize))
		{
			return files;
		}
		const wchar_t* current = buffer.data();
		const wchar_t* end = current + requiredSize;
		while (current < end && *current != L'\0')
		{
			files.emplace_back(current);
			current += wcslen(current) + 1;
		}
		return files;
	}

	//The InfInformation value methods (D162 section 3): each routes back through the DriverStore statics above,
	//the design section 3 DeviceInfo/DriverInfo precedent - the descriptor holds the blob, the statics do the
	//SDK marshalling.
	std::wstring InfInformation::FileName(unsigned long infIndex) const
	{
		return DriverStore::QueryInfFileInformation(*this, infIndex);
	}

	qor::platform::win::OriginalFileInfo InfInformation::OriginalFile(unsigned long infIndex, const qor::platform::win::AlternatePlatformInfo* alternatePlatform) const
	{
		return DriverStore::QueryInfOriginalFileInformation(*this, infIndex, alternatePlatform);
	}

	std::wstring InfInformation::Version(unsigned long infIndex, const std::wstring& key) const
	{
		return DriverStore::QueryInfVersionInformation(*this, infIndex, key);
	}

}}}} //qor::io::win::devices