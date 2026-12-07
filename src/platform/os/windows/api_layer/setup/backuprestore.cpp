// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/backuprestore.md

//Backup information and non-interactive mode entry points of setupapi.dll.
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

    //SetupGetBackupInformationA/W retrieves the backup information for a file queue. A/W variants are
    //separate exports; both are wrapped. Returns BOOL, checked with BoolCheck. QueueHandle is caller-held
    //and BackupParams is caller-allocated with cbSize set per the SDK contract; both pass through verbatim.
    BOOL SetupApi::SetupGetBackupInformationA( ::HSPFILEQ QueueHandle, ::PSP_BACKUP_QUEUE_PARAMS_A BackupParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetBackupInformationA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::PSP_BACKUP_QUEUE_PARAMS_A >(pFunc, QueueHandle, BackupParams);
        return bResult;
    }

    BOOL SetupApi::SetupGetBackupInformationW( ::HSPFILEQ QueueHandle, ::PSP_BACKUP_QUEUE_PARAMS_W BackupParams )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetBackupInformationW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, ::PSP_BACKUP_QUEUE_PARAMS_W >(pFunc, QueueHandle, BackupParams);
        return bResult;
    }

    //SetupPrepareQueueForRestoreA/W prepares a file queue for a restore operation. A/W variants are separate
    //exports; both are wrapped. Returns BOOL, checked with BoolCheck. QueueHandle is caller-held and the
    //backup path and restore flags are passed through verbatim.
    BOOL SetupApi::SetupPrepareQueueForRestoreA( ::HSPFILEQ QueueHandle, PCSTR BackupPath, DWORD RestoreFlags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupPrepareQueueForRestoreA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCSTR, DWORD >(pFunc, QueueHandle, BackupPath, RestoreFlags);
        return bResult;
    }

    BOOL SetupApi::SetupPrepareQueueForRestoreW( ::HSPFILEQ QueueHandle, PCWSTR BackupPath, DWORD RestoreFlags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupPrepareQueueForRestoreW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HSPFILEQ, PCWSTR, DWORD >(pFunc, QueueHandle, BackupPath, RestoreFlags);
        return bResult;
    }

    //SetupSetNonInteractiveMode forces setupapi into or out of non-interactive mode. Returns BOOL, checked
    //with BoolCheck. The flag is passed through verbatim.
    BOOL SetupApi::SetupSetNonInteractiveMode( BOOL NonInteractiveFlag )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupSetNonInteractiveMode );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, BOOL >(pFunc, NonInteractiveFlag);
        return bResult;
    }

    //SetupGetNonInteractiveMode reports whether setupapi is in non-interactive mode. The export takes no
    //arguments. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetNonInteractiveMode( VOID )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetNonInteractiveMode );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL >(pFunc);
        return bResult;
    }

}}} //qor::win::api