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

TSscript_pointer TSGetScript(TSscript_list *List, size_t Index);

TSlangsys *TSGetDefaultLangsys(TSot_script *Script);

TSlangsys_pointer TSGetLangsys(TSot_script *Script, size_t Index);

TSfeature_pointer TSGetFeature(TSfeature_list *List, size_t Index);

TSlookup_list *TSGetLookupList(TSgsub_gpos *GsubGpos);

TSlookup *TSGetLookup(TSlookup_list *List, size_t Index);

TSsequence_rule_set *TSGetSequenceRuleSet(TSsequence_context_1 *Context, size_t Index);

TSsequence_rule *TSGetSequenceRule(TSsequence_rule_set *Set, size_t Index);

TSclass_sequence_rule_set *TSGetClassSequenceRuleSet(TSsequence_context_2 *Context, size_t Index);

TSclass_sequence_rule *TSGetClassSequenceRule(TSclass_sequence_rule_set *Set, size_t Index);

TSchained_sequence_rule_set *TSGetChainedSequenceRuleSet(TSchained_sequence_context_1 *Context, size_t Index);

TSchained_sequence_rule *TSGetChainedSequenceRule(TSchained_sequence_rule_set *Set, size_t Index);

TSchained_sequence_rule_set *TSGetChainedClassSequenceRuleSet(TSchained_sequence_context_2 *Context, size_t Index);

TSchained_sequence_rule *TSGetChainedClassSequenceRule(TSchained_sequence_rule_set *Set, size_t Index);

TScmap_subtable_pointer TSGetCmapSubtable(TScmap *Cmap, size_t Index);

TSsequence *TSGetSequence(TSmultiple_substitution *Subst, size_t Index);

TSalternate_set *TSGetAlternateSet(TSalternate_substitution *Subst, size_t Index);

TSligature_set *TSGetLigatureSet(TSligature_substitution *Subst, size_t Index);

TSligature *TSGetLigature(TSligature_set *Set, size_t Index);

TSmark_record *TSGetMarkRecord(TSmark_array *Array, size_t Index);

TSligature_attach *TSGetLigatureAttach(TSligature_array *Array, size_t Index);

TSanchor *TSGetLigatureAttachAnchor(TSmark_to_ligature_attachment *Adjust, TSligature_attach *Attach, uint16_t MarkClass, size_t ComponentIndex);

void TSResolveAnchorXy(TS_shape_scratchpad *Scratchpad, TSanchor *Anchor, int32_t *X_, int32_t *Y_);

typedef struct TSmark_info
{
  TSmark_array *Array;
  TSmark_record *Record;
  TSanchor *Anchor;
} TSmark_info;

TSmark_info TSGetMarkInfo(void *Subtable, size_t SubtableOffsetToMarkArray, size_t CoverageIndex);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_ACCESS