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

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_TTF_ACCESS
#define QOR_PP_H_TEXT_SHAPING_FONT_TTF_ACCESS

namespace qor{ namespace textshaping{

static kbts__script_pointer kbts__GetScript(kbts__script_list *List, kbts_un Index)
{
  kbts__script_record *Records = (kbts__script_record *)(List + 1);
  kbts__script_record *Record = &Records[Index];

  kbts__script_pointer Result;
  Result.Tag = kbts__ReadU32Unaligned(&Record->Tag);
  Result.Script = (kbts__ot_script *)((char *)List + kbts__ReadU16Unaligned(&Record->Offset));

  return Result;
}

static kbts__langsys *kbts__GetDefaultLangsys(kbts__ot_script *Script)
{
  kbts__langsys *Result = kbts__ReadU16Unaligned(&Script->DefaultLangsysOffset) ? KBTS__POINTER_OFFSET(kbts__langsys, Script, kbts__ReadU16Unaligned(&Script->DefaultLangsysOffset)) : 0;
  return Result;
}

static kbts__langsys_pointer kbts__GetLangsys(kbts__ot_script *Script, kbts_un Index)
{
  kbts__langsys_record *Records = (kbts__langsys_record *)(Script + 1);
  kbts__langsys_record *Record = &Records[Index];

  kbts__langsys_pointer Result;
  Result.Tag = kbts__ReadU32Unaligned(&Record->Tag);
  Result.Langsys = KBTS__POINTER_OFFSET(kbts__langsys, Script, kbts__ReadU16Unaligned(&Record->Offset));
  return Result;
}

static kbts__feature_pointer kbts__GetFeature(kbts__feature_list *List, kbts_un Index)
{
  kbts__feature_record *Records = (kbts__feature_record *)(List + 1);
  kbts__feature_record *Record = &Records[Index];

  kbts__feature_pointer Result;
  Result.Tag = kbts__ReadU32Unaligned(&Record->Tag);
  Result.Feature = KBTS__POINTER_OFFSET(kbts__feature, List, kbts__ReadU16Unaligned(&Record->Offset));
  return Result;
}

static kbts__lookup_list *kbts__GetLookupList(kbts__gsub_gpos *GsubGpos)
{
  kbts__lookup_list *Result = 0;

  if(GsubGpos)
  {
    Result = KBTS__POINTER_OFFSET(kbts__lookup_list, GsubGpos, kbts__ReadU16Unaligned(&GsubGpos->LookupListOffset));
  }

  return Result;
}

static kbts__lookup *kbts__GetLookup(kbts__lookup_list *List, kbts_un Index)
{
  kbts__lookup *Result = 0;

  if(Index < kbts__ReadU16Unaligned(&List->Count))
  {
    kbts_u16 *Offsets = KBTS__POINTER_AFTER(kbts_u16, List);
    Result = KBTS__POINTER_OFFSET(kbts__lookup, List, kbts__ReadU16Unaligned(&Offsets[Index]));
  }

  return Result;
}

static kbts__sequence_rule_set *kbts__GetSequenceRuleSet(kbts__sequence_context_1 *Context, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Context + 1);
  kbts_u16 Offset = kbts__ReadU16Unaligned(&Offsets[Index]);

