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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_input.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../core/allocator.h"
#include "../engine/input_codepoints.h"
#include "../engine/segmentation.h"
#include "../engine/shape_input.h"

namespace qor{ namespace textshaping{

void kbts_ShapeCodepointWithUserId(kbts_shape_context *Context, int Codepoint, int UserId)
{
  if(!Context->Error)
  {
    if(Context->Flags & KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY)
    {
      kbts_un NewFeatureOverrideCount = Context->ScratchFeatureOverrideCount;

      if(Context->ScratchFeatureOverrideCount)
      {
        kbts_feature_override UniqueFeatureOverrides[KBTS_MAX_SIMULTANEOUS_FEATURES];
        kbts_un UniqueFeatureOverrideCount = 0;

        for(kbts_un ScratchFeatureOverrideIndex = Context->ScratchFeatureOverrideCount;
            ScratchFeatureOverrideIndex;
            --ScratchFeatureOverrideIndex)
        {
          kbts_feature_override *ScratchOverride = &Context->ScratchFeatureOverrides[ScratchFeatureOverrideIndex - 1];
          kbts_u32 ScratchTag = ScratchOverride->Tag;

          kbts_b32 Dupe = 0;
          KBTS__FOR(UniqueFeatureOverrideIndex, 0, UniqueFeatureOverrideCount)
          {
            kbts_feature_override *UniqueOverride = &UniqueFeatureOverrides[UniqueFeatureOverrideIndex];

            if(UniqueOverride->Tag == ScratchTag)
            {
              Dupe = 1;
              break;
            }
          }

          if(!Dupe)
          {
            UniqueFeatureOverrides[UniqueFeatureOverrideCount++] = *ScratchOverride;
          }
        }

        // D4: non-QOR allocation. Hoisted feature overrides pushed via the scratch
        // arena (its allocator defaults to kbts__DefaultAllocator); see shaping/status.md.
        kbts_feature_override *Hoisted = kbts__PushArray(&Context->ScratchArena, kbts_feature_override, UniqueFeatureOverrideCount);
        if(!Hoisted)
        {
          Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
          return;
        }
        std::memcpy(Hoisted, Context->ScratchFeatureOverrides, sizeof(*Hoisted) * UniqueFeatureOverrideCount);

        Context->CurrentFeatureOverrides = Hoisted;
        NewFeatureOverrideCount = UniqueFeatureOverrideCount;
      }

      Context->CurrentFeatureOverrideCount = (kbts_u32)NewFeatureOverrideCount;
      Context->Flags &= ~KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY;
    }

    if(Context->Flags & KBTS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY)
    {
      kbts_un NewGlobalVariationCount = 0;

      if(Context->ScratchGlobalVariationCount)
      {
        kbts_variation UniqueVariations[KBTS__MAX_VARIATION_AXIS_COUNT];
        kbts_un UniqueVariationCount = 0;

        for(kbts_un ScratchGlobalVariationIndex = Context->ScratchGlobalVariationCount - 1;
            ScratchGlobalVariationIndex < Context->ScratchGlobalVariationCount;
            --ScratchGlobalVariationIndex)
        {
          kbts_variation *ScratchVariation = &Context->ScratchGlobalVariations[ScratchGlobalVariationIndex];

          kbts_b32 Dupe = 0;
          KBTS__FOR(UniqueVariationIndex, 0, UniqueVariationCount)
          {
            kbts_variation *UniqueVariation = &UniqueVariations[UniqueVariationIndex];

            if(UniqueVariation->Tag == ScratchVariation->Tag)
            {
              Dupe = 1;

              break;
            }
          }

          if(!Dupe)
          {
            UniqueVariations[UniqueVariationCount++] = *ScratchVariation;

            if(UniqueVariationCount >= KBTS__ARRAY_LENGTH(UniqueVariations))
            {
              break;
            }
          }
        }

        // D4: non-QOR allocation. Hoisted global variations pushed via the scratch
        // arena (its allocator defaults to kbts__DefaultAllocator); see shaping/status.md.
        kbts_variation *Hoisted = kbts__PushArray(&Context->ScratchArena, kbts_variation, UniqueVariationCount);
        if(!Hoisted)
        {
          Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
          return;
        }
        std::memcpy(Hoisted, UniqueVariations, sizeof(*UniqueVariations) * UniqueVariationCount);

        Context->CurrentGlobalVariations = Hoisted;
        NewGlobalVariationCount = UniqueVariationCount;
      }

      Context->CurrentGlobalVariationCount = (kbts_u32)NewGlobalVariationCount;
      Context->Flags &= ~KBTS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY;
    }

    { // Add the codepoint.
      kbts_un FlatCodepointIndex = Context->InputCodepointCount;
      kbts__shape_codepoint InputCodepoint = KBTS__ZERO;
      InputCodepoint.Codepoint = Codepoint;
      InputCodepoint.UserId = UserId;
      InputCodepoint.FeatureOverrides = Context->CurrentFeatureOverrides;
      InputCodepoint.FeatureOverrideCount = Context->CurrentFeatureOverrideCount;

      // @Robustness: There is probably a saner way of doing this.
      // When we do a manual break, we may have line breaks go out-of-bounds, and we
      // do not want to lose that information.
      if(FlatCodepointIndex &&
         (FlatCodepointIndex == Context->LastLineBreakIndex))
      {
        InputCodepoint.BreakFlags |= KBTS_BREAK_FLAG_LINE;
      }

      if(Context->Flags & KBTS__CONTEXT_FLAG_START_OF_MANUAL_RUN)
      {
        InputCodepoint.BreakFlags |= KBTS_BREAK_FLAG_MANUAL;

        if(Context->Flags & KBTS__CONTEXT_FLAG_USE_MANUAL_BREAK_INFO)
        {
          InputCodepoint.Direction = Context->ManualRunDirection;
          InputCodepoint.Script = Context->ManualRunScript;
        }

        Context->Flags &= ~KBTS__CONTEXT_FLAG_START_OF_MANUAL_RUN;
      }

      kbts__shape_codepoint *To = kbts__InputCodepoint(Context, FlatCodepointIndex, 1);
      if(To)
      {
        *To = InputCodepoint;
      }

      if(!Context->LastGraphemeBreak)
      {
        Context->LastGraphemeBreak = To;
      }

      Context->InputCodepointCount += 1;
    }

    if(!(Context->Flags & KBTS__CONTEXT_FLAG_MANUAL_SEGMENTATION))
    {
      // Check for breaks.
      kbts_BreakAddCodepoint(&Context->BreakState, Codepoint, 1, 0);

      kbts__UpdateBreaks(Context);
    }
  }
}
void kbts__ShapeCodepoint(kbts_shape_context *Context, int Codepoint, int UserIdIncrement)
{
  int UserId = Context->NextUserId;
  Context->NextUserId += UserIdIncrement;
  kbts_ShapeCodepointWithUserId(Context, Codepoint, UserId);
}
void kbts_ShapeCodepoint(kbts_shape_context *Context, int Codepoint)
{
  if(!Context->Error)
  {
    kbts__ShapeCodepoint(Context, Codepoint, 1);
  }
}

void kbts_ShapeUtf32WithUserId(kbts_shape_context *Context, int *Utf32, int Length, int BaseUserId, int UserIdIncrement)
{
  if(!Context->Error && (Length > 0))
  {
    int UserId = BaseUserId;

    KBTS__FOR(Utf32Index, 0, (kbts_un)Length)
    {
      int Codepoint = Utf32[Utf32Index];
      kbts_ShapeCodepointWithUserId(Context, Codepoint, UserId);

      UserId += UserIdIncrement;
    }
  }
}
void kbts_ShapeUtf32(kbts_shape_context *Context, int *Utf32, int Length)
{
  if(!Context->Error && (Length > 0))
  {
    KBTS__FOR(Utf32Index, 0, (kbts_un)Length)
    {
      int Codepoint = Utf32[Utf32Index];
      kbts_ShapeCodepoint(Context, Codepoint);
    }
  }
}

void kbts_ShapeUtf8WithUserId(kbts_shape_context *Context, const char *Utf8, int Length, int BaseUserId, kbts_user_id_generation_mode UserIdGenerationMode)
{
  if(!Context->Error && (Length > 0))
  {
    const char *At = Utf8;
    const char *End = Utf8 + Length;
    int UserId = BaseUserId;

    int CodepointIncrement = (UserIdGenerationMode == KBTS_USER_ID_GENERATION_MODE_CODEPOINT_INDEX) ? 1 : 0;
    int SourceCharacterMask = (UserIdGenerationMode == KBTS_USER_ID_GENERATION_MODE_SOURCE_INDEX) ? ~0 : 0;

    while(At < End)
    {
      kbts_decode Decode = kbts_DecodeUtf8(At, (kbts_un)(End - At));

      if(Decode.Valid)
      {
        kbts_ShapeCodepointWithUserId(Context, Decode.Codepoint, UserId);

        UserId += CodepointIncrement;
      }

      At += Decode.SourceCharactersConsumed;
      UserId += Decode.SourceCharactersConsumed & SourceCharacterMask;
    }
  }
}
void kbts_ShapeUtf8(kbts_shape_context *Context, const char *Utf8, int Length, kbts_user_id_generation_mode UserIdGenerationMode)
{
  if(!Context->Error && (Length > 0))
  {
    const char *At = Utf8;
    const char *End = Utf8 + Length;
    while(At < End)
    {
      kbts_decode Decode = kbts_DecodeUtf8(At, (kbts_un)(End - At));

      if(Decode.Valid)
      {
        int Increment = 0;
        if(UserIdGenerationMode == KBTS_USER_ID_GENERATION_MODE_CODEPOINT_INDEX)
        {
          Increment = 1;
        }
        else if(UserIdGenerationMode == KBTS_USER_ID_GENERATION_MODE_SOURCE_INDEX)
        {
          Increment = Decode.SourceCharactersConsumed;
        }

        kbts__ShapeCodepoint(Context, Decode.Codepoint, Increment);
      }

      At += Decode.SourceCharactersConsumed;
    }
  }
}

void kbts_ShapePushFeature(kbts_shape_context *Context, kbts_u32 Tag, int Value)
{
  if(!Context->Error)
  {
    if(Context->ScratchFeatureOverrideCount < KBTS__ARRAY_LENGTH(Context->ScratchFeatureOverrides))
    {
      kbts_feature_override *Override = &Context->ScratchFeatureOverrides[Context->ScratchFeatureOverrideCount++];
      Override->Tag = Tag;
      Override->Value = Value;

      Context->Flags |= KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY;
    }
  }
}

int kbts_ShapePopFeature(kbts_shape_context *Context, kbts_u32 Tag)
{
  int Result = 0;

  if(!Context->Error)
  {
    for(kbts_un ScratchFeatureOverrideIndex = Context->ScratchFeatureOverrideCount;
        ScratchFeatureOverrideIndex;
        --ScratchFeatureOverrideIndex)
    {
      kbts_feature_override *Override = &Context->ScratchFeatureOverrides[ScratchFeatureOverrideIndex - 1];

      if(Override->Tag == Tag)
      {
        KBTS__FOR(MoveIndex, ScratchFeatureOverrideIndex, Context->ScratchFeatureOverrideCount)
        {
          Context->ScratchFeatureOverrides[MoveIndex - 1] = Context->ScratchFeatureOverrides[MoveIndex];
        }

        Context->ScratchFeatureOverrideCount -= 1;
        Result = 1;
        Context->Flags |= KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY;

        break;
      }
    }
  }

  return Result;
}

}}//qor::textshaping