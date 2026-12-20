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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_storage.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../engine/glyph_storage.h"

namespace qor{ namespace textshaping{

kbts__op_list *kbts__ShaperOpLists[KBTS_SHAPER_COUNT] = {
  /* DEFAULT, */ &kbts__OpList_Default,
  /* ARABIC,  */ &kbts__OpList_ArabicRclt,
  /* HANGUL,  */ &kbts__OpList_Hangul,
  /* HEBREW,  */ &kbts__OpList_Default,
  /* INDIC,   */ &kbts__OpList_Indic,
  /* KHMER,   */ &kbts__OpList_Khmer,
  /* MYANMAR, */ &kbts__OpList_Myanmar,
  /* TIBETAN, */ &kbts__OpList_Tibetan,
  /* USE,     */ &kbts__OpList_Use,
};

kbts__pointer_bump_allocator kbts__PointerBumpAllocator(void *Pointer)
{
  kbts__pointer_bump_allocator Result;
  Result.At = (kbts_uptr)Pointer;
  return Result;
}

void *kbts__PointerPush(kbts__pointer_bump_allocator *Alloc, kbts_un Size, kbts_un Align)
{
  kbts_uptr Aligned = (Alloc->At + (Align - 1)) & ~(Align - 1);
  Alloc->At = Aligned + Size;

  void *Result = (void *)Aligned;
  return Result;
}

kbts_un kbts__GsubSequentialLookupCount(kbts_shape_config *Config)
{
  kbts_un Result = Config ? kbts__shape_config_FeatureStageFirstLookupIndices(Config)[Config->OpList.FeatureStageCount - 1] : 0;
  return Result;
}

kbts_un kbts__SequentialLookupCount(kbts_shape_config *Config)
{
  kbts_un Result = Config ? kbts__shape_config_FeatureStageFirstLookupIndices(Config)[Config->OpList.FeatureStageCount] : 0;
  return Result;
}

}}//qor::textshaping