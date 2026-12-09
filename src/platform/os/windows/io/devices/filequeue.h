// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/io/devices/filequeue.md

#ifndef QOR_PP_H_OS_WINDOWS_IO_DEVICES_FILEQUEUE
#define QOR_PP_H_OS_WINDOWS_IO_DEVICES_FILEQUEUE

#include <string>

#include "src/qor/memory/reference/reference.h"
#include "src/platform/os/windows/common/handles/handle.h"
#include "src/platform/os/windows/common/structures.h"
#include "inffile.h"
#include "types.h"

namespace qor { namespace io { namespace win { namespace devices {

	//FileQueue: move-only RAII over the native HSPFILEQ held as PrimitiveHandle. The full design Â§4.5
	//surface declared here; the family bodies land in the FileQueueFamilies slices. Owner-window parameters
	//are nullable ref_of<Window>::type (D149); the INF borrows are const InfFile& (phase 3); the queue
	//flags and the sub-queue op stay plain unsigned (D159 section 2); the file callback is bridged to
	//PSP_FILE_CALLBACK_W by the file-local thunk in filequeue.cpp (D159 section 1). No system or
	//winqor_api* include.
	class qor_pp_module_interface(QOR_WINDOWSDEVICES) FileQueue
	{
	public:

		FileQueue();
		FileQueue(void* h);

		FileQueue(const FileQueue&) = delete;
		FileQueue& operator=(const FileQueue&) = delete;

		FileQueue(FileQueue&& src) noexcept;
		FileQueue& operator=(FileQueue&& src) noexcept;

		~FileQueue();

		void* Detach();

		operator bool() const;
		bool IsNull() const;

		void* ptr() const
		{
			return m_handle.ptr();
		}

		void** pptr()
		{
			return m_handle.pptr();
		}

		//Native handle accessor for cross-file .cpp use
		void* nativeHandle() const;

		//File queue lifecycle (slice 1). SetAlternatePlatform is compile-verified only (D159 section 5);
		//GetCount is D151-legal (live-tested on a fresh queue); GetFlags/SetFlags are compile-verified.
		bool SetAlternatePlatform(const qor::platform::win::AlternatePlatformInfo& alternatePlatformInfo, const std::wstring* catalogFile = nullptr);
		unsigned GetCount(unsigned subQueueOp);
		unsigned GetFlags();
		bool SetFlags(unsigned mask, unsigned flags);

		//File queue copy (slice 2). All mutating - compile-verified only (D151). QueueCopyIndirect assembles
		//SP_FILE_COPY_PARAMS_W from the FileCopyParams mirror (D159 section 3); LayoutInf resolves from the
		//optional InfFile borrow through the phase-3 native-handle accessor.
		bool QueueCopy(const std::wstring* sourceRootPath, const std::wstring* sourcePath, const std::wstring& sourceFilename, const std::wstring* sourceDescription, const std::wstring* sourceTagfile, const std::wstring& targetDirectory, const std::wstring* targetFilename, qor::platform::win::CopyStyle copyStyle);
		bool QueueCopyIndirect(const qor::platform::win::FileCopyParams& copyParams, const InfFile* layoutInf = nullptr);
		bool QueueDefaultCopy(const InfFile& inf, const std::wstring* sourceRootPath, const std::wstring& sourceFilename, const std::wstring* targetFilename, qor::platform::win::CopyStyle copyStyle);
		bool QueueCopySection(const InfFile& inf, const std::wstring* sourceRootPath, const InfFile* listInf, const std::wstring& section, qor::platform::win::CopyStyle copyStyle);

		//File queue delete and rename (slice 3). All mutating - compile-verified only (D151).
		bool QueueDelete(const std::wstring& pathPart1, const std::wstring* pathPart2 = nullptr);
		bool QueueDeleteSection(const InfFile& inf, const InfFile* listInf, const std::wstring& section);
		bool QueueRename(const std::wstring& sourcePath, const std::wstring* sourceFilename, const std::wstring* targetPath, const std::wstring* targetFilename);
		bool QueueRenameSection(const InfFile& inf, const InfFile* listInf, const std::wstring& section);

		//File queue commit, scan and callbacks (slice 4). Commit/Scan/CommitWithDefaultProgress take the
		//nullable Window owner (D149) and bridge the FileQueueProgress through the file-local thunk
		//(D159 section 1); the default-callback Init/Ex/Term path folds into CommitWithDefaultProgress and
		//its alternate-window overload (D159 section 4). All mutating/interactive - compile-verified only.
		bool Commit(const FileQueueProgress& progress, qor::ref_of<qor::platform::win::Window>::type owner = {});
		bool CommitWithDefaultProgress(qor::ref_of<qor::platform::win::Window>::type owner = {});
		bool CommitWithDefaultProgress(qor::ref_of<qor::platform::win::Window>::type owner, qor::ref_of<qor::platform::win::Window>::type alternateProgressWindow);
		bool Scan(qor::platform::win::FileQueueScanFlags flags, const FileQueueProgress& progress, qor::ref_of<qor::platform::win::Window>::type owner = {}, unsigned* result = nullptr);

		//Queue-scoped uninstall (slice 4, :344). Mutating - compile-verified only (D151).
		bool UninstallNewlyCopiedInfs(unsigned flags);

	private:

		qor::platform::win::PrimitiveHandle m_handle;
	};

}}}} //qor::io::win::devices

#endif //QOR_PP_H_OS_WINDOWS_IO_DEVICES_FILEQUEUE