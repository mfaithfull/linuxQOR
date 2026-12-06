// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/setup/infparse.md

//INF file parsing entry points of setupapi.dll - opening an INF (or the master INF), walking its lines and
//reading the fields of the line a PINFCONTEXT points at. See setup.h for the scope of this library and
//purpose.md for the audit trail.
//
//The nine entry points below with A/W exports are bound once each with qor_pp_useswinapiAW and their string
//parameters are declared PCSTR/PSTR, matching the existing precedent in devinfo.cpp (SetupDiGetClassDevs and
//friends). qor_pp_unicode is 1, so kernel32.h sets UNICODE and the AW macro binds the *W export while the
//declared buffer types stay narrow; that residual is recorded in purpose.md rather than fixed here. The six
//single-export entry points (SetupOpenMasterInf, SetupCloseInfFile, SetupFindNextLine, SetupGetFieldCount,
//SetupGetIntField, SetupGetBinaryField) take no string parameters except the width-independent PINFCONTEXT,
//so they bind the bare export name under D13.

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

    //SetupOpenInfFile opens the specified INF file and returns a handle used by the rest of the INF parsing
    //family. InfClass is optional and may be NULL; InfStyle is a combination of the SETUP_OPENINF_* and
    //SETUP_STYLE_* flags; ErrorLine optionally receives the line number of the first parse error. On failure the
    //return is NULL, which is what CheckNonZero< HINF > raises on (setupapi does not return a handle-shaped
    //sentinel here). HINF is declared as PVOID by the SDK (SetupAPI.h:120), not HANDLE.
    HINF SetupApi::SetupOpenInfFile( PCSTR FileName, PCSTR InfClass, DWORD InfStyle, PUINT ErrorLine )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupOpenInfFile );
        CheckReturn< HINF, CheckNonZero< HINF > >::TType hResult = Library::Call< HINF, PCSTR, PCSTR, DWORD, PUINT >(pFunc, FileName, InfClass, InfStyle, ErrorLine);
        return hResult;
    }

    //SetupOpenMasterInf opens the master INF file for the computer and returns a handle. It takes no parameters;
    //the SDK declares it as SetupOpenMasterInf(VOID) at SetupAPI.h:2205. On failure the return is NULL, checked
    //with CheckNonZero< HINF >.
    HINF SetupApi::SetupOpenMasterInf( void )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupOpenMasterInf );
        CheckReturn< HINF, CheckNonZero< HINF > >::TType hResult = Library::Call< HINF >(pFunc);
        return hResult;
    }

    //SetupOpenAppendInfFile opens the specified additional INF file as an addition to the INF file already
    //opened through InfHandle, so that the lookup family then sees the concatenated content. FileName is
    //optional and may be NULL; ErrorLine optionally receives the line number of the first parse error.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupOpenAppendInfFile( PCSTR FileName, HINF InfHandle, PUINT ErrorLine )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupOpenAppendInfFile );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PCSTR, HINF, PUINT >(pFunc, FileName, InfHandle, ErrorLine);
        return bResult;
    }

    //SetupCloseInfFile closes the handle returned by SetupOpenInfFile or SetupOpenMasterInf. The export returns
    //VOID, so there is no value to check and Library::voidCall is used rather than Library::Call.
    VOID SetupApi::SetupCloseInfFile( HINF InfHandle )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupCloseInfFile );
        Library::voidCall< HINF >(pFunc, InfHandle);
    }

    //SetupFindFirstLine searches the section of the opened INF file for the first line whose key matches Key and
    //leaves the match in Context. Key is optional: NULL finds the first line of the section. Section may be
    //NULL to search the whole file. Returns BOOL, checked with BoolCheck - FALSE means no match was found.
    BOOL SetupApi::SetupFindFirstLine( HINF InfHandle, PCSTR Section, PCSTR Key, PINFCONTEXT Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupFindFirstLine );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HINF, PCSTR, PCSTR, PINFCONTEXT >(pFunc, InfHandle, Section, Key, Context);
        return bResult;
    }

    //SetupFindNextLine advances ContextIn to the next line in the INF file and writes the result to ContextOut.
    //It has no A/W variants and takes no strings, so it binds the bare export under D13.
    //Returns BOOL, checked with BoolCheck - FALSE means the end of the file was reached.
    BOOL SetupApi::SetupFindNextLine( PINFCONTEXT ContextIn, PINFCONTEXT ContextOut )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupFindNextLine );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PINFCONTEXT, PINFCONTEXT >(pFunc, ContextIn, ContextOut);
        return bResult;
    }

    //SetupFindNextMatchLine advances ContextIn to the next line matching Key and writes the result to ContextOut.
    //Key is optional: NULL advances to the next line. Returns BOOL, checked with BoolCheck - FALSE means no
    //further match was found.
    BOOL SetupApi::SetupFindNextMatchLine( PINFCONTEXT ContextIn, PCSTR Key, PINFCONTEXT ContextOut )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupFindNextMatchLine );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PINFCONTEXT, PCSTR, PINFCONTEXT >(pFunc, ContextIn, Key, ContextOut);
        return bResult;
    }

    //SetupGetLineByIndex retrieves the line at the given zero-based index within a section of the opened INF file.
    //Section may be NULL to index from the start of the file. Returns BOOL, checked with BoolCheck - FALSE means
    //the index is out of range.
    BOOL SetupApi::SetupGetLineByIndex( HINF InfHandle, PCSTR Section, DWORD Index, PINFCONTEXT Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupGetLineByIndex );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, HINF, PCSTR, DWORD, PINFCONTEXT >(pFunc, InfHandle, Section, Index, Context);
        return bResult;
    }

    //SetupGetLineCount returns the number of lines in the named section of the opened INF file, or -1 if the
    //section does not exist. LONG is the checked type, so CheckFailureInt<int> cannot bind it (its Test takes
    //int&); TCheckFailureValue< LONG, -1 > is the template that does.
    LONG SetupApi::SetupGetLineCount( HINF InfHandle, PCSTR Section )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupGetLineCount );
        CheckReturn< LONG, TCheckFailureValue< LONG, -1 > >::TType lResult = Library::Call< LONG, HINF, PCSTR >(pFunc, InfHandle, Section);
        return lResult;
    }

    //SetupGetLineText returns the text of a line. Context selects the line; if Context is NULL then InfHandle,
    //Section and Key identify it instead, and any of those may be NULL to mean "not used". The caller allocates
    //ReturnBuffer and sets ReturnBufferSize; RequiredSize receives the needed size when the buffer is too small.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetLineText( PINFCONTEXT Context, HINF InfHandle, PCSTR Section, PCSTR Key, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupGetLineText );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PINFCONTEXT, HINF, PCSTR, PCSTR, PSTR, DWORD, PDWORD >(pFunc, Context, InfHandle, Section, Key, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupGetFieldCount returns the number of fields on the line described by Context. Every INF line has at
    //least one field, so a return of zero means failure and is checked with CheckNonZero< DWORD >.
    DWORD SetupApi::SetupGetFieldCount( PINFCONTEXT Context )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetFieldCount );
        CheckReturn< DWORD, CheckNonZero< DWORD > >::TType dwResult = Library::Call< DWORD, PINFCONTEXT >(pFunc, Context);
        return dwResult;
    }

    //SetupGetStringField retrieves the string value of the field at FieldIndex on the line described by Context.
    //The caller allocates ReturnBuffer and sets ReturnBufferSize; RequiredSize receives the needed size when the
    //buffer is too small. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetStringField( PINFCONTEXT Context, DWORD FieldIndex, PSTR ReturnBuffer, DWORD ReturnBufferSize, PDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupGetStringField );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PINFCONTEXT, DWORD, PSTR, DWORD, PDWORD >(pFunc, Context, FieldIndex, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupGetIntField retrieves the integer value of the field at FieldIndex on the line described by Context,
    //converting it for the caller. Single export with no A/W variants, so it binds the bare name under D13.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetIntField( PINFCONTEXT Context, DWORD FieldIndex, PINT IntegerValue )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetIntField );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PINFCONTEXT, DWORD, PINT >(pFunc, Context, FieldIndex, IntegerValue);
        return bResult;
    }

    //SetupGetMultiSzField retrieves the multiple-string value of the field at FieldIndex on the line described by
    //Context. ReturnBuffer must hold at least ReturnBufferSize bytes for the NUL-separated list; RequiredSize
    //receives the needed size when the buffer is too small. Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetMultiSzField( PINFCONTEXT Context, DWORD FieldIndex, PSTR ReturnBuffer, DWORD ReturnBufferSize, LPDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapiAW(setupapi, SetupGetMultiSzField );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PINFCONTEXT, DWORD, PSTR, DWORD, LPDWORD >(pFunc, Context, FieldIndex, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

    //SetupGetBinaryField retrieves the raw binary value of the field at FieldIndex on the line described by
    //Context. Single export with no A/W variants, so it binds the bare name under D13. ReturnBuffer must hold at
    //least ReturnBufferSize bytes; RequiredSize receives the needed size when the buffer is too small.
    //Returns BOOL, checked with BoolCheck.
    BOOL SetupApi::SetupGetBinaryField( PINFCONTEXT Context, DWORD FieldIndex, PBYTE ReturnBuffer, DWORD ReturnBufferSize, LPDWORD RequiredSize )
    {
        qor_pp_fcontext;
        Win32ErrorHandler _;
        qor_pp_useswinapi(setupapi, SetupGetBinaryField );
        CheckReturn< BOOL, BoolCheck >::TType bResult = Library::Call< BOOL, PINFCONTEXT, DWORD, PBYTE, DWORD, LPDWORD >(pFunc, Context, FieldIndex, ReturnBuffer, ReturnBufferSize, RequiredSize);
        return bResult;
    }

}}} //qor::win::api