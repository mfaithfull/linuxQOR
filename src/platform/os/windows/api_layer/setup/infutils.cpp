// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/infutils.md

//INF section enumeration and INF file verification entry points of setupapi.dll.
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

    //SetupEnumInfSectionsA/W enumerates the sections of an INF file by index; the buffer and its
    //Size/SizeNeeded pair follow the SDK two-pass convention. FALSE is a normal outcome here
    //(ERROR_INSUFFICIENT_BUFFER mid-enumeration, ERROR_NO_MORE_ITEMS past the end), so the raw
    //BOOL is returned without CheckReturn, mirroring the device-enumeration members.
    BOOL SetupApi::SetupEnumInfSectionsA( ::HINF InfHandle, UINT Index, PSTR Buffer, UINT Size, UINT* SizeNeeded )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupEnumInfSectionsA );
        BOOL bResult = Library::Call< BOOL, ::HINF, UINT, PSTR, UINT, UINT* >(pFunc, InfHandle, Index, Buffer, Size, SizeNeeded);
        return bResult;
    }

    BOOL SetupApi::SetupEnumInfSectionsW( ::HINF InfHandle, UINT Index, PWSTR Buffer, UINT Size, UINT* SizeNeeded )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupEnumInfSectionsW );
        BOOL bResult = Library::Call< BOOL, ::HINF, UINT, PWSTR, UINT, UINT* >(pFunc, InfHandle, Index, Buffer, Size, SizeNeeded);
        return bResult;
    }

    //SetupVerifyInfFileA/W verifies an INF file against the publisher/signer contract; the
    //PSP_INF_SIGNER_INFO_A/W structure is caller-allocated with cbSize set per the SDK contract.
    //W variant follows; both are wrapped.
    BOOL SetupApi::SetupVerifyInfFileA( PCSTR InfName, ::PSP_ALTPLATFORM_INFO AltPlatformInfo, ::PSP_INF_SIGNER_INFO_A InfSignerInfo )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupVerifyInfFileA );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, ::PSP_ALTPLATFORM_INFO, ::PSP_INF_SIGNER_INFO_A >(pFunc, InfName, AltPlatformInfo, InfSignerInfo);
        return bResult;
    }

    BOOL SetupApi::SetupVerifyInfFileW( PCWSTR InfName, ::PSP_ALTPLATFORM_INFO AltPlatformInfo, ::PSP_INF_SIGNER_INFO_W InfSignerInfo )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupVerifyInfFileW );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCWSTR, ::PSP_ALTPLATFORM_INFO, ::PSP_INF_SIGNER_INFO_W >(pFunc, InfName, AltPlatformInfo, InfSignerInfo);
        return bResult;
    }

}}} //qor::win::api