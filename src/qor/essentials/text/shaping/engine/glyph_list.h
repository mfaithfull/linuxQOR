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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_list.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_LIST
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_LIST

namespace qor{ namespace textshaping{

static void kbts__UnbucketGlyph(kbts_shape_scratchpad *Scratchpad, kbts_glyph *Glyph)
{
  if(Glyph->Bucketed)
  {
    Glyph->Bucketed->SortKey = KBTS__DELETED_SORT_KEY;

    Glyph->Bucketed = 0;
  }
}

static kbts_un kbts__IdLookupListIndex(kbts_un GlyphId, kbts_un GlyphCount)
{
  kbts_un Result = KBTS__MIN(GlyphId, GlyphCount);
  return Result;
}

#define KBTS__DLLIST_SORT(First, OnePastLast, Member) \
  do \
  { \
    kbts_glyph *DllistSort_First = (First); \
    kbts_glyph *DllistSort_OnePastLast = (OnePastLast); \
    kbts_glyph *DllistSort_OneBeforeFirst = DllistSort_First->Prev; \
    for(kbts_glyph *DllistSort_Forward = DllistSort_First; \
        DllistSort_Forward != DllistSort_OnePastLast; \
        ) \
    { \
      kbts_glyph *DllistSort_Next = DllistSort_Forward->Next; \
      kbts_un DllistSort_Member = DllistSort_Forward->Member; \
      for(kbts_glyph *DllistSort_Backward = DllistSort_Forward; \
          DllistSort_Backward->Prev != DllistSort_OneBeforeFirst; \
          ) \
      { \
        if(DllistSort_Backward->Prev->Member > DllistSort_Member) \
        { \
          KBTS__DLLIST_SWAP(DllistSort_Backward, DllistSort_Backward->Prev); \
        } \
        else \
        { \
          break; \
        } \
      } \
      DllistSort_Forward = DllistSort_Next; \
    } \
  } while(0)

#define KBTS__FOR_GLYPH(Storage, GlyphName) \
  for(kbts_glyph *GlyphName = (Storage)->GlyphSentinel.Next; \
      GlyphName != (kbts_glyph *)&(Storage)->GlyphSentinel; \
      GlyphName = GlyphName->Next)

static void KBTS__DLLIST_SWAP(kbts_glyph *A, kbts_glyph *B)
{
  kbts_glyph *APrev = A->Prev;
  kbts_glyph *ANext = A->Next;
  kbts_glyph *BPrev = B->Prev;
  kbts_glyph *BNext = B->Next;

  A->Prev = (BPrev == A) ? B : BPrev;
  A->Next = (BNext == A) ? B : BNext;
  B->Prev = (APrev == B) ? A : APrev;
  B->Next = (ANext == B) ? A : ANext;

  A->Prev->Next = A->Next->Prev = A;
  B->Prev->Next = B->Next->Prev = B;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_LIST
