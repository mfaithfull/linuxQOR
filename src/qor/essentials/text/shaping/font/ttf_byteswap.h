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

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP
#define QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP

namespace qor{ namespace textshaping{

typedef struct kbts__byteswap_context
{
  char *FileBase;
  char *FileEnd;

  kbts_u32 *MarkedBytesBitfield; // [IDIV_ROUND_UP(FileEnd - FileBase, 32) * sizeof(kbts_u32)]

  char *BoundsStart;
  char *BoundsEnd;

  kbts_b32 ErrorInCurrentBounds;
  kbts_b32 ErrorInAnyBounds;
} kbts__byteswap_context;

typedef struct kbts__bounds
{
  char *Start;
  char *End;
} kbts__bounds;

static kbts__bounds kbts__BeginBounds(kbts__byteswap_context *Context, void *Start, void *End)
{
  kbts__bounds Result;
  Result.Start = Context->BoundsStart;
  Result.End = Context->BoundsEnd;

  Context->BoundsStart = (char *)Start;
  Context->BoundsEnd = (char *)End;

  Context->ErrorInAnyBounds |= Context->ErrorInCurrentBounds;
  Context->ErrorInCurrentBounds = 0;

  return Result;
}

static kbts_b32 kbts__EndBounds(kbts__byteswap_context *Context, kbts__bounds *Bounds)
{
  Context->BoundsStart = Bounds->Start;
  Context->BoundsEnd = Bounds->End;

  return Context->ErrorInCurrentBounds;
}

typedef kbts_u32 kbts__check_and_mark_region_result_flags;
enum kbts__check_and_mark_region_result_flags_enum
{
  KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NONE = 0,
  KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS = 1,
  KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP = 2,
};

static kbts_b32 kbts__AddressIsMarked(kbts__byteswap_context *Context, void *Pointer)
{
  kbts_b32 Result = 1;

  if(!Context->ErrorInCurrentBounds && Pointer)
  {
    if(((char *)Pointer >= Context->BoundsStart) && ((char *)Pointer < Context->BoundsEnd))
    {
      // @Incomplete: Make this table-local.
      char *OnePastHeader = Context->FileBase + sizeof(kbts_blob_header);
      kbts_un Offset = (char *)Pointer - OnePastHeader;

      kbts_un WordOffset = Offset / 32;
      kbts_un BitOffset = Offset % 32;

      Result = Context->MarkedBytesBitfield[WordOffset] & (1u << BitOffset);
    }
    else
    {
      Context->ErrorInCurrentBounds = 1;
    }
  }

  return Result;
}

static kbts_b32 kbts__SpanIsInBounds(kbts__byteswap_context *Context, void *Start, void *End)
{
  kbts_b32 Result = (Start <= End) &&
                    ((char *)Start >= Context->BoundsStart) && ((char *)End <= (char *)Context->BoundsEnd);
  return Result;
}

static kbts_b32 kbts__UnpackChainedSequenceRuleChecked(kbts__byteswap_context *Context, kbts__chained_sequence_rule *Rule, kbts__unpacked_chained_sequence_rule *Unpacked)
{
  kbts_b32 Result = 0;

  if(kbts__SpanIsInBounds(Context, Rule, Rule + 1))
  {
    kbts_un BacktrackCount = kbts__ReadU16Unaligned(&Rule->BacktrackGlyphCount);
    kbts_u16 *Backtrack = KBTS__POINTER_AFTER(kbts_u16, Rule);
    if(kbts__SpanIsInBounds(Context, Backtrack, Backtrack + BacktrackCount + 1))
    {
      kbts_un InputCount = kbts__ReadU16Unaligned(&Backtrack[BacktrackCount]);
      kbts_u16 *Input = Backtrack + BacktrackCount + 1;
      if(InputCount &&
         kbts__SpanIsInBounds(Context, Input, Input + InputCount))
      {
        kbts_un LookaheadCount = kbts__ReadU16Unaligned(&Input[InputCount - 1]);
        kbts_u16 *Lookahead = Input + InputCount;
        if(kbts__SpanIsInBounds(Context, Lookahead, Lookahead + LookaheadCount + 1))
        {
          kbts_un RecordCount = kbts__ReadU16Unaligned(&Lookahead[LookaheadCount]);
          kbts__sequence_lookup_record *Records = (kbts__sequence_lookup_record *)(Lookahead + LookaheadCount + 1);
          if(kbts__SpanIsInBounds(Context, Records, Records + RecordCount))
          {
            Unpacked->BacktrackCount = (kbts_u16)BacktrackCount;
            Unpacked->Backtrack = Backtrack;
            Unpacked->InputCount = (kbts_u16)InputCount;
            Unpacked->Input = Input;
            Unpacked->LookaheadCount = (kbts_u16)LookaheadCount;
            Unpacked->Lookahead = Lookahead;
            Unpacked->RecordCount = (kbts_u16)RecordCount;
            Unpacked->Records = Records;

            Result = 1;
          }
        }
      }
    }
  }

  return Result;
}

static kbts__check_and_mark_region_result_flags kbts__CheckAndMarkRegion(kbts__byteswap_context *Context, void *Start, void *End)
{
  kbts__check_and_mark_region_result_flags Result = 0;

  if(!Context->ErrorInCurrentBounds)
  {
    if(((char *)Start <= (char *)End) &&
       ((char *)Start >= Context->BoundsStart) && ((char *)End <= (char *)Context->BoundsEnd))
    {
      Result |= KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS;

      // @Incomplete: Make this table-local.
      char *OnePastHeader = Context->FileBase + sizeof(kbts_blob_header);
      kbts_un StartOffset = (char *)Start - OnePastHeader;
      kbts_un EndOffset = (char *)End - OnePastHeader;

      kbts_un StartWordOffset = StartOffset / 32;
      kbts_un StartWordBitOffset = StartOffset % 32;
      kbts_un OnePastLastWordOffset = ((EndOffset - 1) / 32) + 1;
      kbts_un EndWordBitOffset = EndOffset % 32;

      // We expect the whole range to be either fully marked or fully unmarked.
      kbts_u32 ExpectedBitsMask = (Context->MarkedBytesBitfield[StartWordOffset] & (1u << StartWordBitOffset)) ? 0xFFFFFFFFu : 0;

      kbts_u32 StartWordMask = 0xFFFFFFFFu << StartWordBitOffset;
      kbts_u32 EndWordMask = 0xFFFFFFFFu;
      if(EndWordBitOffset)
      {
        EndWordMask >>= 32 - EndWordBitOffset;
      }

      for(kbts_un WordOffset = StartWordOffset;
          WordOffset < OnePastLastWordOffset;
          ++WordOffset)
      {
        kbts_u32 UnexpectedBits = Context->MarkedBytesBitfield[WordOffset] ^ ExpectedBitsMask;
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
        Result |= KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP;

        for(kbts_un WordOffset = StartWordOffset;
            WordOffset < OnePastLastWordOffset;
            ++WordOffset)
        {
          kbts_u32 Mask = 0xFFFFFFFFu;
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

static kbts_b32 kbts__MarkOkToReadContext(kbts__byteswap_context *Context, void *Pointer, kbts_un Size)
{
  kbts__check_and_mark_region_result_flags Flags = kbts__CheckAndMarkRegion(Context, Pointer, (char *)Pointer + Size);
  if(Flags & KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
  {
    kbts__MarkOkToRead(Pointer, Size);
  }

  return !Context->ErrorInCurrentBounds;
}

static kbts_b32 kbts__ByteSwapArray16Context(kbts__byteswap_context *Context, kbts_u16 *Array, kbts_un Count)
{
  kbts__check_and_mark_region_result_flags Flags = kbts__CheckAndMarkRegion(Context, Array, Array + Count);
  if(Flags & KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
  {
    kbts__ByteSwapArray16Unchecked(Array, Count);
  }

  return !Context->ErrorInCurrentBounds;
}

static kbts_b32 kbts__ByteSwapArray32Context(kbts__byteswap_context *Context, kbts_u32 *Array, kbts_un Count)
{
  kbts__check_and_mark_region_result_flags Flags = kbts__CheckAndMarkRegion(Context, Array, Array + Count);
  if(Flags & KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
  {
    kbts__ByteSwapArray32Unchecked(Array, Count);
  }

  return !Context->ErrorInCurrentBounds;
}

static kbts_b32 kbts__ByteSwap16InPlaceContext(kbts__byteswap_context *Context, kbts_u16 *Pointer, kbts_un *ByteSwappedValue)
{
  kbts__check_and_mark_region_result_flags Flags = kbts__CheckAndMarkRegion(Context, Pointer, Pointer + 1);
  kbts_u16 Value = 0;

  if(Flags & KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS)
  {
    Value = kbts__ReadU16Unaligned(Pointer);

    if(Flags & KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
    {
      Value = kbts__ByteSwap16(Value);

      kbts__WriteU16Unaligned(Pointer, Value);
    }
  }

  if(ByteSwappedValue)
  {
    *ByteSwappedValue = Value;
  }

  return !Context->ErrorInCurrentBounds;
}

static kbts_b32 kbts__ByteSwap32InPlaceContext(kbts__byteswap_context *Context, kbts_u32 *Pointer, kbts_un *ByteSwappedValue)
{
  kbts__check_and_mark_region_result_flags Flags = kbts__CheckAndMarkRegion(Context, Pointer, Pointer + 1);
  kbts_u32 Value = 0;

  if(Flags & KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS)
  {
    Value = kbts__ReadU32Unaligned(Pointer);

    if(Flags & KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP)
    {
      Value = kbts__ByteSwap32(Value);

      kbts__WriteU32Unaligned(Pointer, Value);
    }
  }

  if(ByteSwappedValue)
  {
    *ByteSwappedValue = Value;
  }

  return !Context->ErrorInCurrentBounds;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP
