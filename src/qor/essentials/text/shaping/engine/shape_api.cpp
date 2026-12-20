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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_api.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../core/allocator.h"
#include "../engine/shape_api.h"

namespace qor{ namespace textshaping{

kbts_shape_error kbts_ShapeError(kbts_shape_context *Context)
{
  kbts_shape_error Result = Context->Error;
  return Result;
}

void kbts_ShapeBegin(kbts_shape_context *Context, kbts_direction ParagraphDirection, kbts_language Language)
{
  if(!Context->Error)
  {
    kbts__ClearArena(&Context->ScratchArena);

    for(kbts__context_font_block_header *Header = Context->FontBlockSentinel.Next;
        Header != &Context->FontBlockSentinel;
        Header = Header->Next)
    {
      kbts__context_font_block *Block = (kbts__context_font_block *)Header;

      KBTS__FOR(FontIndex, 0, KBTS__CONTEXT_FONTS_PER_BLOCK)
      {
        Block->Fonts[FontIndex].Info.Interned = 0;
      }
    }

    kbts_ClearActiveGlyphs(&Context->GlyphStorage);

    Context->BreakStartIndex = 0;

    // Scratch features persist across frames. Don't reset ScratchFeatureOverrideCount.
    Context->CurrentFeatureOverrides = 0;
    Context->CurrentFeatureOverrideCount = 0;
    Context->Flags |= KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY;

    Context->ParagraphDirection = ParagraphDirection;
    Context->Language = Language;

    Context->InputCodepointCount = 0;
    Context->NextUserId = 0;
    Context->LastGraphemeBreak = 0;
    Context->LastLineBreakIndex = 0;
    Context->RunFontInfo = 0;
    Context->RunScript = 0;
    Context->RunDirection = 0;

    kbts_BreakBegin(&Context->BreakState, ParagraphDirection, KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL, 0);
  }
}

}}//qor::textshaping