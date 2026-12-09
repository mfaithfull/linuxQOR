// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/oemmedia.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_OEMMEDIA
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_OEMMEDIA

#include <string>

#include "src/qor/memory/reference/reference.h"
#include "src/platform/os/windows/common/structures.h"
#include "filequeue.h"
#include "types.h"

namespace qor { namespace platform { namespace win { class Window; } } }

namespace qor { namespace io { namespace win { namespace devices {

	//OemMedia: stateless statics over the OEM INF, cabinet, reboot, compression and decompress families
	//(design section 4.12, the D147 partition's 13 setup.h members at :340-343, :345-347 and :349-354; the
	//queue-scoped SetupUninstallNewlyCopiedInfs stays with FileQueue per D147). A/W pairs collapse to one
	//wide-only method; the .cpp selects W. CopyOEMInf folds the DestinationInfFileName caller buffer into a
	//std::wstring return and the component out into an optional std::wstring* (D162 section 2); IterateCabinet
	//takes the FileQueueProgress bridge through a duplicated file-local thunk in oemmedia.cpp (D162 section 5 /
	//D159 section 1); PromptReboot borrows the phase-4 FileQueue and takes the nullable Window owner (D149);
	//the compression-info pair fills one FileCompressionInfo (D162 sections 2 and 4). No system or winqor_api*
	//include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) OemMedia
	{
	public:

		//OEM INF, cabinet and reboot. All mutating/interactive - compile-verified only (D162 section 7).
		static std::wstring CopyOEMInf(const std::wstring& sourceInfFileName, const std::wstring* oemSourceMediaLocation, unsigned long oemSourceMediaType, unsigned long copyStyle, std::wstring* destinationInfFileNameComponent = nullptr);

		static bool UninstallOEMInf(const std::wstring& infFileName, unsigned long flags);

		static bool IterateCabinet(const std::wstring& cabinetFile, unsigned long reserved, const FileQueueProgress* progress = nullptr);

		static bool PromptReboot(const FileQueue& fileQueue, qor::ref_of<qor::platform::win::Window>::type owner = {}, bool scanOnly = false);

		//Compression info and decompress. GetFileCompressionInfo fills one FileCompressionInfo; the non-Ex
		//PWSTR* out folds into ActualSourceFileName and the Ex caller-buffer form is the primary path
		//(D162 sections 2 and 4). Mutating/interactive - compile-verified only.
		static FileCompressionInfo GetFileCompressionInfo(const std::wstring& sourceFileName);

		static bool DecompressOrCopyFile(const std::wstring& sourceFileName, const std::wstring& targetFileName, unsigned long compressionType);
	};

}}}}//qor::io::win::devices

#endif//QOR_PP_H_OS_WINDOWS_IO_DEVICES_OEMMEDIA