  kbts__sequence_rule_set *Result = Offset ? KBTS__POINTER_OFFSET(kbts__sequence_rule_set, Context, Offset) : 0;
  return Result;
}

static kbts__sequence_rule *kbts__GetSequenceRule(kbts__sequence_rule_set *Set, kbts_un Index)
{
  KBTS_ASSERT(Index < kbts__ReadU16Unaligned(&Set->Count));
  kbts_u16 *Offsets = (kbts_u16 *)(Set + 1);
  kbts__sequence_rule *Result = KBTS__POINTER_OFFSET(kbts__sequence_rule, Set, kbts__ReadU16Unaligned(&Offsets[Index]));
  return Result;
}

// A single class definition table can be used by multiple lookups, so it is possible
// (and valid) to get an out-of-bounds glyph class.
static kbts__class_sequence_rule_set *kbts__GetClassSequenceRuleSet(kbts__sequence_context_2 *Context, kbts_un Index)
{
  kbts__class_sequence_rule_set *Result = 0;
  if(Index < kbts__ReadU16Unaligned(&Context->ClassSequenceRuleSetCount))
  {
    kbts_u16 *Offsets = (kbts_u16 *)(Context + 1);
    kbts_u16 Offset = kbts__ReadU16Unaligned(&Offsets[Index]);
    Result = Offset ? KBTS__POINTER_OFFSET(kbts__class_sequence_rule_set, Context, Offset) : 0;
  }
  return Result;
}

static kbts__class_sequence_rule *kbts__GetClassSequenceRule(kbts__class_sequence_rule_set *Set, kbts_un Index)
{
  KBTS_ASSERT(Index < kbts__ReadU16Unaligned(&Set->Count));
  kbts_u16 *Offsets = (kbts_u16 *)(Set + 1);
  kbts__class_sequence_rule *Result = KBTS__POINTER_OFFSET(kbts__class_sequence_rule, Set, kbts__ReadU16Unaligned(&Offsets[Index]));
  return Result;
}

static kbts__chained_sequence_rule_set *kbts__GetChainedSequenceRuleSet(kbts__chained_sequence_context_1 *Context, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Context + 1);
  kbts_u16 Offset = kbts__ReadU16Unaligned(&Offsets[Index]);
  kbts__chained_sequence_rule_set *Result = Offset ? KBTS__POINTER_OFFSET(kbts__chained_sequence_rule_set, Context, Offset) : 0;
  return Result;
}

static kbts__chained_sequence_rule *kbts__GetChainedSequenceRule(kbts__chained_sequence_rule_set *Set, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Set + 1);
  kbts__chained_sequence_rule *Result = KBTS__POINTER_OFFSET(kbts__chained_sequence_rule, Set, kbts__ReadU16Unaligned(&Offsets[Index]));
  return Result;
}

static kbts__chained_sequence_rule_set *kbts__GetChainedClassSequenceRuleSet(kbts__chained_sequence_context_2 *Context, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Context + 1);
  kbts_u16 Offset = kbts__ReadU16Unaligned(&Offsets[Index]);
  kbts__chained_sequence_rule_set *Result = Offset ? KBTS__POINTER_OFFSET(kbts__chained_sequence_rule_set, Context, Offset) : 0;
  return Result;
}

static kbts__chained_sequence_rule *kbts__GetChainedClassSequenceRule(kbts__chained_sequence_rule_set *Set, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Set + 1);
  kbts__chained_sequence_rule *Result = KBTS__POINTER_OFFSET(kbts__chained_sequence_rule, Set, kbts__ReadU16Unaligned(&Offsets[Index]));
  return Result;
}

static kbts__cmap_subtable_pointer kbts__GetCmapSubtable(kbts__cmap *Cmap, kbts_un Index)
{
  kbts__encoding_record *Records = (kbts__encoding_record *)(Cmap + 1);
  kbts__encoding_record *Record = &Records[Index];

  kbts__cmap_subtable_pointer Result;
  Result.PlatformId = kbts__ReadU16Unaligned(&Record->PlatformId);
  Result.EncodingId = kbts__ReadU16Unaligned(&Record->EncodingId);
  Result.Subtable = KBTS__POINTER_OFFSET(kbts_u16, Cmap, kbts__ReadU32Unaligned(&Record->SubtableOffset));

  return Result;
}

static kbts__sequence *kbts__GetSequence(kbts__multiple_substitution *Subst, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Subst + 1);
  kbts__sequence *Result = KBTS__POINTER_OFFSET(kbts__sequence, Subst, kbts__ReadU16Unaligned(&Offsets[Index]));
  return Result;
}

static kbts__alternate_set *kbts__GetAlternateSet(kbts__alternate_substitution *Subst, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Subst + 1);
  kbts__alternate_set *Result = KBTS__POINTER_OFFSET(kbts__alternate_set, Subst, kbts__ReadU16Unaligned(&Offsets[Index]));
  return Result;
}

static kbts__ligature_set *kbts__GetLigatureSet(kbts__ligature_substitution *Subst, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Subst + 1);
  kbts__ligature_set *Result = KBTS__POINTER_OFFSET(kbts__ligature_set, Subst, kbts__ReadU16Unaligned(&Offsets[Index]));
  return Result;
}

