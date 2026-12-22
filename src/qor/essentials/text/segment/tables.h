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

// doc: docs/src/qor/essentials/text/segment/tables.md

#ifndef QOR_PP_H_TEXT_SEGMENT_TABLES
#define QOR_PP_H_TEXT_SEGMENT_TABLES

#include "src/configuration/configuration.h"
#include <cstddef>

namespace qor{ namespace textsegment{

// The segmentation tables carved out of shaping's ucd/tables.cpp (qor_text_plan_3 D-1).
// TSScriptExtensions is exported because the ucd_e5 analysis tool reads it directly.
extern qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSScriptExtensions[486];

qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetUnicodeWordBreakClass(uint32_t Codepoint);

qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetUnicodeLineBreakClass(uint32_t Codepoint);

qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetUnicodeGraphemeBreakClass(uint32_t Codepoint);

// UAX #29 Sentence_Break property (UCD 18.0.0), returned as a TS_sentence_break_class
// ordinal. Backed by qor_unicode's ucd_sb via TSUnicodeUCD.property(SENTENCE_BREAK);
// unassigned code points resolve to Other.
qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetUnicodeSentenceBreakClass(uint32_t Codepoint);

qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetUnicodeFlags(uint32_t Codepoint);

qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetUnicodeBidirectionalClass(uint32_t Codepoint);

qor_pp_module_interface(QOR_TEXTSEGMENT) uint16_t TSGetUnicodeScriptExtension(uint32_t Codepoint);

qor_pp_module_interface(QOR_TEXTSEGMENT) uint32_t TSGetUnicodeMirrorCodepoint(uint32_t Codepoint);

qor_pp_module_interface(QOR_TEXTSEGMENT) size_t TSScriptExtensionCount(uint16_t ScriptExtension);

qor_pp_module_interface(QOR_TEXTSEGMENT) size_t TSScriptExtensionOffset(uint16_t ScriptExtension);

// Cross-DLL access to the script-extension pool: a dllimport data array is not
// reachable through a using-re-export, so consumers call this accessor.
qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t* TSGetScriptExtensions();

}}//qor::textsegment

#endif//QOR_PP_H_TEXT_SEGMENT_TABLES