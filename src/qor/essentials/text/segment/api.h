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

// doc: docs/src/qor/essentials/text/segment/api.md

#ifndef QOR_PP_H_TEXT_SEGMENT_API
#define QOR_PP_H_TEXT_SEGMENT_API

#include "src/configuration/configuration.h"

#include "definitions.h"

namespace qor{ namespace textsegment{

// Segmentation API carved out of qor_textshaping (qor_text_plan_3 D-1, §2.4). These are
// the first cross-DLL TS_* surface: every function another module consumes carries
// qor_pp_module_interface(QOR_TEXTSEGMENT) — dllexport in this target, dllimport in
// shaping, the tools and qor_text.

// A quick guess that stops at the first glyph with a strong script/direction. Convenient,
// but only valid for mono-script, mono-direction input.
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_GuessTextProperties(void *Text, int TextSizeInBytes, TS_text_format Format, TS_direction *Direction, TS_script *Script);
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_GuessTextPropertiesUtf32(const int *Utf32, int Utf32Count, TS_direction *Direction, TS_script *Script);
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_GuessTextPropertiesUtf8(const char *Utf8, int Utf8Length, TS_direction *Direction, TS_script *Script);

// The UAX #29/#14 break engine entry points.
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_BreakBegin(TS_break_state *State, TS_direction ParagraphDirection, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags);
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_BreakAddCodepoint(TS_break_state *State, int Codepoint, int PositionIncrement, int EndOfText);
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_BreakEnd(TS_break_state *State);
qor_pp_module_interface(QOR_TEXTSEGMENT) int TS_Break(TS_break_state *State, TS_break *Break);
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_BreakEntireString(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const void *Input, int InputSizeInBytes, TS_text_format InputFormat, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_BreakEntireStringUtf32(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const int *Utf32, int Utf32Count, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);
qor_pp_module_interface(QOR_TEXTSEGMENT) void TS_BreakEntireStringUtf8(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const char *Utf8, int Utf8Length, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);

// Codec bridge (qor_text_plan_3 §4.2): TS_decode and TS_DecodeUtf8 live in segment until
// the deferred codec consolidation rejoins the family in qor_codec. TS_DecodeUtf16 and
// TS_EncodeUtf8 stay in shaping's codec/utf.
qor_pp_module_interface(QOR_TEXTSEGMENT) TS_decode TS_DecodeUtf8(const char *Utf8, size_t Length);

// Pure vocabulary check (Q-7): script to base direction. No shaping-internal data.
qor_pp_module_interface(QOR_TEXTSEGMENT) TS_direction TS_ScriptDirection(TS_script Script);

// Accessors for the syllabic transition tables (cross-DLL data arrays need accessors
// per the MSVC DLL data rule; direct qualified access produces plain references that
// fail to link against the import library).
qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetIndicSyllabicTransitionEntry(int Class, int State);
qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetMyanmarSyllabicTransitionEntry(int Class, int State);
qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetKhmerSyllabicTransitionEntry(int Class, int State);
qor_pp_module_interface(QOR_TEXTSEGMENT) uint8_t TSGetUseTransitionEntry(int Class, int State);

}}//qor::textsegment

#endif//QOR_PP_H_TEXT_SEGMENT_API