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

// doc: docs/src/qor/essentials/text/shaping/engine/config_cache.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_CONFIG_CACHE
#define QOR_PP_H_TEXT_SHAPING_ENGINE_CONFIG_CACHE

namespace qor{ namespace textshaping{

kbts_b32 kbts__UidEquals(kbts_uid A, kbts_uid B);

typedef struct kbts__fifo_bin_allocation
{
  void *Pointer;
  kbts_u32 WriteCursor;
} kbts__fifo_bin_allocation;

kbts__fifo_bin_allocation kbts__FifoBinPush(kbts__fifo_bin *Bin, kbts_un BinSize, kbts_un Size, kbts_un Alignment);

kbts_b32 kbts__U32WrappingNewer(kbts_u32 A, kbts_u32 B);

kbts_shape_config *kbts__FindOrCreateShapeConfig(kbts_shape_context *Context, kbts__interned_context_font_info *FontInfo, kbts_script Script, kbts_language Language);

kbts_glyph_config *kbts__FindOrCreateGlyphConfig(kbts_shape_context *Context, kbts_shape_config *ShapeConfig, kbts_feature_override *FeatureOverrides, int FeatureOverrideCount);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_CONFIG_CACHE