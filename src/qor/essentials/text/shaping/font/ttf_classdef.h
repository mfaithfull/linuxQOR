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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_classdef.md

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_TTF_CLASSDEF
#define QOR_PP_H_TEXT_SHAPING_FONT_TTF_CLASSDEF

namespace qor{ namespace textshaping{

#ifdef QOR_PP_TS_DUMP
void TSDumpClassDefinition(uint16_t *Base);
#endif

void TSByteSwapClassDefinition(TSbyteswap_context *Context, uint16_t *Base);

typedef struct TSglyph_class_from_table_result
{
  int Found;
  uint16_t Class;
} TSglyph_class_from_table_result;

TSglyph_class_from_table_result TSGlyphClassFromTable(uint16_t *ClassDefinitionBase, size_t Id);

TScover_glyph_result TSCoverGlyph(TScoverage *Coverage, uint16_t GlyphId);

void TSByteSwapSequenceContextSubtable(TSbyteswap_context *Context, uint16_t *Base);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_CLASSDEF