static kbts__ligature *kbts__GetLigature(kbts__ligature_set *Set, kbts_un Index)
{
  kbts_u16 *Offsets = (kbts_u16 *)(Set + 1);
  kbts_un Offset = kbts__ReadU16Unaligned(&Offsets[Index]);
  kbts__ligature *Result = KBTS__POINTER_OFFSET(kbts__ligature, Set, Offset);
  return Result;
}

static kbts__mark_record *kbts__GetMarkRecord(kbts__mark_array *Array, kbts_un Index)
{
  kbts__mark_record *Records = KBTS__POINTER_AFTER(kbts__mark_record, Array);
  kbts__mark_record *Result = &Records[Index];
  return Result;
}

static kbts__ligature_attach *kbts__GetLigatureAttach(kbts__ligature_array *Array, kbts_un Index)
{
  kbts_u16 *Offsets = KBTS__POINTER_AFTER(kbts_u16, Array);
  kbts__ligature_attach *Result = KBTS__POINTER_OFFSET(kbts__ligature_attach, Array, kbts__ReadU16Unaligned(&Offsets[Index]));
  return Result;
}

static kbts__anchor *kbts__GetLigatureAttachAnchor(kbts__mark_to_ligature_attachment *Adjust, kbts__ligature_attach *Attach, kbts_u16 MarkClass, kbts_un ComponentIndex)
{
  kbts_u16 *Offsets = KBTS__POINTER_AFTER(kbts_u16, Attach);
  kbts_un Adjust_MarkClassCount = kbts__ReadU16Unaligned(&Adjust->MarkClassCount);
  kbts_u16 Offset = kbts__ReadU16Unaligned(&Offsets[ComponentIndex * Adjust_MarkClassCount + MarkClass]);

  kbts__anchor *Result = 0;
  if(Offset)
  {
    Result = KBTS__POINTER_OFFSET(kbts__anchor, Attach, Offset);
  }

  return Result;
}

static void kbts__ResolveAnchorXy(kbts_shape_scratchpad *Scratchpad, kbts__anchor *Anchor, kbts_s32 *X_, kbts_s32 *Y_)
{
  kbts_s32 X = kbts__ReadS16Unaligned(&Anchor->X);
  kbts_s32 Y = kbts__ReadS16Unaligned(&Anchor->Y);

  if(kbts__ReadU16Unaligned(&Anchor->Format) == 3)
  {
    kbts__item_variation_store *GdefItemVariationStore = Scratchpad->GdefItemVariationStore;
    kbts_s16 *VariationVectorNormalized = Scratchpad->VariationVectorNormalized;

    if(kbts__ReadU16Unaligned(&Anchor->U.XDeviceOffset))
    {
      kbts__device *Device = KBTS__POINTER_OFFSET(kbts__device, Anchor, kbts__ReadU16Unaligned(&Anchor->U.XDeviceOffset));
      float DeviceDelta = kbts__ResolveDevice(GdefItemVariationStore, VariationVectorNormalized, Device);
      X += kbts__Round32(DeviceDelta);
    }

    if(kbts__ReadU16Unaligned(&Anchor->YDeviceOffset))
    {
      kbts__device *Device = KBTS__POINTER_OFFSET(kbts__device, Anchor, kbts__ReadU16Unaligned(&Anchor->YDeviceOffset));
      float DeviceDelta = kbts__ResolveDevice(GdefItemVariationStore, VariationVectorNormalized, Device);
      Y += kbts__Round32(DeviceDelta);
    }
  }

  *X_ = X;
  *Y_ = Y;
}

typedef struct kbts__mark_info
{
  kbts__mark_array *Array;
  kbts__mark_record *Record;
  kbts__anchor *Anchor;
} kbts__mark_info;

static kbts__mark_info kbts__GetMarkInfo(void *Subtable, kbts_un SubtableOffsetToMarkArray, kbts_un CoverageIndex)
{
  kbts__mark_info Result = KBTS__ZERO;

  Result.Array = KBTS__POINTER_OFFSET(kbts__mark_array, Subtable, SubtableOffsetToMarkArray);
  Result.Record = kbts__GetMarkRecord(Result.Array, CoverageIndex);
  Result.Anchor = KBTS__POINTER_OFFSET(kbts__anchor, Result.Array, kbts__ReadU16Unaligned(&Result.Record->AnchorOffset));

  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_ACCESS
