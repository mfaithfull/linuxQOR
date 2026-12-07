// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/filequeue.md

//File queue lifecycle, operation and default callback entry points of setupapi.dll.
//See setup.h for the scope of this library and purpose.md for the audit trail.

#include "src/configuration/configuration.h"
#include "src/qor/module/module.h"
#include "src/qor/flyers/interception/functioncontext.h"
#include "src/qor/flyers/error/error.h"
#include "../kernel/errorhandler.h"

//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "setup.h" //setup.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api {

    //SetupOpenFileQueue opens a new file queue and returns its handle; the handle is NULL on failure,
    //so the CheckNonZero contract applies. The export takes no arguments.
    ::HSPFILEQ SetupApi::SetupOpenFileQueue( VOID )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupOpenFileQueue );
        CheckReturn< ::HSPFILEQ, CheckNonZero< ::HSPFILEQ > >::TType qResult = Library::Call< ::HSPFILEQ >(pFunc);
        return qResult;
    }

    //SetupCloseFileQueue closes the handle returned by SetupOpenFileQueue. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupCloseFileQueue( ::HSPFILEQ QueueHandle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCloseFileQueue );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ >(pFunc, QueueHandle);
        return bResult;
    }

    //SetupSetFileQueueAlternatePlatform sets the alternate platform information for a file queue.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //AlternatePlatformInfo and AlternateDefaultCatalogFile are optional and passed through verbatim.
    BOOL SetupApi::SetupSetFileQueueAlternatePlatformA( ::HSPFILEQ QueueHandle, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PCSTR AlternateDefaultCatalogFile )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetFileQueueAlternatePlatformA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::PSP_ALTPLATFORM_INFO, PCSTR >(pFunc, QueueHandle, AlternatePlatformInfo, AlternateDefaultCatalogFile);
        return bResult;
    }

    BOOL SetupApi::SetupSetFileQueueAlternatePlatformW( ::HSPFILEQ QueueHandle, ::PSP_ALTPLATFORM_INFO AlternatePlatformInfo, PCWSTR AlternateDefaultCatalogFile )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetFileQueueAlternatePlatformW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::PSP_ALTPLATFORM_INFO, PCWSTR >(pFunc, QueueHandle, AlternatePlatformInfo, AlternateDefaultCatalogFile);
        return bResult;
    }

    //SetupSetPlatformPathOverride sets the platform path override used by subsequent file queue operations.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //Override is optional and passed through verbatim.
    BOOL SetupApi::SetupSetPlatformPathOverrideA( PCSTR Override )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetPlatformPathOverrideA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR >(pFunc, Override);
        return bResult;
    }

    BOOL SetupApi::SetupSetPlatformPathOverrideW( PCWSTR Override )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetPlatformPathOverrideW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR >(pFunc, Override);
        return bResult;
    }

    //SetupGetFileQueueCount retrieves the number of operations of the given sub-queue file operation type
    //in a file queue. NumOperations is caller-allocated. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetFileQueueCount( ::HSPFILEQ FileQueue, UINT SubQueueFileOp, PUINT NumOperations )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetFileQueueCount );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, UINT, PUINT >(pFunc, FileQueue, SubQueueFileOp, NumOperations);
        return bResult;
    }

    //SetupGetFileQueueFlags retrieves the flags currently set for a file queue. Flags is caller-allocated.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetFileQueueFlags( ::HSPFILEQ FileQueue, PDWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetFileQueueFlags );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PDWORD >(pFunc, FileQueue, Flags);
        return bResult;
    }

    //SetupSetFileQueueFlags sets the flags for a file queue: FlagMask selects which flags to change and
    //Flags the new values. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupSetFileQueueFlags( ::HSPFILEQ FileQueue, DWORD FlagMask, DWORD Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetFileQueueFlags );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, DWORD, DWORD >(pFunc, FileQueue, FlagMask, Flags);
        return bResult;
    }

    //SetupQueueCopy queues a copy operation in a file queue. A/W variants are separate exports; both are wrapped.
    //Returns BOOL, checked with BoolCheck. The optional path parts and the target filename are passed through verbatim.
    BOOL SetupApi::SetupQueueCopyA( ::HSPFILEQ QueueHandle, PCSTR SourceRootPath, PCSTR SourcePath, PCSTR SourceFilename, PCSTR SourceDescription, PCSTR SourceTagfile, PCSTR TargetDirectory, PCSTR TargetFilename, DWORD CopyStyle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueCopyA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCSTR, PCSTR, PCSTR, PCSTR, PCSTR, PCSTR, PCSTR, DWORD >(pFunc, QueueHandle, SourceRootPath, SourcePath, SourceFilename, SourceDescription, SourceTagfile, TargetDirectory, TargetFilename, CopyStyle);
        return bResult;
    }

    BOOL SetupApi::SetupQueueCopyW( ::HSPFILEQ QueueHandle, PCWSTR SourceRootPath, PCWSTR SourcePath, PCWSTR SourceFilename, PCWSTR SourceDescription, PCWSTR SourceTagfile, PCWSTR TargetDirectory, PCWSTR TargetFilename, DWORD CopyStyle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueCopyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCWSTR, PCWSTR, PCWSTR, PCWSTR, PCWSTR, PCWSTR, PCWSTR, DWORD >(pFunc, QueueHandle, SourceRootPath, SourcePath, SourceFilename, SourceDescription, SourceTagfile, TargetDirectory, TargetFilename, CopyStyle);
        return bResult;
    }

    //SetupQueueCopyIndirect queues a copy operation described by a caller-allocated PSP_FILE_COPY_PARAMS structure.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupQueueCopyIndirectA( ::PSP_FILE_COPY_PARAMS_A CopyParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueCopyIndirectA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_FILE_COPY_PARAMS_A >(pFunc, CopyParams);
        return bResult;
    }

    BOOL SetupApi::SetupQueueCopyIndirectW( ::PSP_FILE_COPY_PARAMS_W CopyParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueCopyIndirectW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::PSP_FILE_COPY_PARAMS_W >(pFunc, CopyParams);
        return bResult;
    }

    //SetupQueueDefaultCopy queues a copy operation whose source location is resolved from the INF file's
    //SourceDisksNames and SourceDisksFiles sections. A/W variants are separate exports; both are wrapped.
    //Returns BOOL, checked with BoolCheck. SourceRootPath and TargetFilename are optional.
    BOOL SetupApi::SetupQueueDefaultCopyA( ::HSPFILEQ QueueHandle, ::HINF InfHandle, PCSTR SourceRootPath, PCSTR SourceFilename, PCSTR TargetFilename, DWORD CopyStyle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueDefaultCopyA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::HINF, PCSTR, PCSTR, PCSTR, DWORD >(pFunc, QueueHandle, InfHandle, SourceRootPath, SourceFilename, TargetFilename, CopyStyle);
        return bResult;
    }

    BOOL SetupApi::SetupQueueDefaultCopyW( ::HSPFILEQ QueueHandle, ::HINF InfHandle, PCWSTR SourceRootPath, PCWSTR SourceFilename, PCWSTR TargetFilename, DWORD CopyStyle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueDefaultCopyW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::HINF, PCWSTR, PCWSTR, PCWSTR, DWORD >(pFunc, QueueHandle, InfHandle, SourceRootPath, SourceFilename, TargetFilename, CopyStyle);
        return bResult;
    }

    //SetupQueueCopySection queues copy operations for every file listed in an INF section.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //SourceRootPath and ListInfHandle are optional and passed through verbatim.
    BOOL SetupApi::SetupQueueCopySectionA( ::HSPFILEQ QueueHandle, PCSTR SourceRootPath, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR Section, DWORD CopyStyle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueCopySectionA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCSTR, ::HINF, ::HINF, PCSTR, DWORD >(pFunc, QueueHandle, SourceRootPath, InfHandle, ListInfHandle, Section, CopyStyle);
        return bResult;
    }

    BOOL SetupApi::SetupQueueCopySectionW( ::HSPFILEQ QueueHandle, PCWSTR SourceRootPath, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR Section, DWORD CopyStyle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueCopySectionW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCWSTR, ::HINF, ::HINF, PCWSTR, DWORD >(pFunc, QueueHandle, SourceRootPath, InfHandle, ListInfHandle, Section, CopyStyle);
        return bResult;
    }

    //SetupQueueDelete removes every operation in a file queue whose source or target path matches
    //PathPart1/PathPart2. A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //PathPart2 is optional and passed through verbatim.
    BOOL SetupApi::SetupQueueDeleteA( ::HSPFILEQ QueueHandle, PCSTR PathPart1, PCSTR PathPart2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueDeleteA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCSTR, PCSTR >(pFunc, QueueHandle, PathPart1, PathPart2);
        return bResult;
    }

    BOOL SetupApi::SetupQueueDeleteW( ::HSPFILEQ QueueHandle, PCWSTR PathPart1, PCWSTR PathPart2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueDeleteW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCWSTR, PCWSTR >(pFunc, QueueHandle, PathPart1, PathPart2);
        return bResult;
    }

    //SetupQueueDeleteSection removes every operation in a file queue whose source or target path is listed
    //in an INF section. A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //ListInfHandle is optional and passed through verbatim.
    BOOL SetupApi::SetupQueueDeleteSectionA( ::HSPFILEQ QueueHandle, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR Section )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueDeleteSectionA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::HINF, ::HINF, PCSTR >(pFunc, QueueHandle, InfHandle, ListInfHandle, Section);
        return bResult;
    }

    BOOL SetupApi::SetupQueueDeleteSectionW( ::HSPFILEQ QueueHandle, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR Section )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueDeleteSectionW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::HINF, ::HINF, PCWSTR >(pFunc, QueueHandle, InfHandle, ListInfHandle, Section);
        return bResult;
    }

    //SetupQueueRename renames every operation in a file queue whose source path and filename match.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //SourceFilename and TargetPath are optional and passed through verbatim.
    BOOL SetupApi::SetupQueueRenameA( ::HSPFILEQ QueueHandle, PCSTR SourcePath, PCSTR SourceFilename, PCSTR TargetPath, PCSTR TargetFilename )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueRenameA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCSTR, PCSTR, PCSTR, PCSTR >(pFunc, QueueHandle, SourcePath, SourceFilename, TargetPath, TargetFilename);
        return bResult;
    }

    BOOL SetupApi::SetupQueueRenameW( ::HSPFILEQ QueueHandle, PCWSTR SourcePath, PCWSTR SourceFilename, PCWSTR TargetPath, PCWSTR TargetFilename )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueRenameW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCWSTR, PCWSTR, PCWSTR, PCWSTR >(pFunc, QueueHandle, SourcePath, SourceFilename, TargetPath, TargetFilename);
        return bResult;
    }

    //SetupQueueRenameSection renames every operation in a file queue whose source or target path is listed
    //in an INF section. A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //ListInfHandle is optional and passed through verbatim.
    BOOL SetupApi::SetupQueueRenameSectionA( ::HSPFILEQ QueueHandle, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR Section )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueRenameSectionA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::HINF, ::HINF, PCSTR >(pFunc, QueueHandle, InfHandle, ListInfHandle, Section);
        return bResult;
    }

    BOOL SetupApi::SetupQueueRenameSectionW( ::HSPFILEQ QueueHandle, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR Section )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueueRenameSectionW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::HINF, ::HINF, PCWSTR >(pFunc, QueueHandle, InfHandle, ListInfHandle, Section);
        return bResult;
    }

    //SetupCommitFileQueue commits the operations in a file queue, reporting progress through MsgHandler.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //Owner, MsgHandler and Context are optional/caller-held and passed through verbatim.
    BOOL SetupApi::SetupCommitFileQueueA( ::HWND Owner, ::HSPFILEQ QueueHandle, ::PSP_FILE_CALLBACK_A MsgHandler, ::PVOID Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCommitFileQueueA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, ::HSPFILEQ, ::PSP_FILE_CALLBACK_A, ::PVOID >(pFunc, Owner, QueueHandle, MsgHandler, Context);
        return bResult;
    }

    BOOL SetupApi::SetupCommitFileQueueW( ::HWND Owner, ::HSPFILEQ QueueHandle, ::PSP_FILE_CALLBACK_W MsgHandler, ::PVOID Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCommitFileQueueW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HWND, ::HSPFILEQ, ::PSP_FILE_CALLBACK_W, ::PVOID >(pFunc, Owner, QueueHandle, MsgHandler, Context);
        return bResult;
    }

    //SetupScanFileQueue scans the operations in a file queue for presence and validity, reporting through
    //CallbackRoutine and writing the scan result to Result. A/W variants are separate exports; both are wrapped.
    //Returns BOOL, checked with BoolCheck. Window, CallbackRoutine and CallbackContext are optional.
    BOOL SetupApi::SetupScanFileQueueA( ::HSPFILEQ FileQueue, DWORD Flags, ::HWND Window, ::PSP_FILE_CALLBACK_A CallbackRoutine, ::PVOID CallbackContext, PDWORD Result )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupScanFileQueueA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, DWORD, ::HWND, ::PSP_FILE_CALLBACK_A, ::PVOID, PDWORD >(pFunc, FileQueue, Flags, Window, CallbackRoutine, CallbackContext, Result);
        return bResult;
    }

    BOOL SetupApi::SetupScanFileQueueW( ::HSPFILEQ FileQueue, DWORD Flags, ::HWND Window, ::PSP_FILE_CALLBACK_W CallbackRoutine, ::PVOID CallbackContext, PDWORD Result )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupScanFileQueueW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, DWORD, ::HWND, ::PSP_FILE_CALLBACK_W, ::PVOID, PDWORD >(pFunc, FileQueue, Flags, Window, CallbackRoutine, CallbackContext, Result);
        return bResult;
    }

    //SetupInitDefaultQueueCallback initialises a default queue callback and returns its context, or NULL
    //on failure, so the CheckNonZero contract applies. OwnerWindow is optional and passed through verbatim.
    ::PVOID SetupApi::SetupInitDefaultQueueCallback( ::HWND OwnerWindow )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInitDefaultQueueCallback );
        CheckReturn< ::PVOID, CheckNonZero< ::PVOID > >::TType pResult = Library::Call< ::PVOID, ::HWND >(pFunc, OwnerWindow);
        return pResult;
    }

    //SetupInitDefaultQueueCallbackEx initialises a default queue callback with progress window and message
    //customisation and returns its context, or NULL on failure, so the CheckNonZero contract applies.
    //The reserved parameters are passed through verbatim.
    ::PVOID SetupApi::SetupInitDefaultQueueCallbackEx( ::HWND OwnerWindow, ::HWND AlternateProgressWindow, UINT ProgressMessage, DWORD Reserved1, ::PVOID Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupInitDefaultQueueCallbackEx );
        CheckReturn< ::PVOID, CheckNonZero< ::PVOID > >::TType pResult = Library::Call< ::PVOID, ::HWND, ::HWND, UINT, DWORD, ::PVOID >(pFunc, OwnerWindow, AlternateProgressWindow, ProgressMessage, Reserved1, Reserved2);
        return pResult;
    }

    //SetupTermDefaultQueueCallback terminates the default queue callback identified by Context. The export
    //returns VOID, so there is no value to check and Library::voidCall is used rather than Library::Call.
    VOID SetupApi::SetupTermDefaultQueueCallback( ::PVOID Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupTermDefaultQueueCallback );
        Library::voidCall< ::PVOID >(pFunc, Context);
    }

    //SetupDefaultQueueCallback is the default queue callback routine: it processes one file operation
    //notification. A/W variants are separate exports; both are wrapped. The return is a FILEOP_* data value
    //(FILEOP_ABORT/DOIT/SKIP/RETRY/NEWPATH), zero is legitimate and there is no failure sentinel, so the
    //raw Library::Call pass-through is used with no CheckReturn.
    UINT SetupApi::SetupDefaultQueueCallbackA( ::PVOID Context, UINT Notification, UINT_PTR Param1, UINT_PTR Param2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDefaultQueueCallbackA );
        return Library::Call< UINT, ::PVOID, UINT, UINT_PTR, UINT_PTR >(pFunc, Context, Notification, Param1, Param2);
    }

    UINT SetupApi::SetupDefaultQueueCallbackW( ::PVOID Context, UINT Notification, UINT_PTR Param1, UINT_PTR Param2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDefaultQueueCallbackW );
        return Library::Call< UINT, ::PVOID, UINT, UINT_PTR, UINT_PTR >(pFunc, Context, Notification, Param1, Param2);
    }

}}} //qor::win::api