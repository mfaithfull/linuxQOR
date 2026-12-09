// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"
#include "src/qor/tdd/tdd.h"
#include "src/platform/os/windows/io/devices/filequeue.h"
#include "src/platform/os/windows/api_layer/setup/setup.h"

using namespace qor::io::win::devices;

//Slice 1: file queue lifecycle (D151 allow-list: open/close/get-count). The constructor opens via
//SetupOpenFileQueue and the destructor closes via SetupCloseFileQueue; a fresh queue counts zero.

qor_pp_test_case(fileQueueOpensAndClosesCleanly)
{
	FileQueue queue;
	qor_pp_assert_that(static_cast<bool>(queue)).isTrue();
	qor_pp_assert_that(queue.IsNull()).isFalse();
	//The destructor closes the queue; an open/close cycle without error is the assertion.
}

qor_pp_test_case(fileQueueFreshCountIsZero)
{
	FileQueue queue;
	qor_pp_assert_that(static_cast<bool>(queue)).isTrue();
	unsigned count = queue.GetCount(0);
	qor_pp_assert_that(count == 0).isTrue();
}

//Compile-verification pass (D151): the mutating members are referenced from the build and never executed.

qor_pp_test_case(fileQueueMutatingMembersCompileVerification)
{
	using OwnerRef = qor::ref_of<qor::platform::win::Window>::type;

	auto setAlternatePlatform = &FileQueue::SetAlternatePlatform;
	auto getFlags = &FileQueue::GetFlags;
	auto setFlags = &FileQueue::SetFlags;
	auto queueCopy = &FileQueue::QueueCopy;
	auto queueCopyIndirect = &FileQueue::QueueCopyIndirect;
	auto queueDefaultCopy = &FileQueue::QueueDefaultCopy;
	auto queueCopySection = &FileQueue::QueueCopySection;
	auto queueDelete = &FileQueue::QueueDelete;
	auto queueDeleteSection = &FileQueue::QueueDeleteSection;
	auto queueRename = &FileQueue::QueueRename;
	auto queueRenameSection = &FileQueue::QueueRenameSection;
	auto commit = &FileQueue::Commit;
	auto scan = &FileQueue::Scan;
	auto commitWithDefaultProgress = static_cast<bool (FileQueue::*)(OwnerRef)>(&FileQueue::CommitWithDefaultProgress);
	auto commitWithDefaultProgressEx = static_cast<bool (FileQueue::*)(OwnerRef, OwnerRef)>(&FileQueue::CommitWithDefaultProgress);
	auto uninstallNewlyCopiedInfs = &FileQueue::UninstallNewlyCopiedInfs;

	(void)setAlternatePlatform;
	(void)getFlags;
	(void)setFlags;
	(void)queueCopy;
	(void)queueCopyIndirect;
	(void)queueDefaultCopy;
	(void)queueCopySection;
	(void)queueDelete;
	(void)queueDeleteSection;
	(void)queueRename;
	(void)queueRenameSection;
	(void)commit;
	(void)scan;
	(void)commitWithDefaultProgress;
	(void)commitWithDefaultProgressEx;
	(void)uninstallNewlyCopiedInfs;

	FileQueue queue;
	qor_pp_assert_that(static_cast<bool>(queue)).isTrue();
}