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

   TSglyph_list TSPushGlyphList(TS_glyph_storage *Storage, TS_glyph *First, TS_glyph *Last);
   void TSPopGlyphList(TS_glyph_storage *Storage, TSglyph_list *List);
   void TSGsubFrameInitialize(TSgsub_frame *Frame, TS_glyph *InputGlyph, uint16_t LookupIndex);
   int TSWouldSubstitute(TS_shape_scratchpad *Scratchpad, TS_shape_config *Config, TS_glyph_storage *Storage, TSlookup_list *LookupList, TSgsub_frame *Frames, TSfeature *Feature, TSskip_flags SkipFlags, TS_glyph *Glyphs, size_t GlyphCount);
   void TSDllistReverseSublist(TS_glyph *First, TS_glyph *OnePastLast);
   uint32_t TSReadU24BeUnaligned(void *Data);
   void TSFreeGlyphBucket(TS_shape_scratchpad *Scratchpad, size_t SequentialLookupIndex);
   void TSLoadParents(TS_glyph *Glyph, TS_glyph_parent *Parents, size_t *ParentCount_, uint32_t *ParentsLoaded_);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_DRIVER_SUPPORT
