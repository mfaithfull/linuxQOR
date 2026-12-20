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

// doc: docs/src/qor/essentials/text/shaping/engine/context_font.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_CONTEXT_FONT
#define QOR_PP_H_TEXT_SHAPING_ENGINE_CONTEXT_FONT

namespace qor{ namespace textshaping{

kbts__context_font *kbts__ShapePushFont(kbts_shape_context *Context, kbts_u32 *Handle);

kbts__context_font *kbts__GetContextFont(kbts_shape_context *Context, kbts_u32 ContextFontHandle);

typedef kbts_u32 kbts__shape_set_font_variations_flags;
enum kbts__shape_set_font_variations_flags_enum
{
  KBTS__SHAPE_SET_FONT_VARIATIONS_FLAG_NONE = 0,
  KBTS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET = 1,
};

int kbts__ShapeSetFontVariations(kbts_shape_context *Context, kbts_u32 ContextFontHandle, kbts_variation *Variations, int VariationCount, kbts__shape_set_font_variations_flags Flags);

void kbts__InitializeContextFont(kbts_shape_context *Context, kbts__context_font *ContextFont, kbts_font *Font);

kbts__interned_context_font_info *kbts__InternContextFontInfo(kbts_shape_context *Context, kbts__context_font_info *FontInfo);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_CONTEXT_FONT