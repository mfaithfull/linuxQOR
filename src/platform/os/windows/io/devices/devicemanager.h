// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/devicemanager.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEMANAGER
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEMANAGER

#include <string>
#include <vector>

#include "src/qor/essentials/datastructures/guid.h"
#include "src/qor/memory/reference/reference.h"
#include "src/platform/os/windows/common/structures.h"
#include "deviceinfo.h"
#include "filequeue.h"

namespace qor { namespace platform { namespace win { class Window; class Icon; } } }

namespace qor { namespace io { namespace win { namespace devices {

	class DeviceInfoList;

	//DeviceManager: stateless statics over the seven remaining setup.h families (design section 4.12, the D147
	//partition's 31 members): hardware profile :185-191, icon loaders :195-196, error dialogs :378-385, the disk
	//prompt :375-376, class install actions :157-160, platform path override :280-281, and backup/non-interactive
	//:473-478. A/W pairs collapse to one wide-only method; the .cpp selects W. The machine-qualified Ex variants
	//fold as a trailing optional machineName (D161 section 1, Reserved dropped). Owner-window parameters take
	//nullable ref_of<Window>::type (D149). The icon loaders take out-parameters and build Icon(h, own=false) in
	//the .cpp (D150/D162 section 1), with the D153 IconSize* constants available at the call site. PromptForDisk
	//and CopyError fold their path-buffer retry into a std::wstring out and the UINT status to bool
	//(D162 section 2); the remaining status-returning members fold to bool with the success predicate read from
	//the SDK documentation at edit time. No system or winqor_api* include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) DeviceManager
	{
	public:

		//Hardware profile. Host-dependent - compile-verified only (D162 section 7).
		static std::vector<unsigned long> GetHwProfileList(unsigned long* currentlyActiveIndex = nullptr, const std::wstring* machineName = nullptr);

		static std::wstring GetHwProfileFriendlyName(unsigned long hwProfile, const std::wstring* machineName = nullptr);

		//Icon loaders. The out-parameters per D162 section 1; the .cpp constructs Icon(h, /*own=*/false)
		//(D150). Interactive - compile-verified only.
		static bool LoadClassIcon(const qor::GUID& classGuid, qor::ref_of<qor::platform::win::Icon>::type& largeIcon, int& miniIconIndex);

		static bool LoadDeviceIcon(const DeviceInfoList& deviceInfoList, const DeviceInfo& device, unsigned long width, unsigned long height, qor::ref_of<qor::platform::win::Icon>::type& icon);

		//Error dialogs. CopyError folds the path-buffer retry into a std::wstring out (D162 section 2); the
		//UINT status folds to bool. Interactive - compile-verified only.
		static bool CopyError(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring* diskName, const std::wstring* pathToSource, const std::wstring& sourceFile, const std::wstring& targetPathFile, unsigned long win32ErrorCode, unsigned long style, std::wstring& path);

		static bool RenameError(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring& sourceFile, const std::wstring& targetFile, unsigned long win32ErrorCode, unsigned long style);

		static bool DeleteError(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring& file, unsigned long win32ErrorCode, unsigned long style);

		static bool BackupError(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring& sourceFile, const std::wstring& targetFile, unsigned long win32ErrorCode, unsigned long style);

		//Disk prompt. The path-buffer retry folds into the std::wstring out (D162 section 2). Interactive -
		//compile-verified only.
		static bool PromptForDisk(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& dialogTitle, const std::wstring& diskName, const std::wstring* pathToSource, const std::wstring& fileSought, const std::wstring& tagFile, unsigned long diskPromptStyle, std::wstring& path);

		//Class install actions. The Ex pair folds as an optional interface-class GUID (D161 section 1). Mutating
		//- compile-verified only.
		static bool InstallClass(qor::ref_of<qor::platform::win::Window>::type owner, const std::wstring& infFileName, unsigned long flags, const FileQueue& fileQueue, const qor::GUID* interfaceClassGuid = nullptr);

		//Platform path override. Process-global - compile-verified only.
		static bool SetPlatformPathOverride(const std::wstring& platformPathOverride);

		//Backup and non-interactive. Mutating/process-global - compile-verified only.
		static bool GetBackupInformation(const FileQueue& fileQueue, qor::platform::win::BackupQueueParams& backupParams);

		static bool PrepareQueueForRestore(const FileQueue& fileQueue, const std::wstring& backupPath, unsigned long restoreFlags);

		static bool SetNonInteractiveMode(bool nonInteractive);

		static bool GetNonInteractiveMode();
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_DEVICEMANAGER