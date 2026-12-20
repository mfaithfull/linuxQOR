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

extern int32_t TSUnicodeParentDeltas[671];

extern uint8_t TSScriptExtensions[486];

extern uint8_t TSUnicodeDecomposition_PageIndices[12194];

extern uint64_t TSUnicodeDecomposition_Data[3472];

uint64_t TSGetUnicodeDecomposition(uint32_t Codepoint);

extern uint8_t TSUnicodeWordBreakClass_PageIndices[7172];

extern uint8_t TSUnicodeWordBreakClass_Data[29056];

uint8_t TSGetUnicodeWordBreakClass(uint32_t Codepoint);

extern uint8_t TSUnicodeLineBreakClass_PageIndices[7172];

extern uint8_t TSUnicodeLineBreakClass_Data[27648];

uint8_t TSGetUnicodeLineBreakClass(uint32_t Codepoint);

extern uint8_t TSUnicodeGraphemeBreakClass_PageIndices[7200];

extern uint8_t TSUnicodeGraphemeBreakClass_Data[21248];

uint8_t TSGetUnicodeGraphemeBreakClass(uint32_t Codepoint);

extern uint8_t TSUnicodeSyllabicInfo_PageIndices[3915];

extern uint16_t TSUnicodeSyllabicInfo_Data[7776];

uint16_t TSGetUnicodeSyllabicInfo(uint32_t Codepoint);

extern uint8_t TSUnicodeFlags_PageIndices[8193];

extern uint8_t TSUnicodeFlags_Data[32000];

uint8_t TSGetUnicodeFlags(uint32_t Codepoint);

extern uint8_t TSUnicodeBidirectionalClass_PageIndices[8193];

extern uint8_t TSUnicodeBidirectionalClass_Data[30336];

uint8_t TSGetUnicodeBidirectionalClass(uint32_t Codepoint);

extern uint8_t TSUnicodeJoiningType_PageIndices[7172];

extern uint8_t TSUnicodeJoiningType_Data[15104];

uint8_t TSGetUnicodeJoiningType(uint32_t Codepoint);

extern uint8_t TSUnicodeCombiningClass_PageIndices[3915];

extern uint8_t TSUnicodeCombiningClass_Data[4512];

uint8_t TSGetUnicodeCombiningClass(uint32_t Codepoint);

extern uint8_t TSUnicodeParentInfo_PageIndices[7452];

extern uint32_t TSUnicodeParentInfo_Data[1840];

uint32_t TSGetUnicodeParentInfo(uint32_t Codepoint);

extern uint8_t TSUnicodeUseClass_PageIndices[3915];

extern uint8_t TSUnicodeUseClass_Data[8160];

uint8_t TSGetUnicodeUseClass(uint32_t Codepoint);

extern uint16_t TSUnicodeScriptExtension_PageIndices[7172];

extern uint16_t TSUnicodeScriptExtension_Data[33664];

uint16_t TSGetUnicodeScriptExtension(uint32_t Codepoint);

extern uint8_t TSUnicodeMirrorCodepoint_PageIndices[1901];

extern uint32_t TSUnicodeMirrorCodepoint_Data[1920];

uint32_t TSGetUnicodeMirrorCodepoint(uint32_t Codepoint);

uint32_t TSGetDecompositionSize(uint64_t Decomposition);

uint32_t TSGetDecompositionCodepoint(uint64_t Decomposition, size_t Index);

#define QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE0 (1ull << 44)

#define QOR_PP_TS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE1 (1ull << 45)

uint8_t TSGetSyllabicClass(uint16_t SyllabicInfo);

uint8_t TSGetSyllabicPosition(uint16_t SyllabicInfo);

int32_t *TSGetParentInfoDeltas(uint32_t ParentInfo);

size_t TSGetParentInfoCount(uint32_t ParentInfo);

size_t TSScriptExtensionCount(uint16_t ScriptExtension);

size_t TSScriptExtensionOffset(uint16_t ScriptExtension);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_UCD_TABLES
