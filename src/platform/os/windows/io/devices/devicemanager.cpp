// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/devicemanager.md

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "bufferlengthhandler.h"
#include "devicemanager.h"
#include "deviceinfo.h"
#include "deviceinfolist.h"
#include "src/platform/os/windows/ui/gui/gdiobjects/icon.h"
#include "src/platform/os/windows/ui/gui/window.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//The seven DeviceManager family bodies land in the DeviceManagerFamilies slices. Every member here is
	//mutating, interactive, or process-global, so each is compile-verified only - referenced from the build,
	//never executed (D162 section 7, D151 hard constraint). A/W pairs collapse to one wide-only method and the
	//.cpp selects W (root Context).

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

	//The machine-qualified Ex variants fold into the base wide-only method as a trailing optional machineName
	//(D161 section 1): the Ex call runs only when machineName is non-null and non-empty, else the base call.
	static const wchar_t* MachineNameParam(const std::wstring* machineName)
	{
		return (machineName != nullptr && !machineName->empty()) ? machineName->c_str() : nullptr;
	}

	//Owner-window extraction (D149): the nullable ref_of<Window>::type folds to the window's HWND or null.
	static ::HWND OwnerHandle(const qor::ref_of<qor::platform::win::Window>::type& owner)
	{
		if (owner.IsNotNull())
		{
			return static_cast<::HWND>(owner->GetHandle().ptr());
		}
		return nullptr;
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

	//Slice 1: hardware profile (setup.h :185-191, 7 members). GetHwProfileList over SetupDiGetHwProfileList
	//(:185) + SetupDiGetHwProfileListExW (:187, optional machineName per the D161 section 1 fold): the list is
	//a PDWORD array with RequiredSize in DWORDs, the currently-active index an optional out. GetHwProfileFriendlyName
	//over SetupDiGetHwProfileFriendlyNameW (:189) + SetupDiGetHwProfileFriendlyNameExW (:191): the friendly-name
	//wide string with RequiredSize in characters. Host-dependent - compile-verified only (D162 section 7).
	std::vector<unsigned long> DeviceManager::GetHwProfileList(unsigned long* currentlyActiveIndex, const std::wstring* machineName)
	{
		std::vector<unsigned long> profiles;
		DWORD activeIndex = 0;
		const auto read = [machineName, &activeIndex, currentlyActiveIndex](DWORD* array, DWORD count, DWORD* requiredCount) -> bool
		{
			if (MachineNameParam(machineName) != nullptr)
			{
				return qor::win::api::SetupApi::SetupDiGetHwProfileListExW(
					array, count, requiredCount, &activeIndex, MachineNameParam(machineName), nullptr) != FALSE;
			}
			return qor::win::api::SetupApi::SetupDiGetHwProfileList(
				array, count, requiredCount, &activeIndex) != FALSE;
		};
		DWORD requiredCount = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			read(nullptr, 0, &requiredCount);
		}
		if (requiredCount == 0)
		{
			return profiles;
		}
		std::vector<DWORD> native(requiredCount, 0);
		if (read(native.data(), requiredCount, &requiredCount))
		{
			profiles.reserve(requiredCount);
			for (DWORD i = 0; i < requiredCount; ++i)
			{
				profiles.push_back(static_cast<unsigned long>(native[i]));
			}
		}
		if (currentlyActiveIndex != nullptr)
		{
			*currentlyActiveIndex = static_cast<unsigned long>(activeIndex);
		}
		return profiles;
	}

	std::wstring DeviceManager::GetHwProfileFriendlyName(unsigned long hwProfile, const std::wstring* machineName)
	{
		if (MachineNameParam(machineName) != nullptr)
		{
			return ReadWideString([hwProfile, machineName](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
			{
				return qor::win::api::SetupApi::SetupDiGetHwProfileFriendlyNameExW(
					static_cast<DWORD>(hwProfile), buffer, size, requiredSize, MachineNameParam(machineName), nullptr) != FALSE;
			});
		}
		return ReadWideString([hwProfile](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			return qor::win::api::SetupApi::SetupDiGetHwProfileFriendlyNameW(
				static_cast<DWORD>(hwProfile), buffer, size, requiredSize) != FALSE;
		});
	}

	//Slice 2: icon loaders (setup.h :195-196, 2 members). LoadClassIcon over SetupDiLoadClassIcon
	//(:195): the out-parameters per D162 section 1 - ref_of<Icon>::type& largeIcon, int& miniIconIndex -
	//with the .cpp constructing Icon(h, /*own=*/false) (D150). LoadDeviceIcon over SetupDiLoadDeviceIcon
	//(:196): the phase-2 DeviceInfoList/DeviceInfo native handles marshalled by re-enumerating the device at
	//its index (the descriptor holds no native struct), plain unsigned sizes with the D153 IconSize*
	//constants available at the call site, Icon(h, /*own=*/false) (D150/D162 section 1). Interactive -
	//compile-verified only (D162 section 7).

	bool DeviceManager::LoadClassIcon(const qor::GUID& classGuid, qor::ref_of<qor::platform::win::Icon>::type& largeIcon, int& miniIconIndex)
	{
		//::GUID and qor::GUID are field-for-field identical layout.
		::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(&classGuid);
		::HICON hIcon = nullptr;
		int nativeMiniIconIndex = 0;
		const bool result = qor::win::api::SetupApi::SetupDiLoadClassIcon(&nativeGuid, &hIcon, &nativeMiniIconIndex) != FALSE;
		if (result)
		{
			largeIcon = new_ref<qor::platform::win::Icon>(qor::platform::win::PrimitiveHandle(hIcon), false);
			miniIconIndex = nativeMiniIconIndex;
		}
		return result;
	}

	bool DeviceManager::LoadDeviceIcon(const DeviceInfoList& deviceInfoList, const DeviceInfo& device, unsigned long width, unsigned long height, qor::ref_of<qor::platform::win::Icon>::type& icon)
	{
		//The descriptor holds no native struct of its own; the node is resolved by re-enumerating the
		//owning list's handle at this descriptor's index (the deviceinfo.cpp EnumDeviceInfoAt shape).
		::SP_DEVINFO_DATA devInfoData;
		devInfoData.cbSize = sizeof(::SP_DEVINFO_DATA);
		if (!qor::win::api::SetupApi::SetupDiEnumDeviceInfo(
			static_cast<HDEVINFO>(deviceInfoList.ptr()), static_cast<DWORD>(device.Index()), &devInfoData))
		{
			return false;
		}
		::HICON hIcon = nullptr;
		const bool result = qor::win::api::SetupApi::SetupDiLoadDeviceIcon(
			static_cast<HDEVINFO>(deviceInfoList.ptr()), &devInfoData,
			static_cast<UINT>(width), static_cast<UINT>(height), 0, &hIcon) != FALSE;
		if (result)
		{
			icon = new_ref<qor::platform::win::Icon>(qor::platform::win::PrimitiveHandle(hIcon), false);
		}
		return result;
	}

	//Slice 3: error dialogs (setup.h :378-385, 8 members - recorded over-cap slice, D162 section 6). All four
	//return a DPROMPT_* UINT data value (DPROMPT_SUCCESS is 0, setupapi.h:3017) with no failure sentinel, so
	//the api_layer binds the raw pass-through (errdialogs.cpp) and the wrapper folds the UINT to bool with the
	//success predicate == DPROMPT_SUCCESS. CopyError folds its path-buffer retry into the std::wstring out
	//per the D162 section 2 PromptForDisk shape; the remaining three take no buffer. All interactive -
	//compile-verified only (D162 section 7).

	bool DeviceManager::CopyError(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring* diskName, const std::wstring* pathToSource, const std::wstring& sourceFile, const std::wstring& targetPathFile, unsigned long win32ErrorCode, unsigned long style, std::wstring& path)
	{
		//The path-buffer retry runs as a raw pass-through (no CheckReturn at the api_layer - the DPROMPT_*
		//data value binds raw, errdialogs.cpp), so both passes are issued here: the probe populates
		//PathRequiredSize under ExpectedBufferLengthHandler, the filled pass reports the final DPROMPT_* value.
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupCopyErrorW(
				OwnerHandle(owner), WideOpt(&dialogTitle), WideOpt(diskName), WideOpt(pathToSource),
				sourceFile.c_str(), WideOpt(&targetPathFile), static_cast<UINT>(win32ErrorCode),
				static_cast<DWORD>(style), nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			path.clear();
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize + 1, L'\0');
		const UINT status = qor::win::api::SetupApi::SetupCopyErrorW(
			OwnerHandle(owner), WideOpt(&dialogTitle), WideOpt(diskName), WideOpt(pathToSource),
			sourceFile.c_str(), WideOpt(&targetPathFile), static_cast<UINT>(win32ErrorCode),
			static_cast<DWORD>(style), buffer.data(), requiredSize + 1, &requiredSize);
		path.assign(buffer.data());
		return status == DPROMPT_SUCCESS;
	}

	bool DeviceManager::RenameError(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring& sourceFile, const std::wstring& targetFile, unsigned long win32ErrorCode, unsigned long style)
	{
		return qor::win::api::SetupApi::SetupRenameErrorW(
			OwnerHandle(owner), WideOpt(&dialogTitle), sourceFile.c_str(), targetFile.c_str(),
			static_cast<UINT>(win32ErrorCode), static_cast<DWORD>(style)) == DPROMPT_SUCCESS;
	}

	bool DeviceManager::DeleteError(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring& file, unsigned long win32ErrorCode, unsigned long style)
	{
		return qor::win::api::SetupApi::SetupDeleteErrorW(
			OwnerHandle(owner), WideOpt(&dialogTitle), file.c_str(),
			static_cast<UINT>(win32ErrorCode), static_cast<DWORD>(style)) == DPROMPT_SUCCESS;
	}

	bool DeviceManager::BackupError(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring& sourceFile, const std::wstring& targetFile, unsigned long win32ErrorCode, unsigned long style)
	{
		return qor::win::api::SetupApi::SetupBackupErrorW(
			OwnerHandle(owner), WideOpt(&dialogTitle), sourceFile.c_str(), targetFile.c_str(),
			static_cast<UINT>(win32ErrorCode), static_cast<DWORD>(style)) == DPROMPT_SUCCESS;
	}

	//Slice 4: disk prompt (setup.h :375-376, 2 members). PromptForDisk over SetupPromptForDiskW: the
	//D162 section 2 signature - the path-buffer retry runs as two raw passes (the probe populates
	//PathRequiredSize under ExpectedBufferLengthHandler, the filled pass reports the final DPROMPT_* value,
	//the raw pass-through binding at sourcelist.cpp) folded into the std::wstring& path out and the UINT
	//status to bool with the success predicate == DPROMPT_SUCCESS. Interactive - compile-verified only.

	bool DeviceManager::PromptForDisk(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring& diskName, const std::wstring* pathToSource, const std::wstring& fileSought, const std::wstring& tagFile, unsigned long diskPromptStyle, std::wstring& path)
	{
		DWORD requiredSize = 0;
		{
			ExpectedBufferLengthHandler bufferLengthHandler;
			qor::win::api::SetupApi::SetupPromptForDiskW(
				OwnerHandle(owner), WideOpt(&dialogTitle), WideOpt(&diskName), WideOpt(pathToSource),
				fileSought.c_str(), WideOpt(&tagFile), static_cast<DWORD>(diskPromptStyle),
				nullptr, 0, &requiredSize);
		}
		if (requiredSize == 0)
		{
			path.clear();
			return false;
		}
		std::vector<wchar_t> buffer(requiredSize + 1, L'\0');
		const UINT status = qor::win::api::SetupApi::SetupPromptForDiskW(
			OwnerHandle(owner), WideOpt(&dialogTitle), WideOpt(&diskName), WideOpt(pathToSource),
			fileSought.c_str(), WideOpt(&tagFile), static_cast<DWORD>(diskPromptStyle),
			buffer.data(), requiredSize + 1, &requiredSize);
		path.assign(buffer.data());
		return status == DPROMPT_SUCCESS;
	}

	//Slice 5: class install actions (setup.h :157-160, 4 members). InstallClass over SetupDiInstallClassW
	//(:158): nullable Window owner per D149, the const FileQueue& borrow marshalled through its native-handle
	//accessor (the phase-4 FileQueue). The Ex pair folds as an optional interface-class-GUID parameter per the
	//D161 section 1 pattern (SetupDiInstallClassExW, :160, the Reserved parameters dropped). Mutating -
	//compile-verified only (D162 section 7).

	bool DeviceManager::InstallClass(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& infFileName, unsigned long flags, const FileQueue& fileQueue, const qor::GUID* interfaceClassGuid)
	{
		if (interfaceClassGuid != nullptr)
		{
			//::GUID and qor::GUID are field-for-field identical layout.
			::GUID nativeGuid = *reinterpret_cast<const ::GUID*>(interfaceClassGuid);
			return qor::win::api::SetupApi::SetupDiInstallClassExW(
				OwnerHandle(owner), infFileName.c_str(), static_cast<DWORD>(flags),
				static_cast<HSPFILEQ>(fileQueue.nativeHandle()), &nativeGuid, nullptr, nullptr) != FALSE;
		}
		return qor::win::api::SetupApi::SetupDiInstallClassW(
			OwnerHandle(owner), infFileName.c_str(), static_cast<DWORD>(flags),
			static_cast<HSPFILEQ>(fileQueue.nativeHandle())) != FALSE;
	}

	//Slice 6: platform path override (setup.h :280-281, 2 members). SetPlatformPathOverride over
	//SetupSetPlatformPathOverrideW: the process-global override the FileQueue families' alternate-platform
	//members pair with (the pair moved here from the phase-4 family per D147). Process-global -
	//compile-verified only (D162 section 7).

	bool DeviceManager::SetPlatformPathOverride(const std::wstring& platformPathOverride)
	{
		return qor::win::api::SetupApi::SetupSetPlatformPathOverrideW(
			platformPathOverride.c_str()) != FALSE;
	}

	//Slice 7: backup and non-interactive (setup.h :473-478, 6 members). GetBackupInformation over
	//SetupGetBackupInformationW: the BackupQueueParams mirror (structures.h, the phase-7 scaffold) marshalled
	//as an out-parameter with cbSize set from the SDK sizeof (the driverstore.cpp QueryInfOriginalFile
	//precedent), the V2 shape in this build (USE_SP_BACKUP_QUEUE_PARAMS_V1 is not defined). PrepareQueueForRestore
	//over SetupPrepareQueueForRestoreW: the const FileQueue& borrow through its native-handle accessor.
	//SetNonInteractiveMode/GetNonInteractiveMode over :477-478 fold the BOOL to bool. Mutating/process-global
	//- compile-verified only (GetNonInteractiveMode kept with the family for consistency, D162 section 7).

	bool DeviceManager::GetBackupInformation(const FileQueue& fileQueue, qor::platform::win::BackupQueueParams& backupParams)
	{
		backupParams.FullInfPath[0] = L'\0';
		backupParams.ReinstallInstance[0] = L'\0';
		::SP_BACKUP_QUEUE_PARAMS_W sdkParams{};
		sdkParams.cbSize = static_cast<DWORD>(sizeof(::SP_BACKUP_QUEUE_PARAMS_W));
		if (!qor::win::api::SetupApi::SetupGetBackupInformationW(
			static_cast<HSPFILEQ>(fileQueue.nativeHandle()), &sdkParams))
		{
			return false;
		}
		backupParams.cbSize = sdkParams.cbSize;
		backupParams.FilenameOffset = sdkParams.FilenameOffset;
		//The mirror fields are fixed TCHAR[MaxPathName] arrays (D157 mapping), so the copy is bounded by the
		//mirror's own capacity rather than the source length.
		wcscpy_s(backupParams.FullInfPath, sdkParams.FullInfPath);
		wcscpy_s(backupParams.ReinstallInstance, sdkParams.ReinstallInstance);
		return true;
	}

	bool DeviceManager::PrepareQueueForRestore(const FileQueue& fileQueue, const std::wstring& backupPath, unsigned long restoreFlags)
	{
		return qor::win::api::SetupApi::SetupPrepareQueueForRestoreW(
			static_cast<HSPFILEQ>(fileQueue.nativeHandle()), backupPath.c_str(),
			static_cast<DWORD>(restoreFlags)) != FALSE;
	}

	bool DeviceManager::SetNonInteractiveMode(bool nonInteractive)
	{
		return qor::win::api::SetupApi::SetupSetNonInteractiveMode(nonInteractive ? TRUE : FALSE) != FALSE;
	}

	bool DeviceManager::GetNonInteractiveMode()
	{
		return qor::win::api::SetupApi::SetupGetNonInteractiveMode() != FALSE;
	}

}}}} //qor::io::win::devices