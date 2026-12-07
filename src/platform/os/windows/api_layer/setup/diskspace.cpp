// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/diskspace.md

//Disk space list entry points of setupapi.dll.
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

    //SetupCreateDiskSpaceListA/W creates a new disk space list and returns its handle; the handle is NULL on
    //failure, so the CheckNonZero contract applies. A/W variants are separate exports; both are wrapped. The
    //reserved parameters and the SPDSL_* flags are passed through verbatim.
    ::HDSKSPC SetupApi::SetupCreateDiskSpaceListA( ::PVOID Reserved1, DWORD Reserved2, UINT Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCreateDiskSpaceListA );
        CheckReturn< ::HDSKSPC, CheckNonZero< ::HDSKSPC > >::TType qResult = Library::Call< ::HDSKSPC, ::PVOID, DWORD, UINT >(pFunc, Reserved1, Reserved2, Flags);
        return qResult;
    }

    ::HDSKSPC SetupApi::SetupCreateDiskSpaceListW( ::PVOID Reserved1, DWORD Reserved2, UINT Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCreateDiskSpaceListW );
        CheckReturn< ::HDSKSPC, CheckNonZero< ::HDSKSPC > >::TType qResult = Library::Call< ::HDSKSPC, ::PVOID, DWORD, UINT >(pFunc, Reserved1, Reserved2, Flags);
        return qResult;
    }

    //SetupDuplicateDiskSpaceListA/W duplicates a disk space list and returns the new handle, or NULL on
    //failure, so the CheckNonZero contract applies. A/W variants are separate exports; both are wrapped.
    //The source handle is caller-held and the reserved parameters are passed through verbatim.
    ::HDSKSPC SetupApi::SetupDuplicateDiskSpaceListA( ::HDSKSPC DiskSpace, ::PVOID Reserved1, DWORD Reserved2, UINT Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDuplicateDiskSpaceListA );
        CheckReturn< ::HDSKSPC, CheckNonZero< ::HDSKSPC > >::TType qResult = Library::Call< ::HDSKSPC, ::HDSKSPC, ::PVOID, DWORD, UINT >(pFunc, DiskSpace, Reserved1, Reserved2, Flags);
        return qResult;
    }

    ::HDSKSPC SetupApi::SetupDuplicateDiskSpaceListW( ::HDSKSPC DiskSpace, ::PVOID Reserved1, DWORD Reserved2, UINT Flags )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDuplicateDiskSpaceListW );
        CheckReturn< ::HDSKSPC, CheckNonZero< ::HDSKSPC > >::TType qResult = Library::Call< ::HDSKSPC, ::HDSKSPC, ::PVOID, DWORD, UINT >(pFunc, DiskSpace, Reserved1, Reserved2, Flags);
        return qResult;
    }

    //SetupDestroyDiskSpaceList destroys a disk space list and releases its handle. Returns BOOL, checked
    //with BoolCheck. The handle is caller-held and passed through verbatim.
    BOOL SetupApi::SetupDestroyDiskSpaceList( ::HDSKSPC DiskSpace )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupDestroyDiskSpaceList );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC >(pFunc, DiskSpace);
        return bResult;
    }

    //SetupQueryDrivesInDiskSpaceListA/W queries the drives referenced by a disk space list into the
    //caller-allocated two-pass ReturnBuffer. A/W variants are separate exports; both are wrapped.
    //Returns BOOL, checked with BoolCheck. RequiredSize is optional.
    BOOL SetupApi::SetupQueryDrivesInDiskSpaceListA( ::HDSKSPC DiskSpace, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryDrivesInDiskSpaceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, PSTR, DWORD, PDWORD >(pFunc, DiskSpace, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    BOOL SetupApi::SetupQueryDrivesInDiskSpaceListW( ::HDSKSPC DiskSpace, PWSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQueryDrivesInDiskSpaceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, PWSTR, DWORD, PDWORD >(pFunc, DiskSpace, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupQuerySpaceRequiredOnDriveA/W queries the space a disk space list requires on a drive.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck. The
    //reserved parameters are passed through verbatim.
    BOOL SetupApi::SetupQuerySpaceRequiredOnDriveA( ::HDSKSPC DiskSpace, PCSTR DriveSpec, LONGLONG* SpaceRequired, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQuerySpaceRequiredOnDriveA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, PCSTR, LONGLONG*, ::PVOID, UINT >(pFunc, DiskSpace, DriveSpec, SpaceRequired, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupQuerySpaceRequiredOnDriveW( ::HDSKSPC DiskSpace, PCWSTR DriveSpec, LONGLONG* SpaceRequired, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupQuerySpaceRequiredOnDriveW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, PCWSTR, LONGLONG*, ::PVOID, UINT >(pFunc, DiskSpace, DriveSpec, SpaceRequired, Reserved1, Reserved2);
        return bResult;
    }

    //SetupAdjustDiskSpaceListA/W adjusts the space a disk space list requires on a drive root by a signed
    //amount. A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //The reserved parameters are passed through verbatim.
    BOOL SetupApi::SetupAdjustDiskSpaceListA( ::HDSKSPC DiskSpace, LPCSTR DriveRoot, LONGLONG Amount, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAdjustDiskSpaceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, LPCSTR, LONGLONG, ::PVOID, UINT >(pFunc, DiskSpace, DriveRoot, Amount, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupAdjustDiskSpaceListW( ::HDSKSPC DiskSpace, LPCWSTR DriveRoot, LONGLONG Amount, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAdjustDiskSpaceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, LPCWSTR, LONGLONG, ::PVOID, UINT >(pFunc, DiskSpace, DriveRoot, Amount, Reserved1, Reserved2);
        return bResult;
    }

    //SetupAddToDiskSpaceListA/W adds a single file operation to a disk space list. A/W variants are separate
    //exports; both are wrapped. Returns BOOL, checked with BoolCheck. The reserved parameters are passed
    //through verbatim.
    BOOL SetupApi::SetupAddToDiskSpaceListA( ::HDSKSPC DiskSpace, PCSTR TargetFilespec, LONGLONG FileSize, UINT Operation, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAddToDiskSpaceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, PCSTR, LONGLONG, UINT, ::PVOID, UINT >(pFunc, DiskSpace, TargetFilespec, FileSize, Operation, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupAddToDiskSpaceListW( ::HDSKSPC DiskSpace, PCWSTR TargetFilespec, LONGLONG FileSize, UINT Operation, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAddToDiskSpaceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, PCWSTR, LONGLONG, UINT, ::PVOID, UINT >(pFunc, DiskSpace, TargetFilespec, FileSize, Operation, Reserved1, Reserved2);
        return bResult;
    }

    //SetupAddSectionToDiskSpaceListA/W adds the files of an INF section to a disk space list. A/W variants
    //are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck. ListInfHandle is optional
    //and the reserved parameters are passed through verbatim.
    BOOL SetupApi::SetupAddSectionToDiskSpaceListA( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR SectionName, UINT Operation, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAddSectionToDiskSpaceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, ::HINF, ::HINF, PCSTR, UINT, ::PVOID, UINT >(pFunc, DiskSpace, InfHandle, ListInfHandle, SectionName, Operation, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupAddSectionToDiskSpaceListW( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR SectionName, UINT Operation, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAddSectionToDiskSpaceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, ::HINF, ::HINF, PCWSTR, UINT, ::PVOID, UINT >(pFunc, DiskSpace, InfHandle, ListInfHandle, SectionName, Operation, Reserved1, Reserved2);
        return bResult;
    }

    //SetupAddInstallSectionToDiskSpaceListA/W adds the files of an INF install section to a disk space list.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //LayoutInfHandle is optional and the reserved parameters are passed through verbatim.
    BOOL SetupApi::SetupAddInstallSectionToDiskSpaceListA( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF LayoutInfHandle, PCSTR SectionName, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAddInstallSectionToDiskSpaceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, ::HINF, ::HINF, PCSTR, ::PVOID, UINT >(pFunc, DiskSpace, InfHandle, LayoutInfHandle, SectionName, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupAddInstallSectionToDiskSpaceListW( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF LayoutInfHandle, PCWSTR SectionName, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupAddInstallSectionToDiskSpaceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, ::HINF, ::HINF, PCWSTR, ::PVOID, UINT >(pFunc, DiskSpace, InfHandle, LayoutInfHandle, SectionName, Reserved1, Reserved2);
        return bResult;
    }

    //SetupRemoveFromDiskSpaceListA/W removes a single file operation from a disk space list. A/W variants are
    //separate exports; both are wrapped. Returns BOOL, checked with BoolCheck. The reserved parameters are
    //passed through verbatim.
    BOOL SetupApi::SetupRemoveFromDiskSpaceListA( ::HDSKSPC DiskSpace, PCSTR TargetFilespec, UINT Operation, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveFromDiskSpaceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, PCSTR, UINT, ::PVOID, UINT >(pFunc, DiskSpace, TargetFilespec, Operation, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupRemoveFromDiskSpaceListW( ::HDSKSPC DiskSpace, PCWSTR TargetFilespec, UINT Operation, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveFromDiskSpaceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, PCWSTR, UINT, ::PVOID, UINT >(pFunc, DiskSpace, TargetFilespec, Operation, Reserved1, Reserved2);
        return bResult;
    }

    //SetupRemoveSectionFromDiskSpaceListA/W removes the files of an INF section from a disk space list.
    //A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //ListInfHandle is optional and the reserved parameters are passed through verbatim.
    BOOL SetupApi::SetupRemoveSectionFromDiskSpaceListA( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF ListInfHandle, PCSTR SectionName, UINT Operation, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveSectionFromDiskSpaceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, ::HINF, ::HINF, PCSTR, UINT, ::PVOID, UINT >(pFunc, DiskSpace, InfHandle, ListInfHandle, SectionName, Operation, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupRemoveSectionFromDiskSpaceListW( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF ListInfHandle, PCWSTR SectionName, UINT Operation, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveSectionFromDiskSpaceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, ::HINF, ::HINF, PCWSTR, UINT, ::PVOID, UINT >(pFunc, DiskSpace, InfHandle, ListInfHandle, SectionName, Operation, Reserved1, Reserved2);
        return bResult;
    }

    //SetupRemoveInstallSectionFromDiskSpaceListA/W removes the files of an INF install section from a disk
    //space list. A/W variants are separate exports; both are wrapped. Returns BOOL, checked with BoolCheck.
    //LayoutInfHandle is optional and the reserved parameters are passed through verbatim.
    BOOL SetupApi::SetupRemoveInstallSectionFromDiskSpaceListA( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF LayoutInfHandle, PCSTR SectionName, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveInstallSectionFromDiskSpaceListA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, ::HINF, ::HINF, PCSTR, ::PVOID, UINT >(pFunc, DiskSpace, InfHandle, LayoutInfHandle, SectionName, Reserved1, Reserved2);
        return bResult;
    }

    BOOL SetupApi::SetupRemoveInstallSectionFromDiskSpaceListW( ::HDSKSPC DiskSpace, ::HINF InfHandle, ::HINF LayoutInfHandle, PCWSTR SectionName, ::PVOID Reserved1, UINT Reserved2 )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupRemoveInstallSectionFromDiskSpaceListW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, ::HDSKSPC, ::HINF, ::HINF, PCWSTR, ::PVOID, UINT >(pFunc, DiskSpace, InfHandle, LayoutInfHandle, SectionName, Reserved1, Reserved2);
        return bResult;
    }

}}} //qor::win::api