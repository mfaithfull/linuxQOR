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

// doc: docs/src/qor/essentials/text/shaping/engine/input_codepoints.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../core/allocator.h"
#include "../engine/input_codepoints.h"

namespace qor{ namespace textshaping{

kbts__input_codepoint_index kbts__InputCodepointIndex(kbts_un FlatCodepointIndex)
{
  kbts__input_codepoint_index Result = KBTS__ZERO;

  kbts_un MsbPosition = kbts__MsbPositionOrZero32((kbts_u32)FlatCodepointIndex);
  if(MsbPosition <= KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB)
  {
    Result.BlockIndex = 0;
    Result.CodepointIndex = (kbts_u32)FlatCodepointIndex;
    Result.BlockCodepointCount = 1u << (KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB + 1);
  }
  else
  {
    Result.BlockIndex = (kbts_u32)(MsbPosition - KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB);
    Result.CodepointIndex = (kbts_u32)(FlatCodepointIndex & ~(1ull << MsbPosition));
    Result.BlockCodepointCount = (kbts_u32)(1u << MsbPosition);
  }

  return Result;
}

kbts__shape_codepoint *kbts__InputCodepoint(kbts_shape_context *Context, kbts_un Index, kbts_b32 AllocateIfNeeded)
{
  kbts__shape_codepoint *Result = 0;

  if(!Context->Error)
  {
    kbts__input_codepoint_index InputIndex = kbts__InputCodepointIndex(Index);

    kbts__shape_codepoint *Block = Context->InputBlocks[InputIndex.BlockIndex];
    if(!Block && AllocateIfNeeded)
    {
      // D4: non-QOR allocation. New input blocks allocated via the permanent
      // arena (its allocator defaults to kbts__DefaultAllocator); see shaping/status.md.
      Block = kbts__PushArray(&Context->PermanentArena, kbts__shape_codepoint, InputIndex.BlockCodepointCount);
      if(!Block)
      {
        Context->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;

        return Result;
      }

      Context->InputBlocks[InputIndex.BlockIndex] = Block;
    }

    Result = &Context->InputBlocks[InputIndex.BlockIndex][InputIndex.CodepointIndex];
  }

  return Result;
}

kbts_shape_codepoint_iterator kbts__InputCodepointIterator(kbts_shape_context *Context, kbts_un StartCodepointIndex, kbts_un OnePastLastCodepointIndex)
{
  kbts_shape_codepoint_iterator Result = KBTS__ZERO;

  if(Context &&
     !Context->Error &&
     (OnePastLastCodepointIndex > StartCodepointIndex))
  {
    kbts__input_codepoint_index StartInputIndex = kbts__InputCodepointIndex(StartCodepointIndex);
    kbts__input_codepoint_index OnePastLastInputIndex = kbts__InputCodepointIndex(OnePastLastCodepointIndex);

    Result.Context = Context;
    Result.BlockIndex = StartInputIndex.BlockIndex;
    Result.CodepointIndex = StartInputIndex.CodepointIndex;
    Result.EndBlockIndex = OnePastLastInputIndex.BlockIndex;
    Result.OnePastLastCodepointIndex = OnePastLastInputIndex.CodepointIndex;
    Result.CurrentBlockCodepointCount = (Result.BlockIndex == Result.EndBlockIndex) ? Result.OnePastLastCodepointIndex : StartInputIndex.BlockCodepointCount;
    Result.FlatCodepointIndex = (kbts_u32)StartCodepointIndex;
  }

  return Result;
}

kbts_shape_codepoint_iterator kbts_ShapeCurrentCodepointsIterator(kbts_shape_context *Context)
{
  kbts_shape_codepoint_iterator Result = kbts__InputCodepointIterator(Context, 0, Context->InputCodepointCount);

  return Result;
}

int kbts__NextInputCodepoint(kbts_shape_codepoint_iterator *It, int *CodepointIndex)
{
  int Result = 0;

  if(It->CodepointIndex >= It->CurrentBlockCodepointCount)
  {
    It->BlockIndex += 1;
    It->CodepointIndex = 0;
    It->CurrentBlockCodepointCount = (It->BlockIndex == It->EndBlockIndex) ? It->OnePastLastCodepointIndex : (1u << (It->BlockIndex + KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB));
  }

  if((It->BlockIndex <= It->EndBlockIndex) &&
     (It->CodepointIndex < It->CurrentBlockCodepointCount))
  {
    if(CodepointIndex)
    {
      *CodepointIndex = (int)It->FlatCodepointIndex;
    }

    It->Codepoint = &It->Context->InputBlocks[It->BlockIndex][It->CodepointIndex++];
    It->FlatCodepointIndex += 1;

    Result = 1;
  }

  return Result;
}

int kbts_ShapeCodepointIteratorIsValid(kbts_shape_codepoint_iterator *It)
{
  int Result = It->Context && (It->BlockIndex <= It->EndBlockIndex);
  return Result;
}

void kbts__PublicShapeCodepointFromInternal(kbts_shape_codepoint *Public, kbts__shape_codepoint *Internal)
{
  kbts__interned_context_font_info *FontInfo = Internal->FontInfo;

  Public->Font = FontInfo ? FontInfo->Font : 0;
  Public->FeatureOverrides = Internal->FeatureOverrides;
  Public->FeatureOverrideCount = Internal->FeatureOverrideCount;
  Public->Codepoint = Internal->Codepoint;
  Public->UserId = Internal->UserId;
  Public->BreakFlags = Internal->BreakFlags;
  Public->Script = Internal->Script;
  Public->Direction = Internal->Direction;
  Public->ParagraphDirection = Internal->Direction;
}

int kbts__PublicShapeCodepointFromInternal2(kbts_shape_codepoint2 *Public, kbts__shape_codepoint *Internal)
{
  int Result = 1;

  switch(Public->Size)
  {
  case sizeof(kbts_shape_codepoint2):
  {
    kbts__interned_context_font_info *FontInfo = Internal->FontInfo;

    Public->Font = FontInfo ? FontInfo->Font : 0;
    Public->VariationVector = FontInfo ? FontInfo->VariationVector : 0;
    Public->FeatureOverrides = Internal->FeatureOverrides;
    Public->FeatureOverrideCount = Internal->FeatureOverrideCount;
    Public->Codepoint = Internal->Codepoint;
    Public->UserId = Internal->UserId;
    Public->BreakFlags = Internal->BreakFlags;
    Public->Script = Internal->Script;
    Public->Direction = Internal->Direction;
    Public->ParagraphDirection = Internal->ParagraphDirection;
  } break;

  default: Result = 0; break;
  }

  return Result;
}

int kbts_ShapeCodepointIteratorNext(kbts_shape_codepoint_iterator *It, kbts_shape_codepoint *Codepoint, int *CodepointIndex)
{
  int Result = kbts__NextInputCodepoint(It, CodepointIndex);

  if(Result)
  {
    kbts__PublicShapeCodepointFromInternal(Codepoint, It->Codepoint);
  }

  return Result;
}

int kbts_ShapeCodepointIteratorNext2(kbts_shape_codepoint_iterator *It, kbts_shape_codepoint2 *Codepoint, int *CodepointIndex)
{
  int Result = kbts__NextInputCodepoint(It, CodepointIndex);

  if(Result)
  {
    Result = kbts__PublicShapeCodepointFromInternal2(Codepoint, It->Codepoint);
  }

  return Result;
}

int kbts_ShapeGetShapeCodepoint(kbts_shape_context *Context, int CodepointIndex, kbts_shape_codepoint *Codepoint)
{
  int Result = 0;

  if((CodepointIndex >= 0) &&
     ((kbts_un)CodepointIndex < Context->InputCodepointCount))
  {
    kbts__shape_codepoint *Source = kbts__InputCodepoint(Context, (kbts_un)CodepointIndex, 0);

    if(Source)
    {
      kbts__PublicShapeCodepointFromInternal(Codepoint, Source);
    }
    else
    {
      std::memset(Codepoint, 0, sizeof(*Codepoint));
    }

    Result = 1;
  }

  return Result;
}

int kbts_ShapeGetShapeCodepoint2(kbts_shape_context *Context, int CodepointIndex, kbts_shape_codepoint2 *Codepoint)
{
  int Result = 0;

  if((CodepointIndex >= 0) &&
     ((kbts_un)CodepointIndex < Context->InputCodepointCount))
  {
    kbts__shape_codepoint *Source = kbts__InputCodepoint(Context, (kbts_un)CodepointIndex, 0);

    if(Source)
    {
      Result = kbts__PublicShapeCodepointFromInternal2(Codepoint, Source);
    }
    else
    {
      std::memset(Codepoint, 0, sizeof(*Codepoint));
    }
  }

  return Result;
}

}}//qor::textshaping