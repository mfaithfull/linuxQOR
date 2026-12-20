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

typedef struct TScover_glyph_result
{
  int Valid;
  uint32_t Index;
} TScover_glyph_result;

int TSLookupBeginsWithCoverage(TS_shaping_table ShapingTable, uint16_t LookupType, uint16_t Format);

int TSGsubLookupBeginsWithCoverage(uint16_t LookupType, uint16_t Format);

int TSGposLookupBeginsWithCoverage(uint16_t LookupType, uint16_t Format);

void TSByteSwapFeature(TSbyteswap_context *Context, size_t OnePastLastLookupIndex, TSfeature *Feature);

void TSByteSwapGsubGposCommon(TSbyteswap_context *Context, TSgsub_gpos *Header);

bool TSByteSwapLookup(TSbyteswap_context *Context, TSlookup *Lookup);

#define QOR_PP_TS__DLLIST_REMOVE(Node) do {(Node)->Prev->Next = (Node)->Next; (Node)->Next->Prev = (Node)->Prev;} while(0)
#define QOR_PP_TS__DLLIST_INSERT_BEFORE(A, B) do{(A)->Next = (B); (A)->Prev = (B)->Prev; (A)->Prev->Next = (A)->Next->Prev = (A);} while(0)
#define QOR_PP_TS__DLLIST_INSERT_AFTER(A, B) do{(A)->Prev = (B); (A)->Next = (B)->Next; (A)->Prev->Next = (A)->Next->Prev = (A);} while(0)
#define QOR_PP_TS__DLLIST_SENTINEL_INIT(Sentinel) do{(Sentinel)->Prev = (Sentinel)->Next = (Sentinel);} while(0)

void TSByteSwapCoverage(TSbyteswap_context *Context, TScoverage *Coverage);

void TSByteSwapDevice(TSbyteswap_context *Context, TSdevice *Device);

void TSByteSwapAnchor(TSbyteswap_context *Context, TSanchor *Anchor);

void TSByteSwapBaseArray(TSbyteswap_context *Context, uint16_t MarkClassCount, TSbase_array *Array);

TSunpacked_value_record TSByteSwapValueRecord(TSbyteswap_context *Context, void *Parent, uint16_t ValueFormat, uint16_t *Record);

size_t TSDeltaSetIndexMapBytesPerEntry(TSdelta_set_index_map *Map);

size_t TSDeltaSetIndexMapBitsPerInnerIndex(TSdelta_set_index_map *Map);

void TSByteSwapDeltaSetIndexMap(TSbyteswap_context *Context, TSdelta_set_index_map *Map);

void TSByteSwapItemVariationStore(TSbyteswap_context *Context, TSitem_variation_store *Store);

void TSByteSwapMarkArray(TSbyteswap_context *Context, TSmark_array *MarkArray);

void TSByteSwapChainedSequenceRuleSet(TSbyteswap_context *Context, TSchained_sequence_rule_set *Set);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_BYTESWAP_TABLES