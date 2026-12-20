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

kbts__script_pointer kbts__GetScript(kbts__script_list *List, kbts_un Index);

kbts__langsys *kbts__GetDefaultLangsys(kbts__ot_script *Script);

kbts__langsys_pointer kbts__GetLangsys(kbts__ot_script *Script, kbts_un Index);

kbts__feature_pointer kbts__GetFeature(kbts__feature_list *List, kbts_un Index);

kbts__lookup_list *kbts__GetLookupList(kbts__gsub_gpos *GsubGpos);

kbts__lookup *kbts__GetLookup(kbts__lookup_list *List, kbts_un Index);

kbts__sequence_rule_set *kbts__GetSequenceRuleSet(kbts__sequence_context_1 *Context, kbts_un Index);

kbts__sequence_rule *kbts__GetSequenceRule(kbts__sequence_rule_set *Set, kbts_un Index);

kbts__class_sequence_rule_set *kbts__GetClassSequenceRuleSet(kbts__sequence_context_2 *Context, kbts_un Index);

kbts__class_sequence_rule *kbts__GetClassSequenceRule(kbts__class_sequence_rule_set *Set, kbts_un Index);

kbts__chained_sequence_rule_set *kbts__GetChainedSequenceRuleSet(kbts__chained_sequence_context_1 *Context, kbts_un Index);

kbts__chained_sequence_rule *kbts__GetChainedSequenceRule(kbts__chained_sequence_rule_set *Set, kbts_un Index);

kbts__chained_sequence_rule_set *kbts__GetChainedClassSequenceRuleSet(kbts__chained_sequence_context_2 *Context, kbts_un Index);

kbts__chained_sequence_rule *kbts__GetChainedClassSequenceRule(kbts__chained_sequence_rule_set *Set, kbts_un Index);

kbts__cmap_subtable_pointer kbts__GetCmapSubtable(kbts__cmap *Cmap, kbts_un Index);

kbts__sequence *kbts__GetSequence(kbts__multiple_substitution *Subst, kbts_un Index);

kbts__alternate_set *kbts__GetAlternateSet(kbts__alternate_substitution *Subst, kbts_un Index);

kbts__ligature_set *kbts__GetLigatureSet(kbts__ligature_substitution *Subst, kbts_un Index);

kbts__ligature *kbts__GetLigature(kbts__ligature_set *Set, kbts_un Index);

kbts__mark_record *kbts__GetMarkRecord(kbts__mark_array *Array, kbts_un Index);

kbts__ligature_attach *kbts__GetLigatureAttach(kbts__ligature_array *Array, kbts_un Index);

kbts__anchor *kbts__GetLigatureAttachAnchor(kbts__mark_to_ligature_attachment *Adjust, kbts__ligature_attach *Attach, kbts_u16 MarkClass, kbts_un ComponentIndex);

void kbts__ResolveAnchorXy(kbts_shape_scratchpad *Scratchpad, kbts__anchor *Anchor, kbts_s32 *X_, kbts_s32 *Y_);

typedef struct kbts__mark_info
{
  kbts__mark_array *Array;
  kbts__mark_record *Record;
  kbts__anchor *Anchor;
} kbts__mark_info;

kbts__mark_info kbts__GetMarkInfo(void *Subtable, kbts_un SubtableOffsetToMarkArray, kbts_un CoverageIndex);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_ACCESS