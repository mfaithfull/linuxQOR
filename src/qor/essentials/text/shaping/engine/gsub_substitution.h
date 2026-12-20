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

// doc: docs/src/qor/essentials/text/shaping/engine/gsub_substitution.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GSUB_SUBSTITUTION
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GSUB_SUBSTITUTION

namespace qor{ namespace textshaping{

typedef kbts_u32 kbts__substitution_result_flags;
enum kbts__substitution_result_flags_enum
{
  KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SUBSTITUTION = (1 << 0),
  KBTS__SUBSTITUTION_RESULT_FLAG_TRIED_TO_INSERT_WHILE_CHECK_ONLY = (1 << 1),
  KBTS__SUBSTITUTION_RESULT_FLAG_MATCHED_SEQUENCE = (1 << 2),
};

void kbts__BeginLookupApplication(kbts_shape_scratchpad *Scratchpad, kbts_glyph *Glyph);

kbts_glyph *kbts__EndLookupApplication(kbts_shape_scratchpad *Scratchpad);

kbts_un kbts__CurrentBakedFeatureStageIndex(kbts_shape_scratchpad *Scratchpad);

kbts_u16 kbts__NextGlyphUid(kbts_shape_scratchpad *Scratchpad);

kbts__substitution_result_flags kbts__DoSubstitution(kbts_shape_scratchpad *Scratchpad, kbts_shape_config *Config, kbts_glyph_storage *Storage,
                                                     kbts__lookup_list *LookupList, kbts_un SequentialLookupIndex, kbts_u16 FeatureValue,
                                                     kbts__gsub_frame *Frames, kbts_un *FrameCount_,
                                                     int CheckOnly, kbts__skip_flags RequestedSkipFlags, kbts_u32 GeneratedGlyphFlags);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GSUB_SUBSTITUTION