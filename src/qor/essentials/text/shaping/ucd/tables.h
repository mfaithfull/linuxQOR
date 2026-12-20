// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

/*
    LICENSE
      zlib License

      (C) Copyright 2024-2025 Jimmy Lefevre

      This software is provided 'as-is', without any express or implied
      warranty.  In no event will the authors be held liable for any damages
      arising from the use of this software.

      Permission is granted to anyone to use this software for any purpose,
      including commercial applications, and to alter it and redistribute it
      freely, subject to the following restrictions:

      1. The origin of this software must not be misrepresented; you must not
         claim that you wrote the original software. If you use this software
         in a product, an acknowledgment in the product documentation would be
         appreciated but is not required.
      2. Altered source versions must be plainly marked as such, and must not be
         misrepresented as being the original software.
      3. This notice may not be removed or altered from any source distribution.
*/

// doc: docs/src/qor/essentials/text/shaping/ucd/tables.md

#ifndef QOR_PP_H_TEXT_SHAPING_UCD_TABLES
#define QOR_PP_H_TEXT_SHAPING_UCD_TABLES

namespace qor{ namespace textshaping{

extern kbts_s32 kbts__UnicodeParentDeltas[671];

extern kbts_u8 kbts__ScriptExtensions[486];

extern kbts_u8 kbts__UnicodeDecomposition_PageIndices[12194];

extern kbts_u64 kbts__UnicodeDecomposition_Data[3472];

kbts_u64 kbts__GetUnicodeDecomposition(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeWordBreakClass_PageIndices[7172];

extern kbts_u8 kbts__UnicodeWordBreakClass_Data[29056];

kbts_u8 kbts__GetUnicodeWordBreakClass(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeLineBreakClass_PageIndices[7172];

extern kbts_u8 kbts__UnicodeLineBreakClass_Data[27648];

kbts_u8 kbts__GetUnicodeLineBreakClass(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeGraphemeBreakClass_PageIndices[7200];

extern kbts_u8 kbts__UnicodeGraphemeBreakClass_Data[21248];

kbts_u8 kbts__GetUnicodeGraphemeBreakClass(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeSyllabicInfo_PageIndices[3915];

extern kbts_u16 kbts__UnicodeSyllabicInfo_Data[7776];

kbts_u16 kbts__GetUnicodeSyllabicInfo(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeFlags_PageIndices[8193];

extern kbts_u8 kbts__UnicodeFlags_Data[32000];

kbts_u8 kbts__GetUnicodeFlags(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeBidirectionalClass_PageIndices[8193];

extern kbts_u8 kbts__UnicodeBidirectionalClass_Data[30336];

kbts_u8 kbts__GetUnicodeBidirectionalClass(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeJoiningType_PageIndices[7172];

extern kbts_u8 kbts__UnicodeJoiningType_Data[15104];

kbts_u8 kbts__GetUnicodeJoiningType(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeCombiningClass_PageIndices[3915];

extern kbts_u8 kbts__UnicodeCombiningClass_Data[4512];

kbts_u8 kbts__GetUnicodeCombiningClass(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeParentInfo_PageIndices[7452];

extern kbts_u32 kbts__UnicodeParentInfo_Data[1840];

kbts_u32 kbts__GetUnicodeParentInfo(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeUseClass_PageIndices[3915];

extern kbts_u8 kbts__UnicodeUseClass_Data[8160];

kbts_u8 kbts__GetUnicodeUseClass(kbts_u32 Codepoint);

extern kbts_u16 kbts__UnicodeScriptExtension_PageIndices[7172];

extern kbts_u16 kbts__UnicodeScriptExtension_Data[33664];

kbts_u16 kbts__GetUnicodeScriptExtension(kbts_u32 Codepoint);

extern kbts_u8 kbts__UnicodeMirrorCodepoint_PageIndices[1901];

extern kbts_u32 kbts__UnicodeMirrorCodepoint_Data[1920];

kbts_u32 kbts__GetUnicodeMirrorCodepoint(kbts_u32 Codepoint);

kbts_u32 kbts__GetDecompositionSize(kbts_u64 Decomposition);

kbts_u32 kbts__GetDecompositionCodepoint(kbts_u64 Decomposition, kbts_un Index);

#define KBTS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE0 (1ull << 44)

#define KBTS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE1 (1ull << 45)

kbts_u8 kbts__GetSyllabicClass(kbts_u16 SyllabicInfo);

kbts_u8 kbts__GetSyllabicPosition(kbts_u16 SyllabicInfo);

kbts_s32 *kbts__GetParentInfoDeltas(kbts_u32 ParentInfo);

kbts_un kbts__GetParentInfoCount(kbts_u32 ParentInfo);

kbts_un kbts__ScriptExtensionCount(kbts_u16 ScriptExtension);

kbts_un kbts__ScriptExtensionOffset(kbts_u16 ScriptExtension);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_UCD_TABLES
