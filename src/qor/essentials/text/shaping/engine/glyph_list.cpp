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

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../engine/glyph_list.h"

namespace qor{ namespace textshaping{

void kbts__UnbucketGlyph(kbts_shape_scratchpad *Scratchpad, kbts_glyph *Glyph)
{
  if(Glyph->Bucketed)
  {
    Glyph->Bucketed->SortKey = KBTS__DELETED_SORT_KEY;

    Glyph->Bucketed = 0;
  }
}

kbts_un kbts__IdLookupListIndex(kbts_un GlyphId, kbts_un GlyphCount)
{
  kbts_un Result = KBTS__MIN(GlyphId, GlyphCount);
  return Result;
}

void KBTS__DLLIST_SWAP(kbts_glyph *A, kbts_glyph *B)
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