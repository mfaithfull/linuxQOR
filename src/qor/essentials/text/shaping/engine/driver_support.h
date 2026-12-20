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

// doc: docs/src/qor/essentials/text/shaping/engine/driver_support.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_DRIVER_SUPPORT
#define QOR_PP_H_TEXT_SHAPING_ENGINE_DRIVER_SUPPORT

namespace qor{ namespace textshaping{

kbts__glyph_list kbts__PushGlyphList(kbts_glyph_storage *Storage, kbts_glyph *First, kbts_glyph *Last);

void kbts__PopGlyphList(kbts_glyph_storage *Storage, kbts__glyph_list *List);

void kbts__GsubFrameInitialize(kbts__gsub_frame *Frame, kbts_glyph *InputGlyph, kbts_u16 LookupIndex);

int kbts__WouldSubstitute(kbts_shape_scratchpad *Scratchpad, kbts_shape_config *Config, kbts_glyph_storage *Storage,
                          kbts__lookup_list *LookupList,
                          kbts__gsub_frame *Frames, kbts__feature *Feature, kbts__skip_flags SkipFlags,
                          kbts_glyph *Glyphs, kbts_un GlyphCount);

void kbts__DllistReverseSublist(kbts_glyph *First, kbts_glyph *OnePastLast);

kbts_u32 kbts__ReadU24BeUnaligned(void *Data);

void kbts__FreeGlyphBucket(kbts_shape_scratchpad *Scratchpad, kbts_un SequentialLookupIndex);

void kbts__LoadParents(kbts_glyph *Glyph, kbts_glyph_parent *Parents, kbts_un *ParentCount_, kbts_u32 *ParentsLoaded_);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_DRIVER_SUPPORT
