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

// doc: docs/src/qor/essentials/text/shaping/engine/run_driver.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../core/allocator.h"
#include "../engine/input_codepoints.h"
#include "../engine/shape_direct.h"
#include "../engine/shape_run.h"
#include "../engine/config_cache.h"
#include "../engine/run_driver.h"

namespace qor{ namespace textshaping{

int kbts__ShapeRun(kbts_shape_context *Context, kbts_run *Run, int Version)
{
  int Result = 0;

  if(!Context->Error &&
     !Context->DoneShapingRuns)
  {
    kbts__interned_context_font_info *RunFontInfo = Context->RunFontInfo;
    kbts_script RunScript = Context->RunScript;
    kbts_direction RunParagraphDirection = Context->RunParagraphDirection;
    kbts_direction RunDirection = Context->RunDirection;
    kbts_language Language = Context->Language;
    kbts_shape_config *ShapeConfig = 0;

    Run->Flags = 0;

    kbts_ClearActiveGlyphs(&Context->GlyphStorage);

    int Initialized = 1;

    if(!Context->RunCodepointIterator.Context)
    {
      Context->RunCodepointIterator = kbts__InputCodepointIterator(Context, 0, Context->InputCodepointCount);
      Initialized = 0;
    }

    kbts_shape_codepoint_iterator *It = &Context->RunCodepointIterator;

    if(kbts_ShapeCodepointIteratorIsValid(It))
    {
      int InputCodepointIndex = 0;
      while(kbts__NextInputCodepoint(It, &InputCodepointIndex))
      {
        kbts__shape_codepoint *InputCodepoint = It->Codepoint;

        // Resolve neutral directions.
        if((InputCodepoint->BreakFlags & KBTS_BREAK_FLAG_DIRECTION) &&
           (InputCodepoint->Direction == KBTS_DIRECTION_DONT_KNOW))
        {
          InputCodepoint->Direction = RunParagraphDirection;
        }

        int First = !Result;
        Result = 1;

        kbts__interned_context_font_info *CodepointFontInfo = InputCodepoint->FontInfo;
        kbts_script CodepointScript = InputCodepoint->Script;
        kbts_direction CodepointDirection = InputCodepoint->Direction;
        kbts_direction CodepointParagraphDirection = InputCodepoint->ParagraphDirection;
        kbts_break_flags CodepointBreakFlags = InputCodepoint->BreakFlags;

        int NewLine = !First && (CodepointBreakFlags & (KBTS_BREAK_FLAG_LINE_HARD | KBTS_BREAK_FLAG_MANUAL));

        if(First)
        {
          Run->Flags = CodepointBreakFlags;

          if(CodepointBreakFlags & KBTS_BREAK_FLAG_LINE_HARD)
          {
            kbts__BeginParagraph(Context);
            RunFontInfo = Context->RunFontInfo;
            RunScript = 0;
            RunDirection = 0;

            // If we see a bunch of whitespace at the beginning of a paragraph,
            // we want to merge with the first actual text that shows up.
            Initialized = 0;
          }
        }

        if((CodepointFontInfo && (CodepointFontInfo != RunFontInfo)) ||
           (CodepointScript && (CodepointScript != RunScript)) ||
           (CodepointDirection && (CodepointDirection != RunDirection)) ||
           (CodepointParagraphDirection && (CodepointParagraphDirection != RunParagraphDirection)) ||
           NewLine)
        {
          if(CodepointFontInfo)
          {
            Context->RunFontInfo = CodepointFontInfo;
          }
          if(CodepointScript)
          {
            Context->RunScript = CodepointScript;
          }
          if(CodepointDirection)
          {
            Context->RunDirection = CodepointDirection;
          }
          if(CodepointParagraphDirection)
          {
            Context->RunParagraphDirection = CodepointParagraphDirection;
          }

          if(Initialized || NewLine)
          {
            // Rewind the current codepoint.
            // We could also try to peek the codepoint before advancing, but this seems fine.
            if(!It->CodepointIndex)
            {
              It->BlockIndex -= 1;
              It->CodepointIndex = (1u << (It->BlockIndex + KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB)) - 1;
            }
            else
            {
              It->CodepointIndex -= 1;
            }

            It->FlatCodepointIndex -= 1;

            goto FoundBreak;
          }
          else
          {
            // Initialize and keep matching.
            RunFontInfo = Context->RunFontInfo;
            RunScript = Context->RunScript;
            RunDirection = Context->RunDirection;
            RunParagraphDirection = Context->RunParagraphDirection;

            // Initialize the shape_config now, before pushing glyphs.
            ShapeConfig = kbts__FindOrCreateShapeConfig(Context, RunFontInfo, RunScript, Language);

            kbts_glyph_config *GlyphConfig = kbts__FindOrCreateGlyphConfig(Context, ShapeConfig, InputCodepoint->FeatureOverrides, InputCodepoint->FeatureOverrideCount);
            kbts_PushGlyph(&Context->GlyphStorage, RunFontInfo->Font, InputCodepoint->Codepoint, GlyphConfig, InputCodepointIndex);

            Initialized = 1;
          }
        }
        else
        {
          if(!ShapeConfig)
          {
            // This is an exceptional case, but it can happen when we detect no script.
            ShapeConfig = kbts__FindOrCreateShapeConfig(Context, RunFontInfo, RunScript, Language);

            Initialized = 1;
          }

          kbts_glyph_config *GlyphConfig = kbts__FindOrCreateGlyphConfig(Context, ShapeConfig, InputCodepoint->FeatureOverrides, InputCodepoint->FeatureOverrideCount);
          kbts_PushGlyph(&Context->GlyphStorage, RunFontInfo->Font, InputCodepoint->Codepoint, GlyphConfig, InputCodepointIndex);
        }
      }

      FoundBreak:;

      if(Result)
      {
        if(!RunDirection)
        {
          RunDirection = KBTS_DIRECTION_LTR;

          kbts__script_properties *ScriptProperties = &kbts__ScriptProperties[RunScript];
          kbts_shaper ScriptShaper = ScriptProperties->Shaper;
          if((ScriptShaper == KBTS_SHAPER_ARABIC) ||
             (ScriptShaper == KBTS_SHAPER_HEBREW))
          {
            RunDirection = KBTS_DIRECTION_RTL;
          }
        }

        // @Memory: Store this alongside the shape_config!
        kbts_un ScratchpadSize = kbts_SizeOfShapeScratchpad(ShapeConfig);
        // D4: non-QOR allocation. Scratchpad memory pushed via the scratch
        // arena (its allocator defaults to kbts__DefaultAllocator); see
        // shaping/status.md.
        kbts_shape_scratchpad *Scratchpad = kbts_PlaceShapeScratchpad(ShapeConfig, kbts__PushSize(&Context->ScratchArena, ScratchpadSize, 8), kbts__ArenaAllocator, &Context->ScratchArena);

        if(!RunFontInfo->VariationVectorNormalized)
        {
          int AxisCount;
          kbts_GetVariationInfo(RunFontInfo->Font, &AxisCount, 0);
          // D4: non-QOR allocation. The normalized variation vector pushed via
          // the scratch arena (its allocator defaults to kbts__DefaultAllocator);
          // see shaping/status.md.
          RunFontInfo->VariationVectorNormalized = kbts__PushArray(&Context->ScratchArena, kbts_s16, AxisCount);
          if(!RunFontInfo->VariationVectorNormalized)
          {
            Context->Error |= KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

            return 0;
          }

          kbts_NormalizeVariationVector(RunFontInfo->Font, RunFontInfo->VariationVector, RunFontInfo->VariationVectorNormalized);
        }

        kbts__ShapeDirect(Scratchpad, &Context->GlyphStorage, RunDirection, RunFontInfo->VariationVectorNormalized);

        if(Scratchpad->Error)
        {
          Context->Error = Scratchpad->Error;
        }
      }
    }
    else
    {
      kbts__shape_codepoint *OnePastLast = kbts__InputCodepoint(Context, Context->InputCodepointCount, 1);
      if(OnePastLast)
      {
        if(OnePastLast->BreakFlags & KBTS_BREAK_FLAG_LINE_HARD)
        {
          // Signal the terminating line break with a 0-sized run.
          Run->Flags = OnePastLast->BreakFlags;

          Result = 1;
        }
      }

      Context->DoneShapingRuns = 1;
    }

    if(Result)
    {
      Run->Font = RunFontInfo->Font;
      Run->Script = RunScript;
      Run->ParagraphDirection = RunParagraphDirection;
      Run->Direction = RunDirection;
      Run->Glyphs = kbts_ActiveGlyphIterator(&Context->GlyphStorage);

      if(Version >= 2)
      {
        kbts_run2 *Run2 = (kbts_run2 *)Run;

        Run2->VariationVector = RunFontInfo->VariationVector;
      }
    }
  }

  return Result;
}

int kbts_ShapeRun(kbts_shape_context *Context, kbts_run *Run)
{
  return kbts__ShapeRun(Context, Run, 1);
}

int kbts_ShapeRun2(kbts_shape_context *Context, kbts_run2 *Run)
{
  return kbts__ShapeRun(Context, (kbts_run *)Run, 2);
}

}}//qor::textshaping