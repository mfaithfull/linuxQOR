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

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE

namespace qor{ namespace textshaping{

static kbts__op_list *kbts__ShaperOpLists[KBTS_SHAPER_COUNT] = {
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

typedef struct kbts__gsub_frame
{
  kbts_glyph *InputGlyph;
  // This isn't really an index into anything, per se.
  // It is just an offset that allows reordering for ShapeState->LookupOnePastLastGlyph.
  kbts_u32 StartIndex;

  kbts_u16 LookupIndex;
  kbts_u16 SubtableIndex;

  // Defined for nested lookups.
  kbts__sequence_lookup_record *Records;
  kbts_u16 RecordCount;
  kbts_u16 RecordIndex;
} kbts__gsub_frame;

typedef struct kbts__pointer_bump_allocator
{
  kbts_uptr At;
} kbts__pointer_bump_allocator;

static kbts__pointer_bump_allocator kbts__PointerBumpAllocator(void *Pointer)
{
  kbts__pointer_bump_allocator Result;
  Result.At = (kbts_uptr)Pointer;
  return Result;
}

static void *kbts__PointerPush(kbts__pointer_bump_allocator *Alloc, kbts_un Size, kbts_un Align)
{
  kbts_uptr Aligned = (Alloc->At + (Align - 1)) & ~(Align - 1);
  Alloc->At = Aligned + Size;

  void *Result = (void *)Aligned;
  return Result;
}
#define kbts__PointerPushType(Pointer, Type) (Type *)kbts__PointerPush((Pointer), sizeof(Type), std::alignment_of<Type>::value)
#define kbts__PointerPushArray(Pointer, Type, Count) (Type *)kbts__PointerPush((Pointer), sizeof(Type) * (Count), std::alignment_of<Type>::value)

qor_pp_forceinline kbts_un kbts__GsubSequentialLookupCount(kbts_shape_config *Config)
{
  kbts_un Result = Config ? kbts__shape_config_FeatureStageFirstLookupIndices(Config)[Config->OpList.FeatureStageCount - 1] : 0;
  return Result;
}

qor_pp_forceinline kbts_un kbts__SequentialLookupCount(kbts_shape_config *Config)
{
  kbts_un Result = Config ? kbts__shape_config_FeatureStageFirstLookupIndices(Config)[Config->OpList.FeatureStageCount] : 0;
  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE
