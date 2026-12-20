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

// doc: docs/src/qor/essentials/text/shaping/engine/segmentation.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../engine/context_font.h"
#include "../engine/input_codepoints.h"
#include "../engine/segmentation.h"

namespace qor{ namespace textshaping{

void kbts__UpdateBreaks(kbts_shape_context *Context)
{
  if(!Context->Error &&
     !(Context->Flags & KBTS__CONTEXT_FLAG_MANUAL_SEGMENTATION))
  {
    kbts_break Break;
    while(kbts_Break(&Context->BreakState, &Break))
    {
      // Strictly speaking, we do not need all of the flags, but we record them all anyway so we can expose them to the user.
      kbts_un BreakPosition = (kbts_u32)Break.Position + Context->BreakStartIndex;
      kbts__shape_codepoint *InputCodepoint = kbts__InputCodepoint(Context, BreakPosition, 1);

      if(Break.Flags & KBTS_BREAK_FLAG_LINE_HARD)
      {
        Context->LastLineBreakIndex = (kbts_u32)BreakPosition;
      }

      if(Break.Flags & KBTS_BREAK_FLAG_GRAPHEME)
      {
        // Try fonts, potentially break run.
        kbts__context_font_info *MatchFontInfo = 0;
        kbts_shape_context_flags ShapeContextFlags = Context->PublicFlags;

        kbts__context_font_block_header *Header;
        kbts_un FontIndex;
        kbts_un FontIndexInc;
        if(!(ShapeContextFlags & KBTS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP))
        {
          Header = Context->FontBlockSentinel.Prev;
          FontIndex = Context->FontCount - 1;
          FontIndexInc = ~(kbts_un)0;
        }
        else
        {
          Header = Context->FontBlockSentinel.Next;
          FontIndex = 0;
          FontIndexInc = 1;
        }

        KBTS__FOR(Iter, 0, Context->FontCount)
        {
          kbts__context_font_block *Block = (kbts__context_font_block *)Header;
          kbts__context_font_info *FontInfo = &Block->Fonts[FontIndex & (KBTS__CONTEXT_FONTS_PER_BLOCK - 1)].Info;

          kbts_font_coverage_test CoverageTest;
          kbts_FontCoverageTestBegin(&CoverageTest, FontInfo->Font);

          kbts_shape_codepoint_iterator It = kbts__InputCodepointIterator(Context, Context->LastGraphemeBreakIndex, BreakPosition);

          while(kbts__NextInputCodepoint(&It, 0))
          {
            kbts_FontCoverageTestCodepoint(&CoverageTest, It.Codepoint->Codepoint);
          }

          kbts_FontCoverageTestEnd(&CoverageTest);

          if(!CoverageTest.Error)
          {
            MatchFontInfo = FontInfo;

            break;
          }
          else if(!MatchFontInfo)
          {
            // If we don't match any font, at least use the first one.
            MatchFontInfo = FontInfo;
          }

          FontIndex += FontIndexInc;
        }

        // There are two cases in which LastGraphemeBreak can be 0:
        // - Either we immediately run out of memory in __InputCodepoint(), in which case we never set the LastGraphemeBreak,
        //   (This case should be handled by the context error check above.)
        // - Or the user tries to shape 0 codepoints, either because ShapeUtf8() found invalid codepoints or through normal use.
        if(Context->LastGraphemeBreak)
        {
          Context->LastGraphemeBreak->FontInfo = kbts__InternContextFontInfo(Context, MatchFontInfo);
        }
        Context->LastGraphemeBreak = InputCodepoint;
        Context->LastGraphemeBreakIndex = (kbts_u32)BreakPosition;
      }

      if(InputCodepoint)
      {
        InputCodepoint->BreakFlags |= Break.Flags;
        if(Break.Flags & KBTS_BREAK_FLAG_SCRIPT)
        {
          InputCodepoint->Script = Break.Script;
        }
        if(Break.Flags & KBTS_BREAK_FLAG_DIRECTION)
        {
          InputCodepoint->Direction = Break.Direction;
        }
        if(Break.Flags & KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION)
        {
          InputCodepoint->ParagraphDirection = Break.ParagraphDirection;
        }
      }
    }
  }
}

void kbts_ShapeBeginManualRuns(kbts_shape_context *Context)
{
  if(!Context->Error)
  {
    if(Context->InputCodepointCount > 0)
    {
      kbts_BreakEnd(&Context->BreakState);
      kbts__UpdateBreaks(Context);
    }

    Context->Flags |= KBTS__CONTEXT_FLAG_MANUAL_SEGMENTATION;
  }
}

void kbts_ShapeNextManualRun(kbts_shape_context *Context, kbts_direction Direction, kbts_script Script)
{
  if(!Context->Error &&
     (Context->Flags & KBTS__CONTEXT_FLAG_MANUAL_SEGMENTATION))
  {
    Context->Flags |= KBTS__CONTEXT_FLAG_START_OF_MANUAL_RUN | KBTS__CONTEXT_FLAG_USE_MANUAL_BREAK_INFO;

    Context->ManualRunDirection = Direction;
    Context->ManualRunScript = Script;
  }
}

void kbts_ShapeEndManualRuns(kbts_shape_context *Context)
{
  if(!Context->Error &&
     (Context->Flags & KBTS__CONTEXT_FLAG_MANUAL_SEGMENTATION))
  {
    Context->Flags &= ~KBTS__CONTEXT_FLAG_MANUAL_SEGMENTATION;

    if(Context->InputCodepointCount > 0)
    {
      kbts_BreakBegin(&Context->BreakState, Context->ParagraphDirection, KBTS_JAPANESE_LINE_BREAK_STYLE_NORMAL, 0);
      Context->BreakStartIndex = (kbts_u32)Context->InputCodepointCount;
    }
  }
}

void kbts_ShapeManualBreak(kbts_shape_context *Context)
{
  kbts_ShapeBeginManualRuns(Context);
  Context->Flags |= KBTS__CONTEXT_FLAG_START_OF_MANUAL_RUN;
  kbts_ShapeEndManualRuns(Context);
}

}}//qor::textshaping