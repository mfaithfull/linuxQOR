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

kbts__bounds kbts__BeginBounds(kbts__byteswap_context *Context, void *Start, void *End);

kbts_b32 kbts__EndBounds(kbts__byteswap_context *Context, kbts__bounds *Bounds);

typedef kbts_u32 kbts__check_and_mark_region_result_flags;
enum kbts__check_and_mark_region_result_flags_enum
{
  KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NONE = 0,
  KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS = 1,
  KBTS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP = 2,
};

kbts_b32 kbts__AddressIsMarked(kbts__byteswap_context *Context, void *Pointer);

kbts_b32 kbts__SpanIsInBounds(kbts__byteswap_context *Context, void *Start, void *End);

kbts_b32 kbts__UnpackChainedSequenceRuleChecked(kbts__byteswap_context *Context, kbts__chained_sequence_rule *Rule, kbts__unpacked_chained_sequence_rule *Unpacked);

kbts__check_and_mark_region_result_flags kbts__CheckAndMarkRegion(kbts__byteswap_context *Context, void *Start, void *End);

kbts_b32 kbts__MarkOkToReadContext(kbts__byteswap_context *Context, void *Pointer, kbts_un Size);

kbts_b32 kbts__ByteSwapArray16Context(kbts__byteswap_context *Context, kbts_u16 *Array, kbts_un Count);

kbts_b32 kbts__ByteSwapArray32Context(kbts__byteswap_context *Context, kbts_u32 *Array, kbts_un Count);

kbts_b32 kbts__ByteSwap16InPlaceContext(kbts__byteswap_context *Context, kbts_u16 *Pointer, kbts_un *ByteSwappedValue);

kbts_b32 kbts__ByteSwap32InPlaceContext(kbts__byteswap_context *Context, kbts_u32 *Pointer, kbts_un *ByteSwappedValue);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP