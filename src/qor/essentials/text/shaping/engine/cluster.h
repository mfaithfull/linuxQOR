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

// doc: docs/src/qor/essentials/text/shaping/engine/cluster.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_CLUSTER
#define QOR_PP_H_TEXT_SHAPING_ENGINE_CLUSTER

namespace qor{ namespace textshaping{

kbts_glyph kbts__Substitute1(kbts_shape_scratchpad *Scratchpad, kbts_shape_config *Config, kbts_glyph_storage *Storage,
                             kbts__lookup_list *LookupList, kbts__feature *Feature, kbts__skip_flags SkipFlags, kbts_glyph *Glyph);

typedef struct kbts__attach_state
{
  kbts__syllabic_position CurrentPosition;
  kbts__syllabic_position LastPositionThatWasNotPreBaseMatra;
  kbts_indic_syllabic_class LastClass;
  kbts_glyph *Start;
  kbts_glyph *OnePastLast;
  kbts_glyph *At;
} kbts__attach_state;

kbts_glyph *kbts__BeginCluster(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage,
                               kbts_glyph *Glyph);

void kbts__EndCluster(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_CLUSTER
