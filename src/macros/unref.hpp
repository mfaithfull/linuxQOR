// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/macros/unref.md

#ifndef QOR_PP_H_PREPROCESSOR_UNREF
#define QOR_PP_H_PREPROCESSOR_UNREF

//Use for parameters that can become unreferenced due to conditional compilation
#define qor_pp_unref( _VarName ) (_VarName)
#define qor_pp_unref2( _VarName1, _VarName2 ) (_VarName1); (_VarName2)
#define qor_pp_unref3( _VarName1, _VarName2, _VarName3 ) (_VarName1); (_VarName2); (_VarName3)
#define qor_pp_unref4( _VarName1, _VarName2, _VarName3, _VarName4 ) (_VarName1); (_VarName2); (_VarName3); (_VarName4)
#define qor_pp_unref5( _VarName1, _VarName2, _VarName3, _VarName4, _VarName5 ) (_VarName1); (_VarName2); (_VarName3); (_VarName4); (_VarName5)
#define qor_pp_unref6( _VarName1, _VarName2, _VarName3, _VarName4, _VarName5, _VarName6 ) (_VarName1); (_VarName2); (_VarName3); (_VarName4); (_VarName5); (_VarName6)
#define qor_pp_unref7( _VarName1, _VarName2, _VarName3, _VarName4, _VarName5, _VarName6, _VarName7 ) (_VarName1); (_VarName2); (_VarName3); (_VarName4); (_VarName5); (_VarName6); (_VarName7)
#define qor_pp_unref8( _VarName1, _VarName2, _VarName3, _VarName4, _VarName5, _VarName6, _VarName7, _VarName8 ) (_VarName1); (_VarName2); (_VarName3); (_VarName4); (_VarName5); (_VarName6); (_VarName7); (_VarName8)
#define qor_pp_unref9( _VarName1, _VarName2, _VarName3, _VarName4, _VarName5, _VarName6, _VarName7, _VarName8, _VarName9 ) (_VarName1); (_VarName2); (_VarName3); (_VarName4); (_VarName5); (_VarName6); (_VarName7); (_VarName8); (_VarName9)
#define qor_pp_unref10( _VarName1, _VarName2, _VarName3, _VarName4, _VarName5, _VarName6, _VarName7, _VarName8, _VarName9, _VarName10 ) (_VarName1); (_VarName2); (_VarName3); (_VarName4); (_VarName5); (_VarName6); (_VarName7); (_VarName8); (_VarName9); (_VarName10)
#define qor_pp_unref11( _VarName1, _VarName2, _VarName3, _VarName4, _VarName5, _VarName6, _VarName7, _VarName8, _VarName9, _VarName10, _VarName11 ) (_VarName1); (_VarName2); (_VarName3); (_VarName4); (_VarName5); (_VarName6); (_VarName7); (_VarName8); (_VarName9); (_VarName10); (_VarName11)

#endif//QOR_PP_H_PREPROCESSOR_UNREF