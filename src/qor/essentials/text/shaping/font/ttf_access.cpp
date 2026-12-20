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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_access.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"

namespace qor{ namespace textshaping{

TSscript_pointer TSGetScript(TSscript_list *List, size_t Index)
{
  TSscript_record *Records = (TSscript_record *)(List + 1);
  TSscript_record *Record = &Records[Index];

  TSscript_pointer Result;
  Result.Tag = TSReadU32Unaligned(&Record->Tag);
  Result.Script = (TSot_script *)((char *)List + TSReadU16Unaligned(&Record->Offset));

  return Result;
}

TSlangsys *TSGetDefaultLangsys(TSot_script *Script)
{
  TSlangsys *Result = TSReadU16Unaligned(&Script->DefaultLangsysOffset) ? QOR_PP_TS__POINTER_OFFSET(TSlangsys, Script, TSReadU16Unaligned(&Script->DefaultLangsysOffset)) : 0;
  return Result;
}

TSlangsys_pointer TSGetLangsys(TSot_script *Script, size_t Index)
{
  TSlangsys_record *Records = (TSlangsys_record *)(Script + 1);
  TSlangsys_record *Record = &Records[Index];

  TSlangsys_pointer Result;
  Result.Tag = TSReadU32Unaligned(&Record->Tag);
  Result.Langsys = QOR_PP_TS__POINTER_OFFSET(TSlangsys, Script, TSReadU16Unaligned(&Record->Offset));
  return Result;
}

TSfeature_pointer TSGetFeature(TSfeature_list *List, size_t Index)
{
  TSfeature_record *Records = (TSfeature_record *)(List + 1);
  TSfeature_record *Record = &Records[Index];

  TSfeature_pointer Result;
  Result.Tag = TSReadU32Unaligned(&Record->Tag);
  Result.Feature = QOR_PP_TS__POINTER_OFFSET(TSfeature, List, TSReadU16Unaligned(&Record->Offset));
  return Result;
}

TSlookup_list *TSGetLookupList(TSgsub_gpos *GsubGpos)
{
  TSlookup_list *Result = 0;

  if(GsubGpos)
  {
    Result = QOR_PP_TS__POINTER_OFFSET(TSlookup_list, GsubGpos, TSReadU16Unaligned(&GsubGpos->LookupListOffset));
  }

  return Result;
}

TSlookup *TSGetLookup(TSlookup_list *List, size_t Index)
{
  TSlookup *Result = 0;

  if(Index < TSReadU16Unaligned(&List->Count))
  {
    uint16_t *Offsets = QOR_PP_TS__POINTER_AFTER(uint16_t, List);
    Result = QOR_PP_TS__POINTER_OFFSET(TSlookup, List, TSReadU16Unaligned(&Offsets[Index]));
  }

  return Result;
}

TSsequence_rule_set *TSGetSequenceRuleSet(TSsequence_context_1 *Context, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Context + 1);
  uint16_t Offset = TSReadU16Unaligned(&Offsets[Index]);

