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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_config.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_CONFIG
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_CONFIG

namespace qor{ namespace textshaping{

   uint32_t TSGlyphConfigHash(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, size_t OverrideCount);
   TS_glyph_config *TSPlaceGlyphConfig(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, int OverrideCount, void *Memory, size_t *Size_);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_CONFIG