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

// doc: docs/src/qor/essentials/text/shaping/engine/gpos_adjust.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GPOS_ADJUST
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GPOS_ADJUST

namespace qor{ namespace textshaping{

void kbts__ApplyValueRecord(kbts_glyph *Glyph, kbts__resolved_value_record *ValueRecord);

kbts_b32 kbts__NextGlyph(kbts_glyph_storage *Storage, kbts__unpacked_lookup *Lookup, kbts_glyph *AtGlyph, kbts__skip_flags SkipFlags, kbts_u32 SkipUnicodeFlags, kbts_glyph **Match, int Backward);

void kbts__AttachGlyph(kbts_glyph_storage *Storage, kbts_glyph *Parent, kbts_glyph *Child, kbts_s32 X, kbts_s32 Y);

void kbts__SetLookupOnePastLastGlyph(kbts_shape_scratchpad *Scratchpad, kbts_un Index, kbts_glyph *Glyph);

typedef kbts_u32 kbts__cursive_flags;
enum kbts__cursive_flags_enum
{
  KBTS__CURSIVE_FLAG_NONE,
  KBTS__CURSIVE_FLAG_START = (1 << 0),
  KBTS__CURSIVE_FLAG_END = (1 << 1),
};

kbts__cursive_flags kbts__GetCursiveFlags(kbts_glyph *Glyph);

void kbts__SetCursiveFlags(kbts_glyph *Glyph, kbts__cursive_flags CursiveFlags);

kbts_b32 kbts__DoSingleAdjustment(kbts_shape_scratchpad *Scratchpad, kbts_shape_config *Config, kbts_glyph_storage *Storage,
                                  kbts__lookup_list *LookupList, kbts_un LookupIndex, kbts_un SubtableIndex, kbts__unpacked_lookup Lookup, kbts_u16 *Base,
                                  kbts_glyph *CurrentGlyph, kbts_un StartIndex, kbts__skip_flags RequestedSkipFlags, kbts_un Depth);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GPOS_ADJUST