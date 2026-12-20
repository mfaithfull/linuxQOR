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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_run.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../engine/context_font.h"
#include "../engine/input_codepoints.h"
#include "../engine/segmentation.h"
#include "../engine/shape_run.h"

namespace qor{ namespace textshaping{

void kbts__BeginParagraph(kbts_shape_context *Context)
{
  kbts__context_font_info *FontInfo = 0;

  if(Context->FontCount)
  {
    kbts_un BlockFontIndex;
    kbts__context_font_block *Block;
    if(!(Context->Flags & KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP))
    {
      Block = (kbts__context_font_block *)Context->FontBlockSentinel.Prev;
      BlockFontIndex = (Context->FontCount - 1) & (KBTS__CONTEXT_FONTS_PER_BLOCK - 1);
    }
    else
    {
      Block = (kbts__context_font_block *)Context->FontBlockSentinel.Next;
      BlockFontIndex = 0;
    }

    kbts__context_font *MainFont = &Block->Fonts[BlockFontIndex];

    FontInfo = &MainFont->Info;
  }

  Context->RunFontInfo = kbts__InternContextFontInfo(Context, FontInfo);
  Context->RunScript = 0;
  Context->RunParagraphDirection = 0;
  Context->RunDirection = 0;
}

void kbts_ShapeEnd(kbts_shape_context *Context)
{
  if(!Context->Error)
  {
    // We check the break flags of the one-past-last codepoint, so reset it here.
    kbts__shape_codepoint *OnePastLastCodepoint = kbts__InputCodepoint(Context, Context->InputCodepointCount, 1);
    if(OnePastLastCodepoint)
    {
      std::memset(OnePastLastCodepoint, 0, sizeof(*OnePastLastCodepoint));
    }

    kbts_BreakEnd(&Context->BreakState);
    kbts__UpdateBreaks(Context);

    Context->RunCodepointIterator.Context = 0;
    Context->DoneShapingRuns = 0;

    kbts__BeginParagraph(Context);
  }
}

}}//qor::textshaping