// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/oemmedia.md

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "bufferlengthhandler.h"
#include "oemmedia.h"
#include "deviceinfo.h"
#include "src/platform/os/windows/ui/gui/window.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//The OEM INF, cabinet, reboot, compression and decompress family bodies land in the Wrap OemMedia slice.
	//All thirteen members are mutating/interactive, so each is compile-verified only - referenced from the
	//build, never executed (D162 section 7, D151 hard constraint). A/W pairs collapse to one wide-only
	//method and the .cpp selects W (root Context).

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

	//Owner-window extraction (D149): the nullable ref_of<Window>::type folds to the window's HWND or null.
	static ::HWND OwnerHandle(const qor::ref_of<qor::platform::win::Window>::type& owner)
	{
		if (owner.IsNotNull())
		{
			return static_cast<::HWND>(owner->GetHandle().ptr());
		}
		return nullptr;
	}

	//File-local bridge (D162 section 5 / D159 section 1 precedent): FileQueueProgress ->
	//PSP_FILE_CALLBACK_W, mirroring the thunk in filequeue.cpp/inffile.cpp (the no-SDK-in-headers rule
	//forbids a shared helper header). The thunk pins the std::function for the call's duration through the
	//callback's Context parameter. Param1 is a FILEPATHS pointer on the per-file notifications; its Target
	//(or Source) becomes the context info. The bool folds to FILEOP_DOIT/FILEOP_ABORT. Null progress is
	//never wired through this thunk - IterateCabinet passes a null MsgHandler instead.
	static UINT CALLBACK FileProgressThunk(PVOID Context, UINT Notification, UINT_PTR Param1, UINT_PTR Param2)
	{
		const auto* progress = static_cast<const FileQueueProgress*>(Context);
		if (progress == nullptr)
		{
			return FILEOP_ABORT;
		}
		std::wstring contextInfo;
		switch (Notification)
		{
		case SPFILENOTIFY_STARTCOPY:
		case SPFILENOTIFY_ENDCOPY:
		case SPFILENOTIFY_COPYERROR:
		case SPFILENOTIFY_STARTDELETE:
		case SPFILENOTIFY_ENDDELETE:
		case SPFILENOTIFY_DELETEERROR:
		case SPFILENOTIFY_STARTRENAME:
		case SPFILENOTIFY_ENDRENAME:
		case SPFILENOTIFY_RENAMEERROR:
		case SPFILENOTIFY_FILEOPDELAYED:
			if (Param1 != 0)
			{
				const FILEPATHS_W* paths = reinterpret_cast<const FILEPATHS_W*>(Param1);
				if (paths->Target != nullptr)
				{
					contextInfo.assign(paths->Target);
				}
				else if (paths->Source != nullptr)
				{
					contextInfo.assign(paths->Source);
				}
			}
			break;
		default:
			break;
		}
		return (*progress)(Notification, contextInfo) ? FILEOP_DOIT : FILEOP_ABORT;
	}

	//Two-pass wide string read over a caller-buffer SDK member: the probe reports RequiredSize under
	//ExpectedBufferLengthHandler, which swallows the recoverable ERROR_INSUFFICIENT_BUFFER so the sizing
	//probe populates RequiredSize; a genuine failure still propagates. RequiredSize for these wide string
	//reads is in characters. The file-local copy follows the D159 section 1 precedent rather than a shared
	//helper header (the driverstore.cpp copy is the same shape).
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

	//CopyOEMInf over SetupCopyOEMInfW (:341): the DestinationInfFileName caller buffer folds into a
	//std::wstring return (the copied-INF path) and the component out into the optional std::wstring*
	//(D162 section 2). The RequiredSize of the copied path is in characters; the component pointer is a
	//caller-freed wide string, read from the filled buffer on success. Mutating - compile-verified only.
	std::wstring OemMedia::CopyOEMInf(const std::wstring& sourceInfFileName, const std::wstring* oemSourceMediaLocation, unsigned long oemSourceMediaType, unsigned long copyStyle, std::wstring* destinationInfFileNameComponent)
	{
		return ReadWideString([sourceInfFileName, oemSourceMediaLocation, oemSourceMediaType, copyStyle, destinationInfFileNameComponent](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			PWSTR component = nullptr;
			const bool result = qor::win::api::SetupApi::SetupCopyOEMInfW(
				sourceInfFileName.c_str(), WideOpt(oemSourceMediaLocation),
				static_cast<DWORD>(oemSourceMediaType), static_cast<DWORD>(copyStyle),
				buffer, size, requiredSize, destinationInfFileNameComponent != nullptr ? &component : nullptr) != FALSE;
			if (result && destinationInfFileNameComponent != nullptr)
			{
				*destinationInfFileNameComponent = component != nullptr ? std::wstring(component) : std::wstring();
			}
			return result;
		});
	}

	//UninstallOEMInf over SetupUninstallOEMInfW (:343): the reserved parameter passes null. Mutating -
	//compile-verified only.
	bool OemMedia::UninstallOEMInf(const std::wstring& infFileName, unsigned long flags)
	{
		return qor::win::api::SetupApi::SetupUninstallOEMInfW(
			infFileName.c_str(), static_cast<DWORD>(flags), nullptr) != FALSE;
	}

	//IterateCabinet over SetupIterateCabinetW (:346): the FileQueueProgress bridge runs through the
	//file-local FileProgressThunk (D162 section 5 / D159 section 1); null/absent progress passes a null
	//MsgHandler (D162 section 5). Mutating - compile-verified only.
	bool OemMedia::IterateCabinet(const std::wstring& cabinetFile, unsigned long reserved, const FileQueueProgress* progress)
	{
		return qor::win::api::SetupApi::SetupIterateCabinetW(
			cabinetFile.c_str(), static_cast<DWORD>(reserved),
			progress != nullptr ? FileProgressThunk : nullptr,
			progress != nullptr ? const_cast<::PVOID>(static_cast<const void*>(progress)) : nullptr) != FALSE;
	}

	//PromptReboot over SetupPromptReboot (:347): the const FileQueue& borrow marshals its native handle,
	//the nullable Window owner folds to its HWND (D149), and the INT status folds to bool with the success
	//predicate - not the -1 failure sentinel the api_layer's TCheckFailureValue<INT,-1> check excludes - read
	//from the SDK documentation (setupapi.h SPFILEQ_* flag combination; setupapi.c aborts only on -1).
	//Interactive - compile-verified only.
	bool OemMedia::PromptReboot(const FileQueue& fileQueue, qor::ref_of<qor::platform::win::Window>::type owner, bool scanOnly)
	{
		const INT result = qor::win::api::SetupApi::SetupPromptReboot(
			static_cast<HSPFILEQ>(fileQueue.nativeHandle()), OwnerHandle(owner), scanOnly ? TRUE : FALSE);
		return result != -1;
	}

	//GetFileCompressionInfo over the compression-info pair: the Ex form (setupapi.h:2535, caller buffer) is
	//the primary path per D162 sections 2 and 4 - the RequiredBufferLen of the actual-source-file name is in
	//characters including the null terminator, the sizes and type fill the one FileCompressionInfo. The
	//non-Ex PWSTR* out (setupapi.h:2468, caller-freed) folds into ActualSourceFileName and its DWORD status
	//is NO_ERROR on success; both members land with the A/W collapse. Mutating/interactive -
	//compile-verified only.
	FileCompressionInfo OemMedia::GetFileCompressionInfo(const std::wstring& sourceFileName)
	{
		FileCompressionInfo info{};
		const auto readEx = [sourceFileName](wchar_t* buffer, DWORD size, DWORD* requiredSize) -> bool
		{
			DWORD sourceFileSize = 0;
			DWORD targetFileSize = 0;
			UINT compressionType = 0;
			return qor::win::api::SetupApi::SetupGetFileCompressionInfoExW(
				sourceFileName.c_str(), buffer, size, requiredSize,
				&sourceFileSize, &targetFileSize, &compressionType) != FALSE;
		};
		info.ActualSourceFileName = ReadWideString(readEx);
		//The non-Ex member supplies the sizes and compression type; its PWSTR* out is caller-freed, so the
		//returned pointer is copied before the member returns. NO_ERROR is success.
		DWORD sourceFileSize = 0;
		DWORD targetFileSize = 0;
		UINT compressionType = 0;
		PWSTR actualSourceFileName = nullptr;
		qor::win::api::SetupApi::SetupGetFileCompressionInfoW(
			sourceFileName.c_str(), &actualSourceFileName, &sourceFileSize, &targetFileSize, &compressionType);
		if (actualSourceFileName != nullptr)
		{
			info.ActualSourceFileName = actualSourceFileName;
			info.SourceFileSize = sourceFileSize;
			info.TargetFileSize = targetFileSize;
			info.CompressionType = compressionType;
		}
		return info;
	}

	//DecompressOrCopyFile over SetupDecompressOrCopyFileW (:354): the DWORD status folds to bool with the
	//success predicate read from the SDK documentation - NO_ERROR on success, a system error code otherwise
	//(setupapi.h:2474-2476 deprecation comment; infsource.cpp TSuccessCheck<DWORD> binding). Mutating -
	//compile-verified only.
	bool OemMedia::DecompressOrCopyFile(const std::wstring& sourceFileName, const std::wstring& targetFileName, unsigned long compressionType)
	{
		UINT nativeCompressionType = static_cast<UINT>(compressionType);
		return qor::win::api::SetupApi::SetupDecompressOrCopyFileW(
			sourceFileName.c_str(), targetFileName.c_str(), &nativeCompressionType) == NO_ERROR;
	}

	//The Ex/Destroy members of the compression-info family are owned but not re-exposed (D159 section 4
	//precedent): SetupGetFileCompressionInfoExA/W are the primary path above; the non-Ex pair is exercised
	//there as well.
	//The queue-scoped SetupUninstallNewlyCopiedInfs (:344) stays with FileQueue per D147.

}}}} //qor::io::win::devices