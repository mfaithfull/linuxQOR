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

#ifdef KBTS_DUMP
void kbts__DumpClassDefinition(kbts_u16 *Base);
#endif

void kbts__ByteSwapClassDefinition(kbts__byteswap_context *Context, kbts_u16 *Base);

typedef struct kbts__glyph_class_from_table_result
{
  int Found;
  kbts_u16 Class;
} kbts__glyph_class_from_table_result;

kbts__glyph_class_from_table_result kbts__GlyphClassFromTable(kbts_u16 *ClassDefinitionBase, kbts_un Id);

kbts__cover_glyph_result kbts__CoverGlyph(kbts__coverage *Coverage, kbts_u16 GlyphId);

void kbts__ByteSwapSequenceContextSubtable(kbts__byteswap_context *Context, kbts_u16 *Base);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_CLASSDEF