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

// doc: docs/src/qor/essentials/text/shaping/engine/sequence_lookup.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP
#define QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP

namespace qor{ namespace textshaping{

typedef struct kbts__sequence_lookup_result
{
  kbts__sequence_lookup_record *Records;
  kbts_glyph *OnePastLastGlyphMatched;

  // This is specified _nowhere_ in the docs, BUT some sequence lookups have 0 records, and exist just to prevent the
  // next lookups from executing.
  // So, checking if we got any records is not enough to figure out whether we need to "apply" this lookup.
  // We need to have an explicit bool as well.
  // Sigh.
  kbts_b32 Matched;

  kbts_u16 RecordCount;
  kbts_u16 InputSequenceCountIncludingSkippedGlyphs;
} kbts__sequence_lookup_result;

typedef struct kbts__sequence_match
{
  kbts_glyph *OnePastMatchGlyph;

  kbts_u16 MatchCount;
  kbts_u16 MatchOrSkipCount;
} kbts__sequence_match;

qor_pp_noinline kbts__sequence_match kbts__MatchIdOrClassSequenceSlowPath(kbts_glyph_storage *Storage, kbts__unpacked_lookup *Lookup, kbts_u32 SkipFlags, kbts_u32 SkipUnicodeFlags,
                                                                        kbts_u16 *Expected, kbts_un ExpectedCount, kbts_u16 *ClassDefinition,
                                                                        kbts_glyph *AtGlyph, kbts_b32 Backward)
{
  kbts_un MatchCount = 0;
  kbts_un GlyphCounter = 0;

  while(kbts__GlyphIsValid(Storage, AtGlyph) &&
        (MatchCount < ExpectedCount))
  {
    kbts_un Value = ClassDefinition ? kbts__GlyphClassFromTable(ClassDefinition, AtGlyph->Id).Class : AtGlyph->Id;

    if((Value == kbts__ReadU16Unaligned(&Expected[MatchCount])) &&
       kbts__GlyphPassesLookupFilter(AtGlyph, Lookup))
    {
      MatchCount += 1;
    }
    else if(!kbts__SkipGlyph(AtGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
    {
      break;
    }

    AtGlyph = Backward ? AtGlyph->Prev : AtGlyph->Next;
    GlyphCounter += 1;
  }

  kbts__sequence_match Result = KBTS__ZERO;
  Result.MatchCount = (kbts_u16)MatchCount;
  Result.MatchOrSkipCount = (kbts_u16)GlyphCounter;
  Result.OnePastMatchGlyph = AtGlyph;
  return Result;
}

static kbts__sequence_match kbts__MatchCoverageSequence(kbts_glyph_storage *Storage, kbts__unpacked_lookup *Lookup, kbts_u32 SkipFlags, kbts_u32 SkipUnicodeFlags,
                                                        void *Base, kbts_u16 *CoverageOffsets, kbts_un CoverageCount,
                                                        kbts_glyph *AtGlyph, kbts_b32 Backward)
{
  kbts_un CoverageIndex = 0;
  kbts_un GlyphCounter = 0;
  while(kbts__GlyphIsValid(Storage, AtGlyph) && (CoverageIndex < CoverageCount))
  {
    kbts__coverage *Coverage = KBTS__POINTER_OFFSET(kbts__coverage, Base, kbts__ReadU16Unaligned(&CoverageOffsets[CoverageIndex]));

    kbts__cover_glyph_result Cover = kbts__CoverGlyph(Coverage, AtGlyph->Id);
    if(Cover.Valid && kbts__GlyphPassesLookupFilter(AtGlyph, Lookup))
    {
      CoverageIndex += 1;
    }
    else if(!kbts__SkipGlyph(AtGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
    {
      break;
    }

    AtGlyph = Backward ? AtGlyph->Prev : AtGlyph->Next;
    GlyphCounter += 1;
  }

  kbts__sequence_match Result = KBTS__ZERO;
  Result.MatchCount = (kbts_u16)CoverageIndex;
  Result.MatchOrSkipCount = (kbts_u16)GlyphCounter;
  Result.OnePastMatchGlyph = AtGlyph;
  return Result;
}

static kbts_b32 kbts__BranchlessCompareArray16(kbts_u16 *A, kbts_u16 *B, kbts_un Count)
{
  kbts_u16 DifferenceMask = 0;
  KBTS__FOR(Index, 0, Count)
  {
    // It turns out we always read aligned data from 'A' so far.
    // This is a bit subtle and error-prone, but it's useful to distinguish the two for validation purposes.
    DifferenceMask |= A[Index] ^ kbts__ReadU16Unaligned(&B[Index]);
  }
  return (kbts_b32)DifferenceMask;
}

static kbts__sequence_lookup_result kbts__DoSequenceLookup(kbts_glyph_storage *Storage, kbts__unpacked_lookup *Lookup, kbts_u16 *Base, kbts__cover_glyph_result Cover,
                                                           kbts_glyph *AtGlyph, kbts__skip_flags SkipFlags, kbts_u32 SkipUnicodeFlags)
{
  KBTS_INSTRUMENT_FUNCTION_BEGIN;
  kbts__sequence_lookup_result Result = KBTS__ZERO;
  Result.OnePastLastGlyphMatched = AtGlyph->Next;

  kbts_glyph *CurrentGlyph = AtGlyph;
  kbts_glyph *InputGlyph = AtGlyph->Next;
  kbts_un InputGlyphsTraversed = 1;
  kbts_glyph *BacktrackGlyph = AtGlyph->Prev;

  kbts_u16 LookupFormat = kbts__ReadU16Unaligned(Base);
  kbts_u16 Lookup_Type = Lookup->Type;

  // Lookup types 7 and 8 are dispatch mechanisms. They do not substitute anything by themselves, they only point to
  // other rules.
  // Some formats have multiple rules; when that happens, we only ever match on the first one that fits.

  // We want to go to the right LookupType/SubtableFormat combination in a single jump, so we concatenate them here.
  // GSUB format 5 == GPOS format 7.
  // GSUB format 6 == GPOS format 8.
  switch(((kbts_u32)Lookup_Type << 16) | (kbts_u32)LookupFormat)
  {
  case 0x50001:
  case 0x70001:
  {
    kbts__sequence_context_1 *Subst = (kbts__sequence_context_1 *)Base;
    kbts__sequence_rule_set *Set = kbts__GetSequenceRuleSet(Subst, Cover.Index);

    if(Set)
    {
      enum {RuleGlyphCapacity = 64}; // @Hardcoded
      kbts_u16 Ids[RuleGlyphCapacity];
      kbts_u16 InputGlyphOffsets[RuleGlyphCapacity];
      kbts_glyph *InputGlyphs[RuleGlyphCapacity];
      kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);
      kbts_un IdCount = 0;
      kbts_b32 SkippedMatchableGlyph = 0;

      KBTS__FOR(RuleIndex, 0, Set_Count)
      {
        kbts__sequence_rule *Rule = kbts__GetSequenceRule(Set, RuleIndex);
        kbts_un Rule_GlyphCount = kbts__ReadU16Unaligned(&Rule->GlyphCount);

        if(Rule_GlyphCount <= RuleGlyphCapacity)
        {
          kbts_u16 *InputSequence = KBTS__POINTER_AFTER(kbts_u16, Rule);

          while(kbts__GlyphIsValid(Storage, InputGlyph) &&
                ((IdCount + 1) < Rule_GlyphCount))
          {
            if(!kbts__SkipGlyph(InputGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
            {
              InputGlyphOffsets[IdCount] = (kbts_u16)InputGlyphsTraversed;
              InputGlyphs[IdCount] = InputGlyph;
              Ids[IdCount++] = InputGlyph->Id;
            }
            else if(!SkippedMatchableGlyph)
            {
              // @Speed: We are calling this twice, including the SkipGlyph call above.
              SkippedMatchableGlyph = kbts__GlyphPassesLookupFilter(InputGlyph, Lookup);
            }

            InputGlyph = InputGlyph->Next;
            InputGlyphsTraversed += 1;
          }

          if(((IdCount + 1) >= Rule_GlyphCount) &&
             !kbts__BranchlessCompareArray16(Ids, InputSequence, Rule_GlyphCount - 1))
          {
            Result.InputSequenceCountIncludingSkippedGlyphs = 1;
            if(Rule_GlyphCount > 1)
            {
              Result.InputSequenceCountIncludingSkippedGlyphs = InputGlyphOffsets[Rule_GlyphCount - 2] + 1;
              Result.OnePastLastGlyphMatched = InputGlyphs[Rule_GlyphCount - 2]->Next;
            }

            goto Match0;
          }
          else if(SkippedMatchableGlyph &&
                  Rule_GlyphCount)
          {
            kbts__sequence_match InputMatch = kbts__MatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, InputSequence, Rule_GlyphCount - 1, 0, AtGlyph->Next, 0);

            if(InputMatch.MatchCount == (Rule_GlyphCount - 1))
            {
              Result.InputSequenceCountIncludingSkippedGlyphs = 1 + InputMatch.MatchOrSkipCount;
              Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;

              goto Match0;
            }
          }

          if(0)
          {
            Match0:;
            Result.Records = (kbts__sequence_lookup_record *)(InputSequence + Rule_GlyphCount - 1);
            Result.RecordCount = kbts__ReadU16Unaligned(&Rule->SequenceLookupCount);
            Result.Matched = 1;

            break;
          }
        }
      }
    }
  }
  break;

  case 0x50002:
  case 0x70002:
  {
    kbts__sequence_context_2 *Subst = (kbts__sequence_context_2 *)Base;
    kbts_u16 *ClassDefinitionBase = KBTS__POINTER_OFFSET(kbts_u16, Subst, kbts__ReadU16Unaligned(&Subst->ClassDefOffset));

    enum {RuleGlyphCapacity = 64}; // @Hardcoded
    kbts_u16 InputClasses[RuleGlyphCapacity];
    kbts_u16 InputOffsets[RuleGlyphCapacity];
    kbts_glyph *InputGlyphs[RuleGlyphCapacity];
    kbts_un InputCount = 0;
    kbts_b32 SkippedMatchableGlyph = 0;

    // For class-based contexts, the coverage index is not used.
    // Instead, we know which set to use based on the current glyph's class.
    // From the Microsoft docs:
    //   The class value is used as the index into an array of offsets to ClassSequenceRuleSet tables.
    kbts__glyph_class_from_table_result CurrentGlyphClass = kbts__GlyphClassFromTable(ClassDefinitionBase, CurrentGlyph->Id);
    kbts__class_sequence_rule_set *Set = kbts__GetClassSequenceRuleSet(Subst, CurrentGlyphClass.Class);

    if((CurrentGlyphClass.Class < kbts__ReadU16Unaligned(&Subst->ClassSequenceRuleSetCount)) &&
       Set)
    {
      kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

      KBTS__FOR(RuleIndex, 0, Set_Count)
      {
        kbts__class_sequence_rule *Rule = kbts__GetClassSequenceRule(Set, RuleIndex);
        kbts_un Rule_GlyphCount = kbts__ReadU16Unaligned(&Rule->GlyphCount);

        if(Rule_GlyphCount <= RuleGlyphCapacity)
        {
          kbts_u16 *InputSequence = KBTS__POINTER_AFTER(kbts_u16, Rule);

          while(kbts__GlyphIsValid(Storage, InputGlyph) &&
                ((InputCount + 1) < Rule_GlyphCount))
          {
            if(!kbts__SkipGlyph(InputGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
            {
              InputOffsets[InputCount] = (kbts_u16)InputGlyphsTraversed;
              InputGlyphs[InputCount] = InputGlyph;
              InputClasses[InputCount++] = kbts__GlyphClassFromTable(ClassDefinitionBase, InputGlyph->Id).Class;
            }
            else if(!SkippedMatchableGlyph)
            {
              SkippedMatchableGlyph = kbts__GlyphPassesLookupFilter(InputGlyph, Lookup);
            }

            InputGlyph = InputGlyph->Next;
            InputGlyphsTraversed += 1;
          }

          if(((InputCount + 1) >= Rule_GlyphCount) &&
             !kbts__BranchlessCompareArray16(InputClasses, InputSequence, Rule_GlyphCount - 1))
          {
            Result.InputSequenceCountIncludingSkippedGlyphs = 1;
            if(Rule_GlyphCount > 1)
            {
              Result.InputSequenceCountIncludingSkippedGlyphs = InputOffsets[Rule_GlyphCount - 2] + 1;
              Result.OnePastLastGlyphMatched = InputGlyphs[Rule_GlyphCount - 2]->Next;
            }

            goto Match1;
          }
          else if(SkippedMatchableGlyph &&
                  Rule_GlyphCount)
          {
            kbts__sequence_match InputMatch = kbts__MatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, InputSequence, Rule_GlyphCount - 1, ClassDefinitionBase, AtGlyph->Next, 0);

            if(InputMatch.MatchCount == (Rule_GlyphCount - 1))
            {
              Result.InputSequenceCountIncludingSkippedGlyphs = 1 + InputMatch.MatchOrSkipCount;
              Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;

              goto Match1;
            }
          }

          if(0)
          {
            Match1:;
            Result.Records = (kbts__sequence_lookup_record *)(InputSequence + Rule_GlyphCount - 1);
            Result.RecordCount = kbts__ReadU16Unaligned(&Rule->SequenceLookupCount);
            Result.Matched = 1;

            break;
          }
        }
      }
    }
  }
  break;

  case 0x50003:
  case 0x70003:
  {
    kbts__sequence_context_3 *Subst = (kbts__sequence_context_3 *)Base;
    kbts_u16 *CoverageOffsets = KBTS__POINTER_AFTER(kbts_u16, Subst);
    kbts_un Subst_GlyphCount = kbts__ReadU16Unaligned(&Subst->GlyphCount);

    kbts__sequence_match InputMatch = kbts__MatchCoverageSequence(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Subst, CoverageOffsets, Subst_GlyphCount, AtGlyph, 0);

    if(InputMatch.MatchCount == Subst_GlyphCount)
    {
      Result.Records = (kbts__sequence_lookup_record *)(CoverageOffsets + Subst_GlyphCount);
      Result.RecordCount = kbts__ReadU16Unaligned(&Subst->SequenceLookupCount);
      Result.InputSequenceCountIncludingSkippedGlyphs = InputMatch.MatchOrSkipCount;
      Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;
      Result.Matched = 1;
    }
  }
  break;

  case 0x60001:
  case 0x80001:
  {
    kbts__chained_sequence_context_1 *Subst = (kbts__chained_sequence_context_1 *)Base;
    kbts__chained_sequence_rule_set *Set = kbts__GetChainedSequenceRuleSet(Subst, Cover.Index);

    if(Set)
    {
      enum {RuleGlyphCapacity = 64}; // @Hardcoded
      kbts_u16 BacktrackIds[RuleGlyphCapacity];
      kbts_u16 InputIds[RuleGlyphCapacity];
      kbts_u16 InputOffsets[RuleGlyphCapacity];
      kbts_glyph *InputGlyphs[RuleGlyphCapacity];
      kbts_un BacktrackCount = 0;
      kbts_un InputCount = 0;
      kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);
      kbts_b32 SkippedMatchableGlyph = 0;

      KBTS__FOR(RuleIndex, 0, Set_Count)
      {
        kbts__chained_sequence_rule *Rule = kbts__GetChainedSequenceRule(Set, RuleIndex);
        kbts__unpacked_chained_sequence_rule Unpacked = kbts__UnpackChainedSequenceRule(Rule, 0);

        if((Unpacked.BacktrackCount <= RuleGlyphCapacity) &&
           (Unpacked.InputCount <= RuleGlyphCapacity) &&
           (Unpacked.LookaheadCount <= RuleGlyphCapacity))
        {
          while(kbts__GlyphIsValid(Storage, BacktrackGlyph) &&
                (BacktrackCount < Unpacked.BacktrackCount))
          {
            if(!kbts__SkipGlyph(BacktrackGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
            {
              BacktrackIds[BacktrackCount++] = BacktrackGlyph->Id;
            }
            else if(!SkippedMatchableGlyph)
            {
              SkippedMatchableGlyph = kbts__GlyphPassesLookupFilter(BacktrackGlyph, Lookup);
            }

            BacktrackGlyph = BacktrackGlyph->Prev;
          }

          kbts_un TotalInputGlyphsRequired = Unpacked.InputCount - 1 + Unpacked.LookaheadCount;
          while(kbts__GlyphIsValid(Storage, InputGlyph) && (InputCount < TotalInputGlyphsRequired))
          {
            if(!kbts__SkipGlyph(InputGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
            {
              InputGlyphs[InputCount] = InputGlyph;
              InputOffsets[InputCount] = (kbts_u16)InputGlyphsTraversed;
              InputIds[InputCount++] = InputGlyph->Id;
            }
            else if(!SkippedMatchableGlyph)
            {
              SkippedMatchableGlyph = kbts__GlyphPassesLookupFilter(InputGlyph, Lookup);
            }

            InputGlyph = InputGlyph->Next;
            InputGlyphsTraversed += 1;
          }

          if((BacktrackCount >= Unpacked.BacktrackCount) && (InputCount >= TotalInputGlyphsRequired) &&
             !kbts__BranchlessCompareArray16(BacktrackIds, Unpacked.Backtrack, Unpacked.BacktrackCount) &&
             !kbts__BranchlessCompareArray16(InputIds, Unpacked.Input, Unpacked.InputCount - 1) &&
             !kbts__BranchlessCompareArray16(InputIds + Unpacked.InputCount - 1, Unpacked.Lookahead, Unpacked.LookaheadCount))
          {
            Result.InputSequenceCountIncludingSkippedGlyphs = 1;
            if(Unpacked.InputCount > 1)
            {
              Result.InputSequenceCountIncludingSkippedGlyphs = InputOffsets[Unpacked.InputCount - 2] + 1;
              Result.OnePastLastGlyphMatched = InputGlyphs[Unpacked.InputCount - 2]->Next;

            }

            goto Match2;
          }
          else if(SkippedMatchableGlyph &&
                  Unpacked.InputCount)
          {
            kbts__sequence_match BacktrackMatch = kbts__MatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Backtrack, Unpacked.BacktrackCount, 0, AtGlyph->Prev, 1);

            if(BacktrackMatch.MatchCount == Unpacked.BacktrackCount)
            {
              kbts__sequence_match InputMatch = kbts__MatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Input, Unpacked.InputCount - 1, 0, AtGlyph->Next, 0);

              if(InputMatch.MatchCount == (Unpacked.InputCount - 1))
              {
                kbts__sequence_match LookaheadMatch = kbts__MatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Lookahead, Unpacked.LookaheadCount, 0, InputMatch.OnePastMatchGlyph, 0);

                if(LookaheadMatch.MatchCount == Unpacked.LookaheadCount)
                {
                  Result.InputSequenceCountIncludingSkippedGlyphs = (kbts_u16)(1 + InputMatch.MatchOrSkipCount);
                  Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;

                  goto Match2;
                }
              }
            }
          }

          if(0)
          {
            Match2:;

            Result.Records = Unpacked.Records;
            Result.RecordCount = Unpacked.RecordCount;
            Result.Matched = 1;

            break;
          }
        }
      }
    }
  }
  break;

  case 0x60002:
  case 0x80002:
  {
    kbts__chained_sequence_context_2 *Subst = (kbts__chained_sequence_context_2 *)Base;
    kbts_u16 *BacktrackClassDefinition = 0;
    kbts_u16 *InputClassDefinition = 0;
    kbts_u16 *LookaheadClassDefinition = 0;
    kbts_un Subst_BacktrackClassDefOffset = kbts__ReadU16Unaligned(&Subst->BacktrackClassDefOffset);
    kbts_un Subst_InputClassDefOffset = kbts__ReadU16Unaligned(&Subst->InputClassDefOffset);
    kbts_un Subst_LookaheadClassDefOffset = kbts__ReadU16Unaligned(&Subst->LookaheadClassDefOffset);
    if(Subst_BacktrackClassDefOffset) {BacktrackClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, Subst_BacktrackClassDefOffset);}
    if(Subst_InputClassDefOffset) {InputClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, Subst_InputClassDefOffset);}
    if(Subst_LookaheadClassDefOffset) {LookaheadClassDefinition = KBTS__POINTER_OFFSET(kbts_u16, Subst, Subst_LookaheadClassDefOffset);}

    // @Incomplete: Do this with all sequence types!

    // @Hardcoded: Pre-alloc this using LookupInfo!
    enum {RuleGlyphCapacity = 64};
    kbts_u16 BacktrackClasses[RuleGlyphCapacity];
    kbts_u16 InputClasses[RuleGlyphCapacity];
    kbts_u16 InputClassOffsets[RuleGlyphCapacity];
    kbts_glyph *InputGlyphs[RuleGlyphCapacity];
    kbts_u16 LookaheadClasses[RuleGlyphCapacity];
    kbts_un BacktrackClassCount = 0;
    kbts_un InputClassCount = 0;

    kbts_b32 SkippedMatchableGlyph = 0;

    // Just like lookup 5.2, we use the current glyph class to figure out which set to look up.
    // From the Microsoft docs:
    // If found, the client then searches in the class definition table to find the class value assigned to the
    // current glyph. The class value is used as the index into an array of offsets to ChainedClassSequenceRuleSet
    // tables.
    //
    kbts_u16 CurrentGlyphClass = kbts__GlyphClassFromTable(InputClassDefinition, CurrentGlyph->Id).Class;
    kbts__chained_sequence_rule_set *Set = kbts__GetChainedClassSequenceRuleSet(Subst, CurrentGlyphClass);
    // If the glyph was contained in the coverage table, then it should have a valid class.
    // Nevertheless, one Harfbuzz test font did not remove out-of-bounds glyph classes from the class definition
    // table here, so we double-check it here.
    // (It is also possible for a font to want to reuse the same class definition table across multiple lookups,
    //  in which case ignoring these classes becomes a feature.)
    if((CurrentGlyphClass < kbts__ReadU16Unaligned(&Subst->ChainedClassSequenceRuleSetCount)) &&
       Set)
    {
      kbts_un Set_Count = kbts__ReadU16Unaligned(&Set->Count);

      KBTS__FOR(RuleIndex, 0, Set_Count)
      {
        kbts__chained_sequence_rule *Rule = kbts__GetChainedClassSequenceRule(Set, RuleIndex);
        kbts__unpacked_chained_sequence_rule Unpacked = kbts__UnpackChainedSequenceRule(Rule, 0);

        if((Unpacked.BacktrackCount <= RuleGlyphCapacity) &&
           (Unpacked.InputCount <= RuleGlyphCapacity) &&
           (Unpacked.LookaheadCount <= RuleGlyphCapacity))
        {
          while(kbts__GlyphIsValid(Storage, BacktrackGlyph) &&
                (BacktrackClassCount < Unpacked.BacktrackCount))
          {
            if(!kbts__SkipGlyph(BacktrackGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
            {
              // @Robustness: Do we want to break if we don't find a class?
              kbts__glyph_class_from_table_result Class = kbts__GlyphClassFromTable(BacktrackClassDefinition, BacktrackGlyph->Id);
              BacktrackClasses[BacktrackClassCount++] = Class.Class;
            }
            else if(!SkippedMatchableGlyph)
            {
              SkippedMatchableGlyph = kbts__GlyphPassesLookupFilter(BacktrackGlyph, Lookup);
            }

            BacktrackGlyph = BacktrackGlyph->Prev;
          }

          kbts_un InputClassCountRequired = Unpacked.InputCount - 1 + Unpacked.LookaheadCount;
          while(kbts__GlyphIsValid(Storage, InputGlyph) &&
                (InputClassCount < InputClassCountRequired))
          {
            if(!kbts__SkipGlyph(InputGlyph, Lookup, SkipFlags, SkipUnicodeFlags))
            {
              kbts__glyph_class_from_table_result InputClass = kbts__GlyphClassFromTable(InputClassDefinition, InputGlyph->Id);
              // In many cases, the font designer just wants to match "a set of glyphs" forward,
              // and it doesn't matter whether those glyphs are in the input sequence or part of the lookahead.
              // This happens often enough that we care to special-case it.
              kbts__glyph_class_from_table_result LookaheadClass = InputClass;
              if(LookaheadClassDefinition &&
                 (LookaheadClassDefinition != InputClassDefinition))
              {
                LookaheadClass = kbts__GlyphClassFromTable(LookaheadClassDefinition, InputGlyph->Id);
              }

              // @Robustness: Do we want to break if we don't find a class?
              InputGlyphs[InputClassCount] = InputGlyph;
              InputClassOffsets[InputClassCount] = (kbts_u16)InputGlyphsTraversed;
              InputClasses[InputClassCount] = InputClass.Class;
              LookaheadClasses[InputClassCount] = LookaheadClass.Class;

              InputClassCount += 1;
            }
            else if(!SkippedMatchableGlyph)
            {
              SkippedMatchableGlyph = kbts__GlyphPassesLookupFilter(InputGlyph, Lookup);
            }

            InputGlyph = InputGlyph->Next;
            InputGlyphsTraversed += 1;
          }

          if((BacktrackClassCount >= Unpacked.BacktrackCount) &&
             (InputClassCount >= InputClassCountRequired) &&
             !kbts__BranchlessCompareArray16(BacktrackClasses, Unpacked.Backtrack, Unpacked.BacktrackCount) &&
             !kbts__BranchlessCompareArray16(InputClasses, Unpacked.Input, Unpacked.InputCount - 1) &&
             !kbts__BranchlessCompareArray16(LookaheadClasses + Unpacked.InputCount - 1, Unpacked.Lookahead, Unpacked.LookaheadCount))
          {
            Result.InputSequenceCountIncludingSkippedGlyphs = 1;
            if(Unpacked.InputCount > 1)
            {
              Result.InputSequenceCountIncludingSkippedGlyphs = InputClassOffsets[Unpacked.InputCount - 2] + 1;
              Result.OnePastLastGlyphMatched = InputGlyphs[Unpacked.InputCount - 2]->Next;

            }

            goto Match3;
          }
          else if(SkippedMatchableGlyph &&
                  Unpacked.InputCount)
          {
            kbts__sequence_match BacktrackMatch = kbts__MatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Backtrack, Unpacked.BacktrackCount, BacktrackClassDefinition, AtGlyph->Prev, 1);

            if(BacktrackMatch.MatchCount == Unpacked.BacktrackCount)
            {
              kbts__sequence_match InputMatch = kbts__MatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Input, Unpacked.InputCount - 1, InputClassDefinition, AtGlyph->Next, 0);

              if(InputMatch.MatchCount == (Unpacked.InputCount - 1))
              {
                kbts__sequence_match LookaheadMatch = kbts__MatchIdOrClassSequenceSlowPath(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Unpacked.Lookahead, Unpacked.LookaheadCount, LookaheadClassDefinition, InputMatch.OnePastMatchGlyph, 0);

                if(LookaheadMatch.MatchCount == Unpacked.LookaheadCount)
                {
                  Result.InputSequenceCountIncludingSkippedGlyphs = (kbts_u16)(1 + InputMatch.MatchOrSkipCount);
                  Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;

                  goto Match3;
                }
              }
            }
          }

          if(0)
          {
            Match3:;
            Result.Records = Unpacked.Records;
            Result.RecordCount = Unpacked.RecordCount;
            Result.Matched = 1;

            break;
          }
        }
      }
    }
  }
  break;

  case 0x60003:
  case 0x80003:
  {
    kbts__chained_sequence_context_3 *Subst = (kbts__chained_sequence_context_3 *)Base;
    kbts__unpacked_chained_sequence_context_3 Unpacked = kbts__UnpackChainedSequenceContext3(Subst, 0);

    // Since chained sequence contexts roll the coverage for the first glyph into an array, you'd think that
    // the matching logic for the first glyph would be the same as for any other glyph in that array.
    // You'd be wrong!
    // The first glyph does _not_ have to pass glyph filtering logic. It just has to pass the coverage test.
    // Every other input glyph still does, though.
    kbts__cover_glyph_result CurrentCover = KBTS__ZERO;
    CurrentCover.Valid = !Unpacked.InputCount || kbts__GlyphPassesLookupFilter(CurrentGlyph, Lookup);
    if(Unpacked.InputCount)
    {
      kbts__coverage *CurrentCoverage = KBTS__POINTER_OFFSET(kbts__coverage, Subst, kbts__ReadU16Unaligned(&Unpacked.InputCoverageOffsets[0]));
      CurrentCover = kbts__CoverGlyph(CurrentCoverage, CurrentGlyph->Id);
    }

    if(CurrentCover.Valid)
    {
      kbts__sequence_match BacktrackMatch = kbts__MatchCoverageSequence(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Subst, Unpacked.BacktrackCoverageOffsets, Unpacked.BacktrackCount, BacktrackGlyph, 1);
      kbts__sequence_match InputMatch = kbts__MatchCoverageSequence(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Subst, Unpacked.InputCoverageOffsets + 1, Unpacked.InputCount - 1, InputGlyph, 0);
      kbts_un MatchingInputGlyphCount = 1 + InputMatch.MatchCount;
      kbts_un MatchedOrSkippedInputGlyphCount = 1 + InputMatch.MatchOrSkipCount;
      kbts__sequence_match LookaheadMatch = kbts__MatchCoverageSequence(Storage, Lookup, SkipFlags, SkipUnicodeFlags, Subst, Unpacked.LookaheadCoverageOffsets, Unpacked.LookaheadCount, InputMatch.OnePastMatchGlyph, 0);

      if((BacktrackMatch.MatchCount == Unpacked.BacktrackCount) &&
         (MatchingInputGlyphCount == Unpacked.InputCount) &&
         (LookaheadMatch.MatchCount == Unpacked.LookaheadCount))
      {
        Result.Records = Unpacked.Records;
        Result.RecordCount = Unpacked.RecordCount;
        Result.InputSequenceCountIncludingSkippedGlyphs = (kbts_u16)MatchedOrSkippedInputGlyphCount;
        Result.OnePastLastGlyphMatched = InputMatch.OnePastMatchGlyph;
        Result.Matched = 1;

        break;
      }
    }
  }
  break;
  }

  KBTS_INSTRUMENT_FUNCTION_END;
  return Result;
}

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_SEQUENCE_LOOKUP
