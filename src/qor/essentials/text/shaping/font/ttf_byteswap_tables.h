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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_byteswap_tables.md

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_TABLES
#define QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_TABLES

namespace qor{ namespace textshaping{

typedef struct kbts__cover_glyph_result
{
  int Valid;
  kbts_u32 Index;
} kbts__cover_glyph_result;

int kbts__LookupBeginsWithCoverage(kbts_shaping_table ShapingTable, kbts_u16 LookupType, kbts_u16 Format);

int kbts__GsubLookupBeginsWithCoverage(kbts_u16 LookupType, kbts_u16 Format);

int kbts__GposLookupBeginsWithCoverage(kbts_u16 LookupType, kbts_u16 Format);

void kbts__ByteSwapFeature(kbts__byteswap_context *Context, kbts_un OnePastLastLookupIndex, kbts__feature *Feature);

void kbts__ByteSwapGsubGposCommon(kbts__byteswap_context *Context, kbts__gsub_gpos *Header);

kbts_b32 kbts__ByteSwapLookup(kbts__byteswap_context *Context, kbts__lookup *Lookup);

#define KBTS__DLLIST_REMOVE(Node) do {(Node)->Prev->Next = (Node)->Next; (Node)->Next->Prev = (Node)->Prev;} while(0)
#define KBTS__DLLIST_INSERT_BEFORE(A, B) do{(A)->Next = (B); (A)->Prev = (B)->Prev; (A)->Prev->Next = (A)->Next->Prev = (A);} while(0)
#define KBTS__DLLIST_INSERT_AFTER(A, B) do{(A)->Prev = (B); (A)->Next = (B)->Next; (A)->Prev->Next = (A)->Next->Prev = (A);} while(0)
#define KBTS__DLLIST_SENTINEL_INIT(Sentinel) do{(Sentinel)->Prev = (Sentinel)->Next = (Sentinel);} while(0)

void kbts__ByteSwapCoverage(kbts__byteswap_context *Context, kbts__coverage *Coverage);

void kbts__ByteSwapDevice(kbts__byteswap_context *Context, kbts__device *Device);

void kbts__ByteSwapAnchor(kbts__byteswap_context *Context, kbts__anchor *Anchor);

void kbts__ByteSwapBaseArray(kbts__byteswap_context *Context, kbts_u16 MarkClassCount, kbts__base_array *Array);

kbts__unpacked_value_record kbts__ByteSwapValueRecord(kbts__byteswap_context *Context, void *Parent, kbts_u16 ValueFormat, kbts_u16 *Record);

kbts_un kbts__DeltaSetIndexMapBytesPerEntry(kbts__delta_set_index_map *Map);

kbts_un kbts__DeltaSetIndexMapBitsPerInnerIndex(kbts__delta_set_index_map *Map);

void kbts__ByteSwapDeltaSetIndexMap(kbts__byteswap_context *Context, kbts__delta_set_index_map *Map);

void kbts__ByteSwapItemVariationStore(kbts__byteswap_context *Context, kbts__item_variation_store *Store);

void kbts__ByteSwapMarkArray(kbts__byteswap_context *Context, kbts__mark_array *MarkArray);

void kbts__ByteSwapChainedSequenceRuleSet(kbts__byteswap_context *Context, kbts__chained_sequence_rule_set *Set);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_TABLES