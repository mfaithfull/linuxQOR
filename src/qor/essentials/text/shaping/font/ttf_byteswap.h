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

typedef struct TSbyteswap_context
{
  char *FileBase;
  char *FileEnd;

  uint32_t *MarkedBytesBitfield; // [IDIV_ROUND_UP(FileEnd - FileBase, 32) * sizeof(uint32_t)]

  char *BoundsStart;
  char *BoundsEnd;

  bool ErrorInCurrentBounds;
  bool ErrorInAnyBounds;
} TSbyteswap_context;

typedef struct TSbounds
{
  char *Start;
  char *End;
} TSbounds;

TSbounds TSBeginBounds(TSbyteswap_context *Context, void *Start, void *End);

bool TSEndBounds(TSbyteswap_context *Context, TSbounds *Bounds);

typedef uint32_t TScheck_and_mark_region_result_flags;
enum TScheck_and_mark_region_result_flags_enum
{
  QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_NONE = 0,
  QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_IN_BOUNDS = 1,
  QOR_PP_TS__CHECK_AND_MARK_REGION_RESULT_FLAG_NEEDS_BYTESWAP = 2,
};

bool TSAddressIsMarked(TSbyteswap_context *Context, void *Pointer);

bool TSSpanIsInBounds(TSbyteswap_context *Context, void *Start, void *End);

bool TSUnpackChainedSequenceRuleChecked(TSbyteswap_context *Context, TSchained_sequence_rule *Rule, TSunpacked_chained_sequence_rule *Unpacked);

TScheck_and_mark_region_result_flags TSCheckAndMarkRegion(TSbyteswap_context *Context, void *Start, void *End);

bool TSMarkOkToReadContext(TSbyteswap_context *Context, void *Pointer, size_t Size);

bool TSByteSwapArray16Context(TSbyteswap_context *Context, uint16_t *Array, size_t Count);

bool TSByteSwapArray32Context(TSbyteswap_context *Context, uint32_t *Array, size_t Count);

bool TSByteSwap16InPlaceContext(TSbyteswap_context *Context, uint16_t *Pointer, size_t *ByteSwappedValue);

bool TSByteSwap32InPlaceContext(TSbyteswap_context *Context, uint32_t *Pointer, size_t *ByteSwappedValue);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP