// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/filequeue.md

#include "src/configuration/configuration.h"

#include <string>

#include "filequeue.h"
#include "src/platform/os/windows/ui/gui/window.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "src/platform/os/windows/api_layer/setup/setup.h"

namespace qor { namespace io { namespace win { namespace devices {

	//The AW-bound setup.h members declare PCSTR buffers while qor_pp_unicode binds their *W exports, so the
	//wide bytes are handed over as-is. The file-queue family declares clean A/W pairs with PCWSTR on the W
	//variants, so the wide strings pass through as-is; WideOpt folds an empty/absent optional string to null.
	static PCWSTR WideOpt(const std::wstring* text)
	{
		if (text == nullptr || text->empty())
		{
			return nullptr;
		}
		return text->c_str();
	}

	//File-local bridge (D159 section 1): FileQueueProgress -> PSP_FILE_CALLBACK_W, mirroring the thunk in
	//inffile.cpp (the no-SDK-in-headers rule forbids a shared helper header). The thunk pins the std::function
	//for the call's duration through the callback's Context parameter. Param1 is a FILEPATHS pointer on the
	//per-file notifications the SDK documents; its Target (or Source) becomes the context info. The bool folds
	//to FILEOP_DOIT/FILEOP_ABORT. Null progress is never wired through this thunk.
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

	//Owner-window extraction (D149): the nullable ref_of<Window>::type folds to the window's HWND or null.
	static ::HWND OwnerHandle(const qor::ref_of<qor::platform::win::Window>::type& owner)
	{
		if (owner.IsNotNull())
		{
			return static_cast<::HWND>(owner->GetHandle().ptr());
		}
		return nullptr;
	}

	//File queue lifecycle (slice 1). The constructor opens via SetupOpenFileQueue; the destructor closes via
	//SetupCloseFileQueue unless Detach()ed. SetAlternatePlatform marshals the AlternatePlatformInfo mirror
	//field-for-field into the SDK SP_ALTPLATFORM_INFO (V2 in this build - USE_SP_ALTPLATFORM_INFO_V3 is not
	//defined, so the V3-only ProductType/SuiteMask/BuildNumber mirror fields are not carried); compile-verified
	//only (D159 section 5). GetCount/GetFlags/SetFlags take plain unsigned (D159 section 2).

	FileQueue::FileQueue()
		: m_handle(qor::win::api::SetupApi::SetupOpenFileQueue())
	{
	}

	FileQueue::FileQueue(void* h)
		: m_handle(h)
	{
	}

	FileQueue::FileQueue(FileQueue&& src) noexcept
		: m_handle(src.m_handle.ptr())
	{
		*src.m_handle.pptr() = nullptr;
	}

	FileQueue& FileQueue::operator=(FileQueue&& src) noexcept
	{
		if (this != &src)
		{
			void* released = Detach();
			if (released != nullptr)
			{
				qor::win::api::SetupApi::SetupCloseFileQueue(static_cast<HSPFILEQ>(released));
			}
			*m_handle.pptr() = *src.m_handle.pptr();
			*src.m_handle.pptr() = nullptr;
		}
		return *this;
	}

	FileQueue::~FileQueue()
	{
		void* released = Detach();
		if (released != nullptr)
		{
			qor::win::api::SetupApi::SetupCloseFileQueue(static_cast<HSPFILEQ>(released));
		}
	}

	void* FileQueue::Detach()
	{
		void* h = m_handle.ptr();
		*m_handle.pptr() = nullptr;
		return h;
	}

	FileQueue::operator bool() const
	{
		return m_handle.ptr() != nullptr;
	}

	bool FileQueue::IsNull() const
	{
		return m_handle.ptr() == nullptr;
	}

	void* FileQueue::nativeHandle() const
	{
		return m_handle.ptr();
	}

	bool FileQueue::SetAlternatePlatform(const qor::platform::win::AlternatePlatformInfo& alternatePlatformInfo, const std::wstring* catalogFile)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::SP_ALTPLATFORM_INFO sdkInfo{};
		sdkInfo.cbSize = static_cast<DWORD>(sizeof(::SP_ALTPLATFORM_INFO));
		sdkInfo.Platform = alternatePlatformInfo.Platform;
		sdkInfo.MajorVersion = alternatePlatformInfo.MajorVersion;
		sdkInfo.MinorVersion = alternatePlatformInfo.MinorVersion;
		sdkInfo.ProcessorArchitecture = alternatePlatformInfo.ProcessorArchitecture;
		sdkInfo.Flags = alternatePlatformInfo.Flags;
		sdkInfo.FirstValidatedMajorVersion = alternatePlatformInfo.FirstValidatedMajorVersion;
		sdkInfo.FirstValidatedMinorVersion = alternatePlatformInfo.FirstValidatedMinorVersion;
		return qor::win::api::SetupApi::SetupSetFileQueueAlternatePlatformW(
			static_cast<HSPFILEQ>(m_handle.ptr()),
			&sdkInfo,
			WideOpt(catalogFile)) != FALSE;
	}

	unsigned FileQueue::GetCount(unsigned subQueueOp)
	{
		if (m_handle.ptr() == nullptr)
		{
			return 0;
		}
		UINT numOperations = 0;
		qor::win::api::SetupApi::SetupGetFileQueueCount(
			static_cast<HSPFILEQ>(m_handle.ptr()), static_cast<UINT>(subQueueOp), &numOperations);
		return static_cast<unsigned>(numOperations);
	}

	unsigned FileQueue::GetFlags()
	{
		if (m_handle.ptr() == nullptr)
		{
			return 0;
		}
		DWORD flags = 0;
		qor::win::api::SetupApi::SetupGetFileQueueFlags(static_cast<HSPFILEQ>(m_handle.ptr()), &flags);
		return static_cast<unsigned>(flags);
	}

	bool FileQueue::SetFlags(unsigned mask, unsigned flags)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupSetFileQueueFlags(
			static_cast<HSPFILEQ>(m_handle.ptr()), static_cast<DWORD>(mask), static_cast<DWORD>(flags)) != FALSE;
	}

	//File queue copy (slice 2). All mutating - compile-verified only (D151). QueueCopyIndirect assembles
	//SP_FILE_COPY_PARAMS_W from the FileCopyParams mirror (D159 section 3): cbSize and QueueHandle are filled
	//internally, LayoutInf resolves from the optional InfFile borrow through the phase-3 native-handle accessor.

	bool FileQueue::QueueCopy(const std::wstring* sourceRootPath, const std::wstring* sourcePath, const std::wstring& sourceFilename, const std::wstring* sourceDescription, const std::wstring* sourceTagfile, const std::wstring& targetDirectory, const std::wstring* targetFilename, qor::platform::win::CopyStyle copyStyle)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupQueueCopyW(
			static_cast<HSPFILEQ>(m_handle.ptr()),
			WideOpt(sourceRootPath),
			WideOpt(sourcePath),
			sourceFilename.c_str(),
			WideOpt(sourceDescription),
			WideOpt(sourceTagfile),
			targetDirectory.c_str(),
			WideOpt(targetFilename),
			static_cast<DWORD>(copyStyle)) != FALSE;
	}

	bool FileQueue::QueueCopyIndirect(const qor::platform::win::FileCopyParams& copyParams, const InfFile* layoutInf)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::SP_FILE_COPY_PARAMS_W sdkParams{};
		sdkParams.cbSize = static_cast<DWORD>(sizeof(::SP_FILE_COPY_PARAMS_W));
		sdkParams.QueueHandle = static_cast<HSPFILEQ>(m_handle.ptr());
		sdkParams.SourceRootPath = WideOpt(&copyParams.SourceRootPath);
		sdkParams.SourcePath = WideOpt(&copyParams.SourcePath);
		sdkParams.SourceFilename = copyParams.SourceFilename.c_str();
		sdkParams.SourceDescription = WideOpt(&copyParams.SourceDescription);
		sdkParams.SourceTagfile = WideOpt(&copyParams.SourceTagfile);
		sdkParams.TargetDirectory = copyParams.TargetDirectory.c_str();
		sdkParams.TargetFilename = WideOpt(&copyParams.TargetFilename);
		sdkParams.CopyStyle = static_cast<DWORD>(copyParams.CopyStyle);
		sdkParams.LayoutInf = layoutInf != nullptr ? static_cast<HINF>(layoutInf->nativeHandle()) : nullptr;
		sdkParams.SecurityDescriptor = WideOpt(&copyParams.SecurityDescriptor);
		return qor::win::api::SetupApi::SetupQueueCopyIndirectW(&sdkParams) != FALSE;
	}

	bool FileQueue::QueueDefaultCopy(const InfFile& inf, const std::wstring* sourceRootPath, const std::wstring& sourceFilename, const std::wstring* targetFilename, qor::platform::win::CopyStyle copyStyle)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupQueueDefaultCopyW(
			static_cast<HSPFILEQ>(m_handle.ptr()),
			static_cast<HINF>(inf.nativeHandle()),
			WideOpt(sourceRootPath),
			sourceFilename.c_str(),
			WideOpt(targetFilename),
			static_cast<DWORD>(copyStyle)) != FALSE;
	}

	bool FileQueue::QueueCopySection(const InfFile& inf, const std::wstring* sourceRootPath, const InfFile* listInf, const std::wstring& section, qor::platform::win::CopyStyle copyStyle)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupQueueCopySectionW(
			static_cast<HSPFILEQ>(m_handle.ptr()),
			WideOpt(sourceRootPath),
			static_cast<HINF>(inf.nativeHandle()),
			listInf != nullptr ? static_cast<HINF>(listInf->nativeHandle()) : nullptr,
			section.c_str(),
			static_cast<DWORD>(copyStyle)) != FALSE;
	}

	//File queue delete and rename (slice 3). All mutating - compile-verified only (D151).

	bool FileQueue::QueueDelete(const std::wstring& pathPart1, const std::wstring* pathPart2)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupQueueDeleteW(
			static_cast<HSPFILEQ>(m_handle.ptr()), pathPart1.c_str(), WideOpt(pathPart2)) != FALSE;
	}

	bool FileQueue::QueueDeleteSection(const InfFile& inf, const InfFile* listInf, const std::wstring& section)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupQueueDeleteSectionW(
			static_cast<HSPFILEQ>(m_handle.ptr()),
			static_cast<HINF>(inf.nativeHandle()),
			listInf != nullptr ? static_cast<HINF>(listInf->nativeHandle()) : nullptr,
			section.c_str()) != FALSE;
	}

	bool FileQueue::QueueRename(const std::wstring& sourcePath, const std::wstring* sourceFilename, const std::wstring* targetPath, const std::wstring* targetFilename)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupQueueRenameW(
			static_cast<HSPFILEQ>(m_handle.ptr()),
			sourcePath.c_str(),
			WideOpt(sourceFilename),
			WideOpt(targetPath),
			WideOpt(targetFilename)) != FALSE;
	}

	bool FileQueue::QueueRenameSection(const InfFile& inf, const InfFile* listInf, const std::wstring& section)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupQueueRenameSectionW(
			static_cast<HSPFILEQ>(m_handle.ptr()),
			static_cast<HINF>(inf.nativeHandle()),
			listInf != nullptr ? static_cast<HINF>(listInf->nativeHandle()) : nullptr,
			section.c_str()) != FALSE;
	}

	//File queue commit, scan and callbacks (slice 4). Commit/Scan bridge the FileQueueProgress through the
	//file-local FileProgressThunk (D159 section 1) and take the nullable Window owner (D149). The default-
	//callback Init/Ex/Term path folds into CommitWithDefaultProgress and its alternate-window overload
	//(D159 section 4); SetupDefaultQueueCallbackW is exercised through that path but stays api_layer-only
	//(not re-exposed). All mutating/interactive - compile-verified only (D151).

	bool FileQueue::Commit(const FileQueueProgress& progress, qor::ref_of<qor::platform::win::Window>::type owner)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupCommitFileQueueW(
			OwnerHandle(owner),
			static_cast<HSPFILEQ>(m_handle.ptr()),
			FileProgressThunk,
			const_cast<::PVOID>(static_cast<const void*>(&progress))) != FALSE;
	}

	bool FileQueue::CommitWithDefaultProgress(qor::ref_of<qor::platform::win::Window>::type owner)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::HWND hwndOwner = OwnerHandle(owner);
		::PVOID context = qor::win::api::SetupApi::SetupInitDefaultQueueCallback(hwndOwner);
		if (context == nullptr)
		{
			return false;
		}
		BOOL result = qor::win::api::SetupApi::SetupCommitFileQueueW(
			hwndOwner,
			static_cast<HSPFILEQ>(m_handle.ptr()),
			reinterpret_cast<::PSP_FILE_CALLBACK_W>(&qor::win::api::SetupApi::SetupDefaultQueueCallbackW),
			context);
		qor::win::api::SetupApi::SetupTermDefaultQueueCallback(context);
		return result != FALSE;
	}

	bool FileQueue::CommitWithDefaultProgress(qor::ref_of<qor::platform::win::Window>::type owner, qor::ref_of<qor::platform::win::Window>::type alternateProgressWindow)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		::HWND hwndOwner = OwnerHandle(owner);
		::HWND hwndAlternate = OwnerHandle(alternateProgressWindow);
		::PVOID context = qor::win::api::SetupApi::SetupInitDefaultQueueCallbackEx(hwndOwner, hwndAlternate, 0, 0, nullptr);
		if (context == nullptr)
		{
			return false;
		}
		BOOL result = qor::win::api::SetupApi::SetupCommitFileQueueW(
			hwndOwner,
			static_cast<HSPFILEQ>(m_handle.ptr()),
			reinterpret_cast<::PSP_FILE_CALLBACK_W>(&qor::win::api::SetupApi::SetupDefaultQueueCallbackW),
			context);
		qor::win::api::SetupApi::SetupTermDefaultQueueCallback(context);
		return result != FALSE;
	}

	bool FileQueue::Scan(qor::platform::win::FileQueueScanFlags flags, const FileQueueProgress& progress, qor::ref_of<qor::platform::win::Window>::type owner, unsigned* result)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		DWORD scanResult = 0;
		BOOL scanned = qor::win::api::SetupApi::SetupScanFileQueueW(
			static_cast<HSPFILEQ>(m_handle.ptr()),
			static_cast<DWORD>(flags),
			OwnerHandle(owner),
			FileProgressThunk,
			const_cast<::PVOID>(static_cast<const void*>(&progress)),
			&scanResult);
		if (result != nullptr)
		{
			*result = scanResult;
		}
		return scanned != FALSE;
	}

	bool FileQueue::UninstallNewlyCopiedInfs(unsigned flags)
	{
		if (m_handle.ptr() == nullptr)
		{
			return false;
		}
		return qor::win::api::SetupApi::SetupUninstallNewlyCopiedInfs(
			static_cast<HSPFILEQ>(m_handle.ptr()), static_cast<DWORD>(flags), nullptr) != FALSE;
	}

}}}} //qor::io::win::devices