  TSsequence_rule_set *Result = Offset ? QOR_PP_TS__POINTER_OFFSET(TSsequence_rule_set, Context, Offset) : 0;
  return Result;
}

TSsequence_rule *TSGetSequenceRule(TSsequence_rule_set *Set, size_t Index)
{
  QOR_PP_TS_ASSERT(Index < TSReadU16Unaligned(&Set->Count));
  uint16_t *Offsets = (uint16_t *)(Set + 1);
  TSsequence_rule *Result = QOR_PP_TS__POINTER_OFFSET(TSsequence_rule, Set, TSReadU16Unaligned(&Offsets[Index]));
  return Result;
}

// A single class definition table can be used by multiple lookups, so it is possible
// (and valid) to get an out-of-bounds glyph class.
TSclass_sequence_rule_set *TSGetClassSequenceRuleSet(TSsequence_context_2 *Context, size_t Index)
{
  TSclass_sequence_rule_set *Result = 0;
  if(Index < TSReadU16Unaligned(&Context->ClassSequenceRuleSetCount))
  {
    uint16_t *Offsets = (uint16_t *)(Context + 1);
    uint16_t Offset = TSReadU16Unaligned(&Offsets[Index]);
    Result = Offset ? QOR_PP_TS__POINTER_OFFSET(TSclass_sequence_rule_set, Context, Offset) : 0;
  }
  return Result;
}

TSclass_sequence_rule *TSGetClassSequenceRule(TSclass_sequence_rule_set *Set, size_t Index)
{
  QOR_PP_TS_ASSERT(Index < TSReadU16Unaligned(&Set->Count));
  uint16_t *Offsets = (uint16_t *)(Set + 1);
  TSclass_sequence_rule *Result = QOR_PP_TS__POINTER_OFFSET(TSclass_sequence_rule, Set, TSReadU16Unaligned(&Offsets[Index]));
  return Result;
}

TSchained_sequence_rule_set *TSGetChainedSequenceRuleSet(TSchained_sequence_context_1 *Context, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Context + 1);
  uint16_t Offset = TSReadU16Unaligned(&Offsets[Index]);
  TSchained_sequence_rule_set *Result = Offset ? QOR_PP_TS__POINTER_OFFSET(TSchained_sequence_rule_set, Context, Offset) : 0;
  return Result;
}

TSchained_sequence_rule *TSGetChainedSequenceRule(TSchained_sequence_rule_set *Set, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Set + 1);
  TSchained_sequence_rule *Result = QOR_PP_TS__POINTER_OFFSET(TSchained_sequence_rule, Set, TSReadU16Unaligned(&Offsets[Index]));
  return Result;
}

TSchained_sequence_rule_set *TSGetChainedClassSequenceRuleSet(TSchained_sequence_context_2 *Context, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Context + 1);
  uint16_t Offset = TSReadU16Unaligned(&Offsets[Index]);
  TSchained_sequence_rule_set *Result = Offset ? QOR_PP_TS__POINTER_OFFSET(TSchained_sequence_rule_set, Context, Offset) : 0;
  return Result;
}

TSchained_sequence_rule *TSGetChainedClassSequenceRule(TSchained_sequence_rule_set *Set, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Set + 1);
  TSchained_sequence_rule *Result = QOR_PP_TS__POINTER_OFFSET(TSchained_sequence_rule, Set, TSReadU16Unaligned(&Offsets[Index]));
  return Result;
}

TScmap_subtable_pointer TSGetCmapSubtable(TScmap *Cmap, size_t Index)
{
  TSencoding_record *Records = (TSencoding_record *)(Cmap + 1);
  TSencoding_record *Record = &Records[Index];

  TScmap_subtable_pointer Result;
  Result.PlatformId = TSReadU16Unaligned(&Record->PlatformId);
  Result.EncodingId = TSReadU16Unaligned(&Record->EncodingId);
  Result.Subtable = QOR_PP_TS__POINTER_OFFSET(uint16_t, Cmap, TSReadU32Unaligned(&Record->SubtableOffset));

  return Result;
}

TSsequence *TSGetSequence(TSmultiple_substitution *Subst, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Subst + 1);
  TSsequence *Result = QOR_PP_TS__POINTER_OFFSET(TSsequence, Subst, TSReadU16Unaligned(&Offsets[Index]));
  return Result;
}

TSalternate_set *TSGetAlternateSet(TSalternate_substitution *Subst, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Subst + 1);
  TSalternate_set *Result = QOR_PP_TS__POINTER_OFFSET(TSalternate_set, Subst, TSReadU16Unaligned(&Offsets[Index]));
  return Result;
}

TSligature_set *TSGetLigatureSet(TSligature_substitution *Subst, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Subst + 1);
  TSligature_set *Result = QOR_PP_TS__POINTER_OFFSET(TSligature_set, Subst, TSReadU16Unaligned(&Offsets[Index]));
  return Result;
}

TSligature *TSGetLigature(TSligature_set *Set, size_t Index)
{
  uint16_t *Offsets = (uint16_t *)(Set + 1);
  size_t Offset = TSReadU16Unaligned(&Offsets[Index]);
  TSligature *Result = QOR_PP_TS__POINTER_OFFSET(TSligature, Set, Offset);
  return Result;
}

TSmark_record *TSGetMarkRecord(TSmark_array *Array, size_t Index)
{
  TSmark_record *Records = QOR_PP_TS__POINTER_AFTER(TSmark_record, Array);
  TSmark_record *Result = &Records[Index];
  return Result;
}

TSligature_attach *TSGetLigatureAttach(TSligature_array *Array, size_t Index)
{
  uint16_t *Offsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Array);
  TSligature_attach *Result = QOR_PP_TS__POINTER_OFFSET(TSligature_attach, Array, TSReadU16Unaligned(&Offsets[Index]));
  return Result;
}

TSanchor *TSGetLigatureAttachAnchor(TSmark_to_ligature_attachment *Adjust, TSligature_attach *Attach, uint16_t MarkClass, size_t ComponentIndex)
{
  uint16_t *Offsets = QOR_PP_TS__POINTER_AFTER(uint16_t, Attach);
  size_t Adjust_MarkClassCount = TSReadU16Unaligned(&Adjust->MarkClassCount);
  uint16_t Offset = TSReadU16Unaligned(&Offsets[ComponentIndex * Adjust_MarkClassCount + MarkClass]);

  TSanchor *Result = 0;
  if(Offset)
  {
    Result = QOR_PP_TS__POINTER_OFFSET(TSanchor, Attach, Offset);
  }

  return Result;
}

void TSResolveAnchorXy(TS_shape_scratchpad *Scratchpad, TSanchor *Anchor, int32_t *X_, int32_t *Y_)
{
  int32_t X = TSReadS16Unaligned(&Anchor->X);
  int32_t Y = TSReadS16Unaligned(&Anchor->Y);

  if(TSReadU16Unaligned(&Anchor->Format) == 3)
  {
    TSitem_variation_store *GdefItemVariationStore = Scratchpad->GdefItemVariationStore;
    int16_t *VariationVectorNormalized = Scratchpad->VariationVectorNormalized;

    if(TSReadU16Unaligned(&Anchor->U.XDeviceOffset))
    {
      TSdevice *Device = QOR_PP_TS__POINTER_OFFSET(TSdevice, Anchor, TSReadU16Unaligned(&Anchor->U.XDeviceOffset));
      float DeviceDelta = TSResolveDevice(GdefItemVariationStore, VariationVectorNormalized, Device);
      X += TSRound32(DeviceDelta);
    }

    if(TSReadU16Unaligned(&Anchor->YDeviceOffset))
    {
      TSdevice *Device = QOR_PP_TS__POINTER_OFFSET(TSdevice, Anchor, TSReadU16Unaligned(&Anchor->YDeviceOffset));
      float DeviceDelta = TSResolveDevice(GdefItemVariationStore, VariationVectorNormalized, Device);
      Y += TSRound32(DeviceDelta);
    }
  }

  *X_ = X;
  *Y_ = Y;
}

TSmark_info TSGetMarkInfo(void *Subtable, size_t SubtableOffsetToMarkArray, size_t CoverageIndex)
{
  TSmark_info Result = QOR_PP_TS__ZERO;

  Result.Array = QOR_PP_TS__POINTER_OFFSET(TSmark_array, Subtable, SubtableOffsetToMarkArray);
  Result.Record = TSGetMarkRecord(Result.Array, CoverageIndex);
  Result.Anchor = QOR_PP_TS__POINTER_OFFSET(TSanchor, Result.Array, TSReadU16Unaligned(&Result.Record->AnchorOffset));

  return Result;
}

}}//qor::textshaping