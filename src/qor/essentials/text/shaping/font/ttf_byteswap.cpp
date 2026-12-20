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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_byteswap.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"

namespace qor{ namespace textshaping{

TSbounds TSBeginBounds(TSbyteswap_context *Context, void *Start, void *End)
{
  TSbounds Result;
  Result.Start = Context->BoundsStart;
  Result.End = Context->BoundsEnd;

  Context->BoundsStart = (char *)Start;
  Context->BoundsEnd = (char *)End;

  Context->ErrorInAnyBounds |= Context->ErrorInCurrentBounds;
  Context->ErrorInCurrentBounds = 0;

  return Result;
}

bool TSEndBounds(TSbyteswap_context *Context, TSbounds *Bounds)
{
  Context->BoundsStart = Bounds->Start;
  Context->BoundsEnd = Bounds->End;

  return Context->ErrorInCurrentBounds;
}

bool TSAddressIsMarked(TSbyteswap_context *Context, void *Pointer)
{
  bool Result = 1;

  if(!Context->ErrorInCurrentBounds && Pointer)
  {
    if(((char *)Pointer >= Context->BoundsStart) && ((char *)Pointer < Context->BoundsEnd))
    {
      // @Incomplete: Make this table-local.
      char *OnePastHeader = Context->FileBase + sizeof(TS_blob_header);
      size_t Offset = (char *)Pointer - OnePastHeader;

      size_t WordOffset = Offset / 32;
      size_t BitOffset = Offset % 32;

      Result = Context->MarkedBytesBitfield[WordOffset] & (1u << BitOffset);
    }
    else
    {
      Context->ErrorInCurrentBounds = 1;
    }
  }

  return Result;
}

bool TSSpanIsInBounds(TSbyteswap_context *Context, void *Start, void *End)
{
  bool Result = (Start <= End) &&
                    ((char *)Start >= Context->BoundsStart) && ((char *)End <= (char *)Context->BoundsEnd);
  return Result;
}

bool TSUnpackChainedSequenceRuleChecked(TSbyteswap_context *Context, TSchained_sequence_rule *Rule, TSunpacked_chained_sequence_rule *Unpacked)
{
  bool Result = 0;

  if(TSSpanIsInBounds(Context, Rule, Rule + 1))
  {
    size_t BacktrackCount = TSReadU16Unaligned(&Rule->BacktrackGlyphCount);
    uint16_t *Backtrack = QOR_PP_TS__POINTER_AFTER(uint16_t, Rule);
    if(TSSpanIsInBounds(Context, Backtrack, Backtrack + BacktrackCount + 1))
    {
      size_t InputCount = TSReadU16Unaligned(&Backtrack[BacktrackCount]);
      uint16_t *Input = Backtrack + BacktrackCount + 1;
      if(InputCount &&
         TSSpanIsInBounds(Context, Input, Input + InputCount))
      {
        size_t LookaheadCount = TSReadU16Unaligned(&Input[InputCount - 1]);
        uint16_t *Lookahead = Input + InputCount;
        if(TSSpanIsInBounds(Context, Lookahead, Lookahead + LookaheadCount + 1))
        {
          size_t RecordCount = TSReadU16Unaligned(&Lookahead[LookaheadCount]);
          TSsequence_lookup_record *Records = (TSsequence_lookup_record *)(Lookahead + LookaheadCount + 1);
          if(TSSpanIsInBounds(Context, Records, Records + RecordCount))
          {
            Unpacked->BacktrackCount = (uint16_t)BacktrackCount;
            Unpacked->Backtrack = Backtrack;
            Unpacked->InputCount = (uint16_t)InputCount;
            Unpacked->Input = Input;
            Unpacked->LookaheadCount = (uint16_t)LookaheadCount;
            Unpacked->Lookahead = Lookahead;
            Unpacked->RecordCount = (uint16_t)RecordCount;
            Unpacked->Records = Records;

            Result = 1;
          }
        }
      }
    }
  }

  return Result;
}

TScheck_and_mark_region_result_flags TSCheckAndMarkRegion(TSbyteswap_context *Context, void *Start, void *End)
{
  TScheck_and_mark_region_result_flags Result = 0;

  if(!Context->ErrorInCurrentBounds)
  {
    if(((char *)Start <= (char *)End) &&
       ((char *)Start >= Context->BoundsStart) && ((char *)End <= (char *)Context->BoundsEnd))
    {
      Result |= QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS;

      // @Incomplete: Make this table-local.
      char *OnePastHeader = Context->FileBase + sizeof(TS_blob_header);
      size_t StartOffset = (char *)Start - OnePastHeader;
      size_t EndOffset = (char *)End - OnePastHeader;

      size_t StartWordOffset = StartOffset / 32;
      size_t StartWordBitOffset = StartOffset % 32;
      size_t OnePastLastWordOffset = ((EndOffset - 1) / 32) + 1;
      size_t EndWordBitOffset = EndOffset % 32;

      // We expect the whole range to be either fully marked or fully unmarked.
      uint32_t ExpectedBitsMask = (Context->MarkedBytesBitfield[StartWordOffset] & (1u << StartWordBitOffset)) ? 0xFFFFFFFFu : 0;

      uint32_t StartWordMask = 0xFFFFFFFFu << StartWordBitOffset;
      uint32_t EndWordMask = 0xFFFFFFFFu;
      if(EndWordBitOffset)
      {
        EndWordMask >>= 32 - EndWordBitOffset;
      }

      for(size_t WordOffset = StartWordOffset;
          WordOffset < OnePastLastWordOffset;
          ++WordOffset)
      {
        uint32_t UnexpectedBits = Context->MarkedBytesBitfield[WordOffset] ^ ExpectedBitsMask;
        if(WordOffset == StartWordOffset)
        {
          UnexpectedBits &= StartWordMask;
        }
        if((WordOffset + 1) == OnePastLastWordOffset)
        {
          UnexpectedBits &= EndWordMask;
        }

        if(UnexpectedBits)
        {
          Context->ErrorInCurrentBounds = 1;

          break;
        }
      }

      if(!Context->ErrorInCurrentBounds & !ExpectedBitsMask)
      {
        // All good. We can mark.
        Result |= QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP;

        for(size_t WordOffset = StartWordOffset;
            WordOffset < OnePastLastWordOffset;
            ++WordOffset)
        {
          uint32_t Mask = 0xFFFFFFFFu;
          if(WordOffset == StartWordOffset)
          {
            Mask &= StartWordMask;
          }
          if((WordOffset + 1) == OnePastLastWordOffset)
          {
            Mask &= EndWordMask;
          }

          Context->MarkedBytesBitfield[WordOffset] |= Mask;
        }
      }
    }
    else
    {
      Context->ErrorInCurrentBounds = 1;
    }
  }

  return Result;
}

bool TSMarkOkToReadContext(TSbyteswap_context *Context, void *Pointer, size_t Size)
{
  TScheck_and_mark_region_result_flags Flags = TSCheckAndMarkRegion(Context, Pointer, (char *)Pointer + Size);
  if(Flags & QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
  {
    TSMarkOkToRead(Pointer, Size);
  }

  return !Context->ErrorInCurrentBounds;
}

bool TSByteSwapArray16Context(TSbyteswap_context *Context, uint16_t *Array, size_t Count)
{
  TScheck_and_mark_region_result_flags Flags = TSCheckAndMarkRegion(Context, Array, Array + Count);
  if(Flags & QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
  {
    TSByteSwapArray16Unchecked(Array, Count);
  }

  return !Context->ErrorInCurrentBounds;
}

bool TSByteSwapArray32Context(TSbyteswap_context *Context, uint32_t *Array, size_t Count)
{
  TScheck_and_mark_region_result_flags Flags = TSCheckAndMarkRegion(Context, Array, Array + Count);
  if(Flags & QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
  {
    TSByteSwapArray32Unchecked(Array, Count);
  }

  return !Context->ErrorInCurrentBounds;
}

bool TSByteSwap16InPlaceContext(TSbyteswap_context *Context, uint16_t *Pointer, size_t *ByteSwappedValue)
{
  TScheck_and_mark_region_result_flags Flags = TSCheckAndMarkRegion(Context, Pointer, Pointer + 1);
  uint16_t Value = 0;

  if(Flags & QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS)
  {
    Value = TSReadU16Unaligned(Pointer);

    if(Flags & QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
    {
      Value = TSByteSwap16(Value);

      TSWriteU16Unaligned(Pointer, Value);
    }
  }

  if(ByteSwappedValue)
  {
    *ByteSwappedValue = Value;
  }

  return !Context->ErrorInCurrentBounds;
}

bool TSByteSwap32InPlaceContext(TSbyteswap_context *Context, uint32_t *Pointer, size_t *ByteSwappedValue)
{
  TScheck_and_mark_region_result_flags Flags = TSCheckAndMarkRegion(Context, Pointer, Pointer + 1);
  uint32_t Value = 0;

  if(Flags & QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS)
  {
    Value = TSReadU32Unaligned(Pointer);

    if(Flags & QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
    {
      Value = TSByteSwap32(Value);

      TSWriteU32Unaligned(Pointer, Value);
    }
  }

  if(ByteSwappedValue)
  {
    *ByteSwappedValue = Value;
  }

  return !Context->ErrorInCurrentBounds;
}

}}//qor::textshaping