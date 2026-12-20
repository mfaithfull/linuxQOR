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

// doc: docs/src/qor/essentials/text/shaping/engine/cluster.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../segment/classification.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../engine/lookup_filter.h"
#include "../font/blob.h"
#include "../engine/iteration.h"
#include "../engine/glyph_list.h"
#include "../engine/glyph_storage.h"
#include "../engine/glyph_storage_ops.h"
#include "../engine/shaper_support.h"
#include "../engine/gsub_substitution.h"
#include "../engine/driver_support.h"
#include "../engine/cluster.h"

namespace qor{ namespace textshaping{

kbts_glyph kbts__Substitute1(kbts_shape_scratchpad *Scratchpad, kbts_shape_config *Config, kbts_glyph_storage *Storage,
                             kbts__lookup_list *LookupList, kbts__feature *Feature, kbts__skip_flags SkipFlags, kbts_glyph *Glyph)
{
  kbts_glyph Result = *Glyph;
  kbts_glyph TempSentinel;
  TempSentinel.Prev = TempSentinel.Next = &Result;
  Result.Prev = Result.Next = &TempSentinel;
  kbts__glyph_list List = kbts__PushGlyphList(Storage, &Result, &Result);

  kbts__iterate_lookups IterateLookups = kbts__IterateLookups(LookupList, Feature);
  while(kbts__NextLookup(&IterateLookups))
  {
    if(IterateLookups.Lookup)
    {
      kbts__gsub_frame Frames[8];
      {
        kbts__gsub_frame *Frame = &Frames[0];
        kbts__GsubFrameInitialize(Frame, &Result, IterateLookups.LookupIndex);
      }
      kbts_un FrameCount = 1;

      while(FrameCount)
      {
        kbts__substitution_result_flags SubstitutionResult = kbts__DoSubstitution(Scratchpad, Config, Storage,
                                                                                  LookupList, Scratchpad->SequentialLookupIndexIndex, 0, Frames, &FrameCount, 0, SkipFlags, 0);
        if(SubstitutionResult & KBTS__SUBSTITUTION_RESULT_FLAG_TRIED_TO_INSERT_WHILE_CHECK_ONLY)
        {
          goto Done;
        }
      }
    }
  }

Done:;
  kbts__PopGlyphList(Storage, &List);
  return Result;
}

kbts_glyph *kbts__BeginCluster(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage,
                               kbts_glyph *Glyph)
{
  kbts_shape_config *Config = Scratchpad->Config;
  kbts_font *Font = Config->Font;
  kbts_glyph *Result = Glyph->Next;

  Scratchpad->RealCluster = 0;

  switch(Config->Shaper)
  {
  case KBTS_SHAPER_INDIC:
  {
    kbts__lookup_list *LookupList = kbts__GetLookupList(kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_GSUB, kbts__gsub_gpos));

    int NonCluster = 0;
    while(kbts__GlyphIsValid(Storage, Glyph) &&
          ((Glyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_OTHER) ||
           (Glyph->SyllabicClass >= KBTS_INDIC_SYLLABIC_CLASS_COUNT)))
    {
      NonCluster = 1;
      Glyph = Glyph->Next;
    }

    Result = Glyph;

    if(!NonCluster)
    {
      kbts_un ScanGlyphIndex = 0;
      kbts_un State = 0;
      kbts_un Broken = 1;
      kbts_un BrokenState = 0;
      kbts_glyph *FirstGlyphs[3] = KBTS__ZERO;

      while(kbts__GlyphIsValid(Storage, Glyph) &&
            (State < KBTS_INDIC_SYLLABIC_STATE_COUNT))
      {
        kbts_un Class = Glyph->SyllabicClass;

        if(Class < KBTS_INDIC_SYLLABIC_CLASS_COUNT)
        {
          if(KBTS__IN_SET64(Class, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_RA)
                                               (KBTS_INDIC_SYLLABIC_CLASS_CONSONANT)
                                               (KBTS_INDIC_SYLLABIC_CLASS_VOWEL)
                                               (KBTS_INDIC_SYLLABIC_CLASS_DOTTED_CIRCLE)
                                               (KBTS_INDIC_SYLLABIC_CLASS_PLACEHOLDER)
                                               (KBTS_INDIC_SYLLABIC_CLASS_SYMBOL))))
          {
            Broken = 0;
          }
          BrokenState = (BrokenState << 1) | Broken;

          if(ScanGlyphIndex < KBTS__ARRAY_LENGTH(FirstGlyphs))
          {
            FirstGlyphs[ScanGlyphIndex] = Glyph;
          }

          State = kbts_IndicSyllabicTransition[Class][State];
          State -= 1; // @Incomplete @Cleanup: Decrement every state by 1 in the transition table.
          Glyph = Glyph->Next;
          ScanGlyphIndex += 1;
        }
        else
        {
          break;
        }
      }

      if(State > KBTS_INDIC_SYLLABIC_STATE_COUNT)
      {
        ScanGlyphIndex -= State - KBTS_INDIC_SYLLABIC_STATE_COUNT;
        BrokenState >>= State - KBTS_INDIC_SYLLABIC_STATE_COUNT;

        while(State > KBTS_INDIC_SYLLABIC_STATE_COUNT)
        {
          Glyph = Glyph->Prev;
          State -= 1;
        }

        if(!ScanGlyphIndex)
        {
          // If we backtrack all the way to the beginning, still eat a character.
          ScanGlyphIndex = 1;
        }
      }

      // NOTE: Symbols, vedics, modifiers, matras have their syllabic positions tagged at build time.
      // It is tempting to use Unicode's positional information for consonants, too, but OpenType
      // _strongly_ recommends that shapers use the font's tables instead, ie. doing tentative lookups
      // with specific features.

      kbts__gsub_frame *Frames = (kbts__gsub_frame *)Scratchpad->ScratchMemory;
      kbts_glyph *OnePastLastSyllableGlyph = Glyph;
      kbts_glyph *FirstGlyph = FirstGlyphs[0];
      kbts_glyph *OneBeforeSyllableGlyph = FirstGlyph->Prev;

      kbts__indic_script IndicScript = kbts__IndicScriptFromScript(Config->Script);
      kbts_u64 IndicScriptProperties = kbts__IndicScriptProperties[IndicScript];

      if((Config->Script == KBTS_SCRIPT_KANNADA) &&
         (ScanGlyphIndex >= 3) &&
         (FirstGlyphs[0]->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_RA) &&
         (FirstGlyphs[1]->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT) &&
         (FirstGlyphs[2]->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_ZWJ))
      {
        // In older versions of Unicode (~4.x, pre-2004), Ra-Virama-Zwj was recommended in Kannada
        // to communicate the intent of displaying (Ra + (next consonant as below-base form)).
        // This was changed in Unicode 5. Now, the recommended sequence to display (Ra +
        // (next consonant as below-base form)) is Ra-Zwj-Virama.
        // Since Ra-Virama-Zwj is not a useful sequence that happens organically in Kannada,
        // we are free to transform it into Ra-Zwj-Virama here without losing information.
        KBTS__DLLIST_SWAP(FirstGlyphs[1], FirstGlyphs[2]);

        // Also swap this, because this is used below for OnePastReph.
        kbts_glyph *Swap = FirstGlyphs[1];
        FirstGlyphs[1] = FirstGlyphs[2];
        FirstGlyphs[2] = Swap;
      }

      kbts_glyph_flags RephFlags = KBTS_GLYPH_FLAG_RPHF;
      kbts_glyph *OnePastReph = FirstGlyphs[0];
      kbts_un OnePastRephIndex = 0;
      { // Reph tagging.
        // This first pass only figures out where the reph ends.
        // We delay updating glyph properties until we know whether the reph is the base or not.
        kbts_glyph *Second = FirstGlyphs[1];
        kbts_glyph *Third = FirstGlyphs[2];
        kbts__feature *Rphf = Config->Rphf;

        switch(kbts__IndicScriptProperties_RephEncoding(IndicScriptProperties))
        {
        case KBTS__REPH_ENCODING_LOGICAL_REPHA:
          if(FirstGlyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_REPHA)
          {
            RephFlags = 0;
            OnePastRephIndex = 1;
          }
          break;

        case KBTS__REPH_ENCODING_IMPLICIT:
          // With implicit rephs, Ra + Virama becomes reph only if they are followed by a consonant.
          // Usually, they are followed by a consonant, but it is allowed to put a joiner after, in which case we do not want to merge.
          if((ScanGlyphIndex >= 3) &&
             (Second->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT) &&
             !KBTS__IN_SET64(Third->SyllabicClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_ZWJ)(KBTS_INDIC_SYLLABIC_CLASS_ZWNJ))))
          {
            kbts_glyph Scratch[2];
            Scratch[0] = *FirstGlyphs[0];
            Scratch[1] = *FirstGlyphs[1];

            if(kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Rphf, 0, Scratch, 2))
            {
              OnePastRephIndex = 2;
            }
          }
          break;

        case KBTS__REPH_ENCODING_EXPLICIT:
          if((ScanGlyphIndex >= 3) &&
             (Second->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT) &&
             (Third->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_ZWJ))
          {
            kbts_glyph Scratch[3];
            Scratch[0] = *FirstGlyphs[0];
            Scratch[1] = *FirstGlyphs[1];
            Scratch[2] = *FirstGlyphs[2];

            if(kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Rphf, 0, Scratch, 3))
            {
              OnePastRephIndex = 3;
            }
          }
          break;
        }

        // Extend the reph with suffixed joiners.
        if(OnePastRephIndex)
        {
          OnePastReph = FirstGlyphs[OnePastRephIndex - 1]->Next;
          while(kbts__GlyphIsValid(Storage, OnePastReph) &&
                KBTS__IN_SET64(OnePastReph->SyllabicClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_ZWJ)
                                                                       (KBTS_INDIC_SYLLABIC_CLASS_ZWNJ))))
          {
            OnePastReph = OnePastReph->Next;
          }
        }
      }

      kbts__feature *Pref = Config->Pref;
      kbts_glyph *BaseGlyph = OnePastLastSyllableGlyph;
      kbts_glyph *LastConsonant = 0;
      kbts__syllabic_position LastConsonantPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;
      if(Config->DottedCircle.Id && (BrokenState & 1))
      {
        BaseGlyph = kbts__InsertGlyphBefore(Storage, OnePastReph, &Config->DottedCircle);
        if(!BaseGlyph)
        {
          goto OutOfMemory;
        }

        BaseGlyph->UserIdOrCodepointIndex = OnePastReph->UserIdOrCodepointIndex;
      }
      else
      {
        // Going backwards, tag blwf and pstf consonants until we get to the base.
        kbts_glyph Scratch[3];
        Scratch[0] = Config->Virama;
        Scratch[2] = Config->Virama;

        kbts__feature *Locl = Config->Locl;
        kbts__feature *Vatu = Config->Vatu;

        // pstf forms come last, then blwf.
        kbts__feature *SectionFeature = Config->Pstf;
        kbts__syllabic_position SectionPosition = KBTS__SYLLABIC_POSITION_POSTBASE_CONSONANT;
        // If we see no consonant/matra, then surely we want to attach to the base.
        kbts__syllabic_position SyllabicPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;
        kbts_indic_syllabic_class LastClass = KBTS_INDIC_SYLLABIC_CLASS_COUNT;

        for(Glyph = OnePastLastSyllableGlyph->Prev;
            ;
            Glyph = Glyph->Prev)
        {
          kbts_indic_syllabic_class Class = Glyph->SyllabicClass;

          switch(Class)
          {
          case KBTS_INDIC_SYLLABIC_CLASS_CONSONANT:
          case KBTS_INDIC_SYLLABIC_CLASS_RA:
          case KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_WITH_STACKER:
          case KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL:
            // Apply locl first.
            Scratch[1] = kbts__Substitute1(Scratchpad, Config, Storage, LookupList, Locl, KBTS__SKIP_FLAG_ZWNJ | KBTS__SKIP_FLAG_ZWJ, Glyph);

            // Microsoft says to "move backwards until a consonant is found that does not have a below-base
            // or post-base form".
            // As with everything else the spec says, it is wrong. There are cases in which the only consonant
            // in a syllable has a below-base or post-base form. In those cases, we still want them to be the
            // syllable base.
            // So, as we sweep backward, set the base index on consonants unconditionally.
            // @Robustness: Do we want to update Base only if we do not match Pref/Vatu?
            BaseGlyph = Glyph;

            if(kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Pref, 0, Scratch, 2) ||
               kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Pref, 0, Scratch + 1, 2) ||
               kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Vatu, 0, Scratch, 2) ||
               kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Vatu, 0, Scratch + 1, 2))
            {
              SyllabicPosition = KBTS__SYLLABIC_POSITION_POSTBASE_CONSONANT;
            }
            else
            {
              for(;;)
              {
                if(kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, SectionFeature, 0, Scratch, 2) ||
                   kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, SectionFeature, 0, Scratch + 1, 2))
                {
                  SyllabicPosition = SectionPosition;
                  break;
                }
                else if(SectionPosition == KBTS__SYLLABIC_POSITION_POSTBASE_CONSONANT)
                {
                  SectionFeature = Config->Blwf;
                  SectionPosition = KBTS__SYLLABIC_POSITION_BELOWBASE_CONSONANT;
                  // Retry with Blwf.
                }
                else
                {
                  goto DoneScanningForBase;
                }
              }
            }

            if(!LastConsonant)
            {
              LastConsonant = Glyph;
              LastConsonantPosition = SyllabicPosition;
            }

            Glyph->SyllabicPosition = SyllabicPosition;
            break;

          case KBTS_INDIC_SYLLABIC_CLASS_VOWEL:
          case KBTS_INDIC_SYLLABIC_CLASS_PLACEHOLDER:
          case KBTS_INDIC_SYLLABIC_CLASS_DOTTED_CIRCLE:
            BaseGlyph = Glyph;
            goto DoneScanningForBase;
            break;

          case KBTS_INDIC_SYLLABIC_CLASS_HALANT:
            if(LastClass == KBTS_INDIC_SYLLABIC_CLASS_ZWJ)
            {
              // Explicit half form.
              // Since half forms are always before the base, we can safely stop here.
              goto DoneScanningForBase;
            }
            [[fallthrough]];
          case KBTS_INDIC_SYLLABIC_CLASS_NUKTA:
          case KBTS_INDIC_SYLLABIC_CLASS_ZWJ:
          case KBTS_INDIC_SYLLABIC_CLASS_ZWNJ:
            // @Incomplete: Register Shifter
            Glyph->SyllabicPosition = SyllabicPosition;
            break;
          }

          LastClass = Class;
          if(Glyph == OnePastReph)
          {
            break;
          }
        }
      DoneScanningForBase:;
      }

      // Fix reph position now.
      if(OnePastReph != FirstGlyph)
      {
        kbts__syllabic_position RephPosition = KBTS__SYLLABIC_POSITION_RA_TO_BECOME_REPH;
        kbts_glyph_flags Flags = RephFlags;
        kbts_un RephGlyphCount = OnePastRephIndex;
        if(BaseGlyph == OnePastLastSyllableGlyph)
        {
          RephPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;
          Flags = 0;

          BaseGlyph = OnePastReph = FirstGlyph;
        }

        KBTS__FOR(GlyphIndex, 0, RephGlyphCount)
        {
          kbts_glyph *RephGlyph = FirstGlyphs[GlyphIndex];
          RephGlyph->SyllabicPosition = RephPosition;
          RephGlyph->Flags |= Flags;
        }
      }

      if(BaseGlyph != OnePastLastSyllableGlyph)
      {
        BaseGlyph->SyllabicPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;

        if(!LastConsonant)
        {
          LastConsonant = BaseGlyph;
          // LastConsonantPosition is already set to SYLLABLE_BASE.
        }
      }

      { // Reorder marks.
        // @Cleanup @Speed: Supposedly, NORMALIZE already does this...
        kbts_glyph *ReorderGlyph = OnePastLastSyllableGlyph->Prev;
        while(ReorderGlyph != OneBeforeSyllableGlyph)
        {
          if(ReorderGlyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_NUKTA)
          {
            kbts_glyph *Prev = ReorderGlyph->Prev;

            while((Prev != OneBeforeSyllableGlyph) &&
                  KBTS__IN_SET64(Prev->SyllabicClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_HALANT)
                                                                  (KBTS_INDIC_SYLLABIC_CLASS_VEDIC_SIGN))))
            {
              kbts_glyph *NextPrev = Prev->Prev;

              KBTS__DLLIST_SWAP(Prev, Prev->Next);

              Prev = NextPrev;
            }

            ReorderGlyph = Prev;
          }
          else
          {
            ReorderGlyph = ReorderGlyph->Prev;
          }
        }
      }

      { // @Temporary @Cleanup
        // Left matras should be ordered backwards.
        // We want to bake this ordering into our sort, so we increase our syllabic position bits
        // and sub-order matras with the low nibble. (There should only be 4 matras tops, anyway.)
        kbts_un LeftMatraCount = 0;
        for(Glyph = OneBeforeSyllableGlyph->Next;
            Glyph != OnePastLastSyllableGlyph;
            Glyph = Glyph->Next)
        {
          kbts_un SyllabicPosition = Glyph->SyllabicPosition;

          SyllabicPosition <<= 4;

          if(SyllabicPosition == (KBTS__SYLLABIC_POSITION_PREBASE_MATRA << 4))
          {
            SyllabicPosition += (15 - LeftMatraCount++) & 0xF;
          }

          Glyph->SyllabicPosition = (kbts_u8)SyllabicPosition;
        }
      }

      { // Attach stuff to the right of consonants/matras.
        // Pre-base consonants, the base consonant, and matras all have right attachments,
        // while post-base consonants have left attachments.
        // Since matras always come after all consonants, we try to separate the buffer into three parts:
        // a pre-base+base part (right attachments), a post-base consonant part (left attachments), and
        // a post-consonant part (right attachments again).
        // This part handles right attachments. Left attachments were handled in the base syllable search.
        kbts__attach_state States[2] = {
          {
            KBTS__SYLLABIC_POSITION_RA_TO_BECOME_REPH << 4,
            KBTS__SYLLABIC_POSITION_RA_TO_BECOME_REPH << 4,
            KBTS_INDIC_SYLLABIC_CLASS_COUNT,
            OnePastReph,
            BaseGlyph,
            OnePastReph,
          },
          {
            (kbts_u8)(LastConsonantPosition << 4),
            (kbts_u8)(LastConsonantPosition << 4),
            KBTS_INDIC_SYLLABIC_CLASS_COUNT,
            LastConsonant ? LastConsonant->Next : OnePastLastSyllableGlyph,
            OnePastLastSyllableGlyph,
            LastConsonant ? LastConsonant->Next : OnePastLastSyllableGlyph,
          },
        };
        for(;;)
        {
          int Done = 1;

          KBTS__FOR(StateIndex, 0, KBTS__ARRAY_LENGTH(States))
          {
            kbts__attach_state *Attach = &States[StateIndex];

            if(Attach->At != Attach->OnePastLast)
            {
              Glyph = Attach->At;

              kbts_indic_syllabic_class Class = Glyph->SyllabicClass;
              switch(Class)
              {
              case KBTS_INDIC_SYLLABIC_CLASS_CONSONANT:
              case KBTS_INDIC_SYLLABIC_CLASS_RA:
              case KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_WITH_STACKER:
              case KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL:
                // This only happens in the pre-base state.
                Glyph->SyllabicPosition = (KBTS__SYLLABIC_POSITION_PREBASE_CONSONANT << 4);
                Attach->CurrentPosition = (KBTS__SYLLABIC_POSITION_PREBASE_CONSONANT << 4);
                break;

              case KBTS_INDIC_SYLLABIC_CLASS_MATRA_POST:
                // This specific category (which is composed of a single character) may come after
                // a syllable modifier in a sequence like Consonant-SyllableModifier-MatraPost.
                // In this very particular case (!), the syllable modifier is attached _to the matra_,
                // and not to the consonant.
                if(Attach->LastClass == KBTS_INDIC_SYLLABIC_CLASS_SYLLABLE_MODIFIER)
                {
                  Glyph->Prev->SyllabicPosition = Glyph->SyllabicPosition;
                }
                [[fallthrough]];
              case KBTS_INDIC_SYLLABIC_CLASS_MATRA:
                Attach->CurrentPosition = Glyph->SyllabicPosition;
                if((Attach->CurrentPosition >> 4) != KBTS__SYLLABIC_POSITION_PREBASE_MATRA)
                {
                  Attach->LastPositionThatWasNotPreBaseMatra = Attach->CurrentPosition;
                }
                break;

              case KBTS_INDIC_SYLLABIC_CLASS_HALANT:
                if((Attach->CurrentPosition >> 4) == KBTS__SYLLABIC_POSITION_PREBASE_MATRA)
                {
                  // Uniscribe does not reorder halants with pre-base matras. Not sure why.
                  Glyph->SyllabicPosition = Attach->LastPositionThatWasNotPreBaseMatra;
                  break;
                }
                [[fallthrough]];
              case KBTS_INDIC_SYLLABIC_CLASS_NUKTA:
              case KBTS_INDIC_SYLLABIC_CLASS_ZWJ:
              case KBTS_INDIC_SYLLABIC_CLASS_ZWNJ:
                // @Incomplete: Register Shifter
                Glyph->SyllabicPosition = Attach->CurrentPosition;
                break;
              }

              Attach->LastClass = Class;
              Attach->At = Glyph->Next;
              Done = 0;
            }
          }

          if(Done)
          {
            break;
          }
        }
      }

      { // Do the sort!
        // NOTE: It is important that we sort _now_, because some characters will be reordered across the base from
        // where they started, which can change which features will apply to them.
        KBTS__DLLIST_SORT(OneBeforeSyllableGlyph->Next, OnePastLastSyllableGlyph, SyllabicPosition);

#ifdef KBTS_SANITY_CHECK
        {
          kbts_glyph *Glyph0 = OneBeforeSyllableGlyph->Next;
          if(Glyph0 != OnePastLastSyllableGlyph)
          {
            for(kbts_glyph *Glyph1 = Glyph0->Next;
                kbts__GlyphIsValid(C, Glyph1);
                Glyph1 = Glyph1->Next)
            {
              if(Glyph1 != OnePastLastSyllableGlyph)
              {
                KBTS_ASSERT(Glyph0->SyllabicPosition <= Glyph1->SyllabicPosition);
              }
              else
              {
                break;
              }
            }
          }
        }
        #endif
      }

      // @Temporary @Cleanup
      // Revert our syllabic position shift for now.
      for(Glyph = OneBeforeSyllableGlyph->Next;
          Glyph != OnePastLastSyllableGlyph;
          Glyph = Glyph->Next)
      {
        Glyph->SyllabicPosition >>= 4;
      }

      // This is what Harfbuzz does:

      // - NUKT, AKHN, RKRF, VATU, CJCT are active for all characters, but they count ZWJ/ZWNJ in their sequence
      // lookups.
      // -   Note that, by default, Harfbuzz skips ZWJ/ZWNJ in sequence lookups, and selectively disables it for CJCT.
      // -   Anyway, since these are active for all characters, we don't need flags for them.

      // (RPHF was already handled before sorting.)

      { // All pre-base glyphs get HALF, which is then selectively disabled in front of ZWNJs.
        kbts_glyph_flags BaseFlags = 0;

        if(!kbts__IndicScriptProperties_BlwfPostOnly(IndicScriptProperties))
        {
          BaseFlags = KBTS_GLYPH_FLAG_BLWF;
        }

        kbts_indic_syllabic_class LastClass = 0;
        for(Glyph = BaseGlyph->Prev;
            Glyph != OneBeforeSyllableGlyph;
            Glyph = Glyph->Prev)
        {
          kbts_glyph_flags Flags = BaseFlags;

          if(LastClass != KBTS_INDIC_SYLLABIC_CLASS_ZWNJ)
          {
            Flags |= KBTS_GLYPH_FLAG_HALF;
          }

          Glyph->Flags |= Flags;
          LastClass = Glyph->SyllabicClass;
        }
      }

      // All post-base glyphs get BLWF, ABVF, PSTF. Some get PREF.
      kbts_glyph Scratch[2];
      std::memset(Scratch, 0, sizeof(Scratch));
      kbts_glyph *LastGlyph; LastGlyph = 0;
      for(Glyph = BaseGlyph->Next;
          Glyph != OnePastLastSyllableGlyph;
          Glyph = Glyph->Next)
      {
        // It is tempting to apply PREF to every glyph after the base.
        // However, the PREF flag is also used to find the syllable base again in EndCluster,
        // so we have to be precise with it.
        Scratch[1] = *Glyph;
        if(kbts__WouldSubstitute(Scratchpad, Config, Storage, LookupList, Frames, Pref, 0, Scratch, 2))
        {
          if(LastGlyph)
          {
            LastGlyph->Flags |= KBTS_GLYPH_FLAG_PREF;
          }

          Glyph->Flags |= KBTS_GLYPH_FLAG_PREF;
        }

        Glyph->Flags |= (KBTS_GLYPH_FLAG_BLWF | KBTS_GLYPH_FLAG_ABVF | KBTS_GLYPH_FLAG_PSTF);
        Scratch[0] = Scratch[1];
        LastGlyph = Glyph;
      }

      // The base only inherits stuff after it, up to whatever and not including what was grabbed by
      // post-base consonants.
      if(BaseGlyph != OnePastLastSyllableGlyph)
      {
        BaseGlyph->SyllabicPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;

        kbts_u64 Classes = (1ull << KBTS_INDIC_SYLLABIC_CLASS_HALANT) |
                           (1ull << KBTS_INDIC_SYLLABIC_CLASS_VEDIC_SIGN) |
                           (1ull << KBTS_INDIC_SYLLABIC_CLASS_NUKTA) |
                           (1ull << KBTS_INDIC_SYLLABIC_CLASS_ZWJ) |
                           (1ull << KBTS_INDIC_SYLLABIC_CLASS_ZWNJ);

        kbts_glyph *Next = BaseGlyph->Next;
        while((Next != OnePastLastSyllableGlyph) &&
              (Next->SyllabicPosition < KBTS__SYLLABIC_POSITION_SYLLABLE_BASE) &&
              ((1ull << Next->SyllabicClass) & Classes))
        {
          Next->SyllabicPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;

          Next = Next->Next;
        }
      }

      Result = OnePastLastSyllableGlyph;
      Scratchpad->RealCluster = 1;
    }
  } break;

  case KBTS_SHAPER_USE:
  {
    int NonCluster = 0;
    while(kbts__GlyphIsValid(Storage, Glyph) &&
          ((Glyph->UseClass == KBTS_USE_SYLLABIC_CLASS_OTHER) ||
           (Glyph->UseClass == KBTS_USE_SYLLABIC_CLASS_CONS_FINAL_MOD_POST)))
    {
      NonCluster = 1;

      Glyph = Glyph->Next;
    }

    if(!NonCluster)
    {
      // Parse a real cluster.
      kbts_u8 State = 0;

      kbts_glyph *StartGlyph = Glyph;
      while(kbts__GlyphIsValid(Storage, Glyph) &&
            (State < KBTS_USE_STATE_s0))
      {
        if(Glyph->UseClass < KBTS_USE_SYLLABIC_CLASS_COUNT)
        {
          enum {IgnoreMask = KBTS_UNICODE_FLAG_DEFAULT_IGNORABLE | KBTS_UNICODE_FLAG_NON_SPACING_MARK};

          if((Glyph->Codepoint != 0x200D) &&
             ((Glyph->UnicodeFlags & IgnoreMask) != IgnoreMask))
          {
            State = kbts_UseTransition[Glyph->UseClass][State];
            // @Incomplete: Remove this!!!
            State -= 1;
          }

          Glyph = Glyph->Next;
        }
        else
        {
          break;
        }
      }

      if(State >= KBTS_USE_STATE_s0)
      {
        Glyph = Glyph->Prev;
      }
      if(kbts__GlyphIsValid(Storage, Glyph) &&
         (Glyph->UseClass == KBTS_USE_SYLLABIC_CLASS_ZWNJ))
      {
        Glyph = Glyph->Next;
      }
      if(Glyph == StartGlyph)
      {
        Glyph = Glyph->Next;
      }

      Scratchpad->RealCluster = 1;
    }

    Result = Glyph;
  } break;

  case KBTS_SHAPER_KHMER:
  {
    int NonCluster = 0;
    while(kbts__GlyphIsValid(Storage, Glyph) &&
          ((Glyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_OTHER) ||
           (Glyph->SyllabicClass >= KBTS_KHMER_SYLLABIC_CLASS_COUNT)))
    {
      Glyph = Glyph->Next;
      NonCluster = 1;
    }

    Result = Glyph;

    if(!NonCluster)
    {
      kbts_u8 State = 0;
      kbts_glyph *FirstGlyph = Glyph;
      kbts_glyph *OneBeforeSyllableGlyph = Glyph->Prev;

      while(kbts__GlyphIsValid(Storage, Glyph) &&
            (State < KBTS_KHMER_SYLLABIC_STATE_COUNT))
      {
        kbts_indic_syllabic_class Class = Glyph->SyllabicClass;

        if(Class < KBTS_KHMER_SYLLABIC_CLASS_COUNT)
        {
          State = kbts_KhmerSyllabicTransition[Class][State];
          // @Incomplete: Remove this!
          State -= 1;
          Glyph = Glyph->Next;
        }
        else
        {
          break;
        }
      }

      if(State >= KBTS_KHMER_SYLLABIC_STATE_COUNT)
      {
        Glyph = Glyph->Prev;
      }
      if(Glyph == FirstGlyph)
      {
        Glyph = Glyph->Next;
      }

      kbts_glyph *OnePastLastSyllableGlyph = Glyph;

      if(Config->DottedCircle.Id &&
         !KBTS__IN_SET64(FirstGlyph->SyllabicClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_CONSONANT)
                                                                (KBTS_INDIC_SYLLABIC_CLASS_RA)
                                                                (KBTS_INDIC_SYLLABIC_CLASS_VOWEL)
                                                                (KBTS_INDIC_SYLLABIC_CLASS_DOTTED_CIRCLE)
                                                                (KBTS_INDIC_SYLLABIC_CLASS_PLACEHOLDER))))
      {
        // Broken cluster.
        // Insert a dotted circle.
        kbts_glyph *NewFirstGlyph = kbts__InsertGlyphBefore(Storage, FirstGlyph, &Config->DottedCircle);
        if(!NewFirstGlyph)
        {
          goto OutOfMemory;
        }

        NewFirstGlyph->UserIdOrCodepointIndex = FirstGlyph->UserIdOrCodepointIndex;
        FirstGlyph = NewFirstGlyph;
      }

      // In Khmer, the first glyph is always the base.

      kbts_glyph *PreBaseGlyphs[3];
      int SawHalantRa = 0;
      kbts_un PreBaseGlyphCount = 0;
      kbts_un Classes = 0;

      kbts_u32 AddFlags = KBTS_GLYPH_FLAG_ABVF | KBTS_GLYPH_FLAG_BLWF | KBTS_GLYPH_FLAG_PSTF;

      kbts_glyph *LastGlyph = OnePastLastSyllableGlyph;
      for(Glyph = OnePastLastSyllableGlyph->Prev;
          Glyph != OneBeforeSyllableGlyph;
          Glyph = Glyph->Prev)
      {
        kbts_indic_syllabic_class Class = Glyph->SyllabicClass;

        if(Glyph == FirstGlyph)
        {
          AddFlags = 0;
        }

        Glyph->Flags |= AddFlags;

        Classes = ((Classes << 8) | Class) & 0xFFFF;

        if(Class == KBTS_INDIC_SYLLABIC_CLASS_VOWEL_PRE)
        {
          PreBaseGlyphs[PreBaseGlyphCount++] = Glyph;
        }
        else if(!SawHalantRa && (Classes == (KBTS_INDIC_SYLLABIC_CLASS_HALANT | (KBTS_INDIC_SYLLABIC_CLASS_RA << 8))))
        {
          Glyph->Flags |= KBTS_GLYPH_FLAG_PREF;
          LastGlyph->Flags |= KBTS_GLYPH_FLAG_PREF;

          PreBaseGlyphs[PreBaseGlyphCount++] = Glyph;
          PreBaseGlyphs[PreBaseGlyphCount++] = LastGlyph;

          // All of the glyphs written so far need to be flagged with cfar.
          // @Speed: Detect the Halant-Ra sequence in the FSM loop.
          for(kbts_glyph *PostRaGlyph = LastGlyph->Next;
              PostRaGlyph != OnePastLastSyllableGlyph;
              PostRaGlyph = PostRaGlyph->Next)
          {
            PostRaGlyph->Flags |= KBTS_GLYPH_FLAG_CFAR;
          }

          SawHalantRa = 1;
        }

        LastGlyph = Glyph;
      }

      while(PreBaseGlyphCount)
      {
        kbts_glyph *PreBaseGlyph = PreBaseGlyphs[--PreBaseGlyphCount];
        KBTS__DLLIST_REMOVE(PreBaseGlyph);
        KBTS__DLLIST_INSERT_AFTER(PreBaseGlyph, OneBeforeSyllableGlyph);
      }

      Result = OnePastLastSyllableGlyph;
    }
  } break;

  case KBTS_SHAPER_MYANMAR:
  {
    int NonCluster = 0;
    while(kbts__GlyphIsValid(Storage, Glyph) &&
          ((Glyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_OTHER) ||
           (Glyph->SyllabicClass >= KBTS_MYANMAR_SYLLABIC_CLASS_COUNT)))
    {
      NonCluster = 1;
      Glyph = Glyph->Next;
    }

    if(!NonCluster)
    {
      kbts_u8 State = 0;
      kbts_glyph *FirstGlyph = Glyph;
      while(kbts__GlyphIsValid(Storage, Glyph) &&
            (State < KBTS_MYANMAR_SYLLABIC_STATE_COUNT))
      {
        kbts_indic_syllabic_class Class = Glyph->SyllabicClass;

        if(Class < KBTS_MYANMAR_SYLLABIC_CLASS_COUNT)
        {
          State = kbts_MyanmarSyllabicTransition[Class][State];
          // @Incomplete: Remove this!
          State -= 1;

          Glyph = Glyph->Next;
        }
        else
        {
          break;
        }
      }

      if(State >= KBTS_MYANMAR_SYLLABIC_STATE_COUNT)
      {
        Glyph = Glyph->Prev;
      }
      if(Glyph == FirstGlyph)
      {
        Glyph = Glyph->Next;
      }

      Scratchpad->RealCluster = 1;
    }

    Result = Glyph;
  } break;
  }

  if(0)
  {
    OutOfMemory:;
    Scratchpad->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
  }

  return Result;
}

void kbts__EndCluster(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage)
{
  kbts_shape_config *Config = Scratchpad->Config;

  switch(Config->Shaper)
  {
  case KBTS_SHAPER_INDIC:
  if(kbts__GlyphIsValid(Storage, Storage->GlyphSentinel.Next))
  {
    kbts__indic_script IndicScript = kbts__IndicScriptFromScript(Config->Script);
    kbts_u64 IndicScriptProperties = kbts__IndicScriptProperties[IndicScript];

    // Final syllable reordering.
    // We are just copying Harfbuzz here, because I've read all the documentation I can and, frankly, I have no idea.
    kbts__feature *Pref = Config->Pref;

    kbts_u32 ViramaId = Config->Virama.Id;
    KBTS__FOR_GLYPH(Storage, Glyph)
    {
      // Harfbuzz tests for (ligated | multiplied) here.
      // I don't really get why, because, supposedly, all viramas should be
      // classified as halants regardless.
      if(ViramaId && (Glyph->Id == ViramaId))
      {
        Glyph->SyllabicClass = KBTS_INDIC_SYLLABIC_CLASS_HALANT;
        Glyph->Flags &= ~(KBTS_GLYPH_FLAG_LIGATURE | KBTS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION);
      }
      else if(Glyph->Flags & KBTS_GLYPH_FLAG_LIGATURE)
      {
        // We can't know the syllabic classes of ligatures for sure.
        Glyph->SyllabicClass = KBTS_INDIC_SYLLABIC_CLASS_COUNT;
      }
    }

    // Locate the syllable base.
    kbts_glyph *BaseGlyph = (kbts_glyph *)&Storage->GlyphSentinel;
    {
      kbts_glyph *AfterPreBase = Storage->GlyphSentinel.Next;
      while(kbts__GlyphIsValid(Storage, AfterPreBase) &&
            (AfterPreBase->SyllabicPosition < KBTS__SYLLABIC_POSITION_SYLLABLE_BASE))
      {
        AfterPreBase = AfterPreBase->Next;
      }

      if(kbts__GlyphIsValid(Storage, AfterPreBase))
      {
        BaseGlyph = AfterPreBase;

        if(Pref && kbts__GlyphIsValid(Storage, AfterPreBase->Next))
        {
          // If we find a pre-base-reordering ra, then the base is probably right after it!
          kbts_glyph *AtGlyph = AfterPreBase->Next;
          while(kbts__GlyphIsValid(Storage, AtGlyph) &&
                !(AtGlyph->Flags & KBTS_GLYPH_FLAG_PREF))
          {
            AtGlyph = AtGlyph->Next;
          }

          // If we are not a consonant, then we are attached to a consonant.
          // If we are a pref-able consonant, but we did not form a pref, then we should be right after the base.
          // Either way, we are very close to the base.
          kbts_glyph *Prefable = AtGlyph; // Read like "pref-able". :)
          if(kbts__GlyphIsValid(Storage, Prefable) &&
             (!(Prefable->Flags & KBTS_GLYPH_FLAG_GENERATED_BY_GSUB) ||
              !(Prefable->Flags & KBTS_GLYPH_FLAG_LIGATURE) ||
              (Prefable->Flags & KBTS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION)))
          {
            while(kbts__GlyphIsValid(Storage, Prefable) &&
                  (Prefable->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT))
            {
              Prefable = Prefable->Next;
            }

            if(kbts__GlyphIsValid(Storage, Prefable))
            {
              Prefable->SyllabicPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;
              BaseGlyph = Prefable;
              // Fall through to the Malayalam test.
            }
          }
        }

        if(Config->Script == KBTS_SCRIPT_MALAYALAM)
        {
          // In Malayalam, the base is after below-base forms.
          // (We actually just give all below-base forms the base pos.)
          // @Speed: This would be way simpler with a null sentinel at the end of Glyphs!
          kbts_glyph *AtGlyph = BaseGlyph->Next;
          while(kbts__GlyphIsValid(Storage, AtGlyph))
          {
            while(kbts__GlyphIsValid(Storage, AtGlyph) &&
                  KBTS__IN_SET64(AtGlyph->SyllabicClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_ZWJ)
                                                                     (KBTS_INDIC_SYLLABIC_CLASS_ZWNJ))))
            {
              AtGlyph = AtGlyph->Next;
            }

            if(kbts__GlyphIsValid(Storage, AtGlyph) &&
               (AtGlyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT))
            {
              AtGlyph = AtGlyph->Next;
            }
            else
            {
              break;
            }

            while(kbts__GlyphIsValid(Storage, AtGlyph) &&
                  KBTS__IN_SET64(AtGlyph->SyllabicClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_ZWJ)
                                                                     (KBTS_INDIC_SYLLABIC_CLASS_ZWNJ))))
            {
              AtGlyph = AtGlyph->Next;
            }

            if(kbts__GlyphIsValid(Storage, AtGlyph))
            {
              if(kbts__SyllabicClassIsConsonant(AtGlyph->SyllabicClass) &&
                 (AtGlyph->SyllabicPosition == KBTS__SYLLABIC_POSITION_BELOWBASE_CONSONANT))
              {
                AtGlyph->SyllabicPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;
                BaseGlyph = AtGlyph;
                // Do not break; keep matching below-base forms.
              }
            }
          }
        }
      }

      if(kbts__GlyphIsValid(Storage, BaseGlyph) &&
         kbts__GlyphIsValid(Storage, BaseGlyph->Prev) &&
         (BaseGlyph->SyllabicPosition > KBTS__SYLLABIC_POSITION_SYLLABLE_BASE))
      {
        BaseGlyph = BaseGlyph->Prev;
      }

      if(!kbts__GlyphIsValid(Storage, BaseGlyph) &&
        (BaseGlyph->Prev->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_ZWJ))
      {
        BaseGlyph = BaseGlyph->Prev;
      }

      if(kbts__GlyphIsValid(Storage, BaseGlyph))
      {
        while(kbts__GlyphIsValid(Storage, BaseGlyph->Prev) &&
              KBTS__IN_SET64(BaseGlyph->SyllabicClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_NUKTA)
                                                                   (KBTS_INDIC_SYLLABIC_CLASS_HALANT))))
        {
          BaseGlyph = BaseGlyph->Prev;
        }
      }
    }

    // Reorder matras.
    if(kbts__GlyphIsValid(Storage, BaseGlyph->Prev) &&
       (Storage->GlyphSentinel.Prev != Storage->GlyphSentinel.Next) /* GlyphCount > 1 */)
    {
      kbts_glyph *FirstGlyph = Storage->GlyphSentinel.Next;
      kbts_glyph *To = BaseGlyph->Prev;
      if(!kbts__GlyphIsValid(Storage, BaseGlyph))
      {
        To = To->Prev;
      }

      if((Config->Script != KBTS_SCRIPT_MALAYALAM) &&
         (Config->Script != KBTS_SCRIPT_TAMIL))
      {
        kbts_glyph *LastGlyph = To->Next;

        for(;;)
        {
          while((To != FirstGlyph) &&
                !KBTS__IN_SET64(To->SyllabicClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_MATRA)
                                                               (KBTS_INDIC_SYLLABIC_CLASS_MATRA_POST)
                                                               (KBTS_INDIC_SYLLABIC_CLASS_HALANT))))
          {
            LastGlyph = To;
            To = To->Prev;
          }

          if((To->SyllabicClass != KBTS_INDIC_SYLLABIC_CLASS_HALANT) ||
             (To->SyllabicPosition == KBTS__SYLLABIC_POSITION_PREBASE_MATRA))
          {
            // We have nothing to move.
            To = FirstGlyph;

            break;
          }
          else if((To != FirstGlyph) &&
                  kbts__GlyphIsValid(Storage, LastGlyph) &&
                  (LastGlyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_ZWJ))
          {
            // Zwj+Halant cancels matra movement when the Halant is not attached to the matra.
            To = To->Prev;
          }
          else
          {
            break;
          }
        }
      }

      if((To != FirstGlyph) &&
         (To->SyllabicPosition != KBTS__SYLLABIC_POSITION_PREBASE_MATRA))
      {
        for(kbts_glyph *Matra = To->Prev;
            kbts__GlyphIsValid(Storage, Matra);
            )
        {
          kbts_glyph *MatraPrev = Matra->Prev;

          if(Matra->SyllabicPosition == KBTS__SYLLABIC_POSITION_PREBASE_MATRA)
          {
            KBTS__DLLIST_REMOVE(Matra);
            KBTS__DLLIST_INSERT_AFTER(Matra, To);

            To = Matra->Prev;
          }

          Matra = MatraPrev;
        }
      }
    }

    // Reorder reph.
    // We should only reorder reph when it is a single Repha glyph, and not a Ra sequence.
    kbts_glyph *First = Storage->GlyphSentinel.Next;
    kbts_glyph *Second = First->Next;
    if((First->SyllabicPosition == KBTS__SYLLABIC_POSITION_RA_TO_BECOME_REPH) &&
       kbts__GlyphIsValid(Storage, Second) &&
       (Second->SyllabicPosition != KBTS__SYLLABIC_POSITION_RA_TO_BECOME_REPH))
    {
      kbts__reph_position RephPosition = kbts__IndicScriptProperties_RephPosition(IndicScriptProperties);
      kbts_glyph *To = 0;

      for(kbts_glyph *Glyph = First;
          Glyph != BaseGlyph;
          )
      {
        kbts_glyph *Next = Glyph->Next;

        if(Glyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT)
        {
          To = Glyph;

          if(Next != BaseGlyph)
          {
            kbts_u8 NextClass = Next->SyllabicClass;

            if((NextClass == KBTS_INDIC_SYLLABIC_CLASS_ZWJ) ||
               (NextClass == KBTS_INDIC_SYLLABIC_CLASS_ZWNJ))
            {
              To = Next;
            }
          }

          break;
        }

        Glyph = Next;
      }

      if(!To)
      {
        // @Cleanup: We can merge these loops.
        if(RephPosition == KBTS__REPH_POSITION_AFTER_SUBJOINED)
        {
          for(kbts_glyph *Glyph = BaseGlyph;
              kbts__GlyphIsValid(Storage, Glyph);
              Glyph = Glyph->Next)
          {
            kbts_u8 SyllabicPosition = Glyph->SyllabicPosition;

            if(KBTS__IN_SET(SyllabicPosition, KBTS__SET32((KBTS__SYLLABIC_POSITION_POSTBASE_CONSONANT)
                                                        (KBTS__SYLLABIC_POSITION_AFTER_POST)
                                                        (KBTS__SYLLABIC_POSITION_SMVD))))
            {
              To = Glyph->Prev;

              break;
            }
          }
        }
        else if(RephPosition == KBTS__REPH_POSITION_AFTER_MAIN)
        {
          for(kbts_glyph *Glyph = BaseGlyph;
              kbts__GlyphIsValid(Storage, Glyph);
              Glyph = Glyph->Next)
          {
            if(Glyph->SyllabicPosition > KBTS__SYLLABIC_POSITION_AFTER_MAIN)
            {
              To = Glyph->Prev;

              break;
            }
          }
        }
      }

      if(!To)
      {
        // As a fallback, move reph to the end of the syllable.
        for(kbts_glyph *Glyph = Storage->GlyphSentinel.Prev;
            kbts__GlyphIsValid(Storage, Glyph);
            Glyph = Glyph->Prev)
        {
          if(Glyph->SyllabicPosition != KBTS__SYLLABIC_POSITION_SMVD)
          {
            To = Glyph;

            break;
          }
        }

        // Matras will still come after reph.
        kbts_glyph *Glyph = To;
        if(Glyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT)
        {
          for(kbts_glyph *Matra = BaseGlyph->Next;
              Matra != To;
              Matra = Matra->Next)
          {
            kbts_u8 Class = Matra->SyllabicClass;

            if(KBTS__IN_SET64(Class, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_MATRA)
                                                 (KBTS_INDIC_SYLLABIC_CLASS_MATRA_POST)
                                                 (KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL))))
            {
              To = To->Prev;
            }
          }
        }
      }

      if(To &&
         (First != To))
      {
        // Do the reorder!
        KBTS__DLLIST_REMOVE(First);
        KBTS__DLLIST_INSERT_AFTER(First, To);
      }
    }

    // Reorder pre-base-reordering consonants.
    if(Pref)
    {
      First = Storage->GlyphSentinel.Next;
      kbts_glyph *PrefGlyph = 0;

      for(kbts_glyph *Glyph = BaseGlyph->Next;
          kbts__GlyphIsValid(Storage, Glyph);
          Glyph = Glyph->Next)
      {
        if(Glyph->Flags & KBTS_GLYPH_FLAG_PREF)
        {
          PrefGlyph = Glyph;

          break;
        }
      }

      if(PrefGlyph)
      {
        // Harfbuzz says the ideal is to check that this glyph was generated by the pref feature specifically,
        // but then just uses a generic flag like this.
        // The ideal solution would not be very difficult to implement!
        if(PrefGlyph->Flags & KBTS_GLYPH_FLAG_GENERATED_BY_GSUB)
        {
          kbts_glyph *To = First;

          kbts_glyph *Last = BaseGlyph;
          for(kbts_glyph *Glyph = BaseGlyph->Prev;
              kbts__GlyphIsValid(Storage, Glyph);
              Glyph = Glyph->Prev)
          {
            kbts_u8 Class = Glyph->SyllabicClass;

            if(KBTS__IN_SET64(Class, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_MATRA)
                                                 (KBTS_INDIC_SYLLABIC_CLASS_MATRA_POST)
                                                 (KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_MEDIAL)
                                                 (KBTS_INDIC_SYLLABIC_CLASS_HALANT))))
            {
              To = Last;

              break;
            }

            Last = Glyph;
          }

          if(To != First)
          {
            kbts_glyph *Prev = To->Prev;
            kbts_u8 CurrentClass = To->SyllabicClass;

            if((Prev->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT) &&
               KBTS__IN_SET64(CurrentClass, KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_ZWJ)
                                                        (KBTS_INDIC_SYLLABIC_CLASS_ZWNJ))))
            {
              To = To->Next;
            }
          }

          // Do the reorder!
          KBTS__DLLIST_REMOVE(PrefGlyph);
          KBTS__DLLIST_INSERT_BEFORE(PrefGlyph, To);
        }
      }
    }

    { // Mark matras at the beginning of a word for init application.
      // It is tempting to check for this at the same time as the reph reordering, but glyphs could have been
      // reordered since then and the reordering procedure is clearly defined to happen in sequential steps.
      First = Storage->GlyphSentinel.Next; // I don't think this needs to be reloaded, but you never know.

      if((First->SyllabicPosition == KBTS__SYLLABIC_POSITION_PREBASE_MATRA) && Scratchpad->ClusterAtStartOfWord)
      {
        First->Flags |= KBTS_GLYPH_FLAG_INIT;
      }
    }
  }
  break;

  case KBTS_SHAPER_USE:
  {
    kbts_u64 PostBaseSet = KBTS__SET64((KBTS_USE_SYLLABIC_CLASS_CONS_FINAL_ABOVE)     (KBTS_USE_SYLLABIC_CLASS_CONS_FINAL_BELOW)
                                      (KBTS_USE_SYLLABIC_CLASS_CONS_FINAL_MOD_ABOVE) (KBTS_USE_SYLLABIC_CLASS_CONS_FINAL_MOD_BELOW)
                                      (KBTS_USE_SYLLABIC_CLASS_CONS_FINAL_MOD_POST)  (KBTS_USE_SYLLABIC_CLASS_CONS_MED_ABOVE)
                                      (KBTS_USE_SYLLABIC_CLASS_CONS_MED_BELOW)       (KBTS_USE_SYLLABIC_CLASS_CONS_MED_POST)
                                      (KBTS_USE_SYLLABIC_CLASS_CONS_MED_PRE)         (KBTS_USE_SYLLABIC_CLASS_VOWEL_ABOVE)
                                      (KBTS_USE_SYLLABIC_CLASS_VOWEL_BELOW)          (KBTS_USE_SYLLABIC_CLASS_VOWEL_POST)
                                      (KBTS_USE_SYLLABIC_CLASS_VOWEL_PRE)            (KBTS_USE_SYLLABIC_CLASS_VOWEL_MOD_ABOVE)
                                      (KBTS_USE_SYLLABIC_CLASS_VOWEL_MOD_BELOW)      (KBTS_USE_SYLLABIC_CLASS_VOWEL_MOD_POST)
                                      (KBTS_USE_SYLLABIC_CLASS_VOWEL_MOD_PRE));
    kbts_u64 HalantSet = KBTS__SET64((KBTS_USE_SYLLABIC_CLASS_HALANT)
                                    (KBTS_USE_SYLLABIC_CLASS_HALANT_OR_VOWEL_MODIFIER)
                                    (KBTS_USE_SYLLABIC_CLASS_INVISIBLE_STACKER));

    // In the reorderings below, we check for halants because that's what Harfbuzz does.
    // Nowhere does Microsoft mention that halants should block reorderings!
    kbts_glyph *Repha = Storage->GlyphSentinel.Next;
    if((Repha->UseClass == KBTS_USE_SYLLABIC_CLASS_REPHA) ||
       (Repha->Flags & KBTS_GLYPH_FLAG_RPHF))
    {
      kbts_glyph *To = Repha->Next;
      for(;
          kbts__GlyphIsValid(Storage, To);
          To = To->Next)
      {
        // Microsoft says that rephas are reordered "after a following full base", which is needlessly vague.
        // Harfbuzz reorders them in front of the first post-base glyph.
        if(KBTS__IN_SET64(To->UseClass, PostBaseSet) ||
           (!(To->Flags & KBTS_GLYPH_FLAG_LIGATURE) &&
            KBTS__IN_SET64(To->UseClass, HalantSet)))
        {
          break;
        }
      }

      KBTS__DLLIST_REMOVE(Repha);
      KBTS__DLLIST_INSERT_BEFORE(Repha, To);
    }

    {
      // Microsoft says that pre-base vowels and vowel modifiers should be reordered "before the base glyph
      // and, if present, before a pre-base glyph reordered via the 'pref' feature".
      // In practice, we tag 'pref'-generated glyphs with the VOWEL_PRE class so that they get reordered here.
      // Note that the final reordered glyphs end up backwards from their original order.
      kbts_glyph *PreBaseVowels[16]; // @Robustness: How many vowels can there realistically be in a single cluster?
      kbts_un PreBaseVowelCount = 0;
      kbts_u64 SawBase = 0;
      for(kbts_glyph *Glyph = Storage->GlyphSentinel.Prev;
          kbts__GlyphIsValid(Storage, Glyph);
          Glyph = Glyph->Prev)
      {
        SawBase |= KBTS__IN_SET64(Glyph->UseClass, KBTS__SET64((KBTS_USE_SYLLABIC_CLASS_BASE)
                                                             (KBTS_USE_SYLLABIC_CLASS_BASE_OTHER)
                                                             (KBTS_USE_SYLLABIC_CLASS_BASE_NUM)));

        kbts_u32 Flags = Glyph->Flags;
        // Only accept the first glyphs produced by multiple substitutions.
        if(((Flags & KBTS_GLYPH_FLAG_FIRST_IN_MULTIPLE_SUBSTITUTION) ||
            !(Flags & KBTS_GLYPH_FLAG_MULTIPLE_SUBSTITUTION)) &&
           (KBTS__IN_SET64(Glyph->UseClass, KBTS__SET64((KBTS_USE_SYLLABIC_CLASS_VOWEL_PRE)
                                                      (KBTS_USE_SYLLABIC_CLASS_VOWEL_MOD_PRE))) ||
            (Flags & KBTS_GLYPH_FLAG_PREF)))
        {
          if(PreBaseVowelCount < KBTS__ARRAY_LENGTH(PreBaseVowels))
          {
            PreBaseVowels[PreBaseVowelCount++] = Glyph;
          }
        }
        else if(!(Glyph->Flags & KBTS_GLYPH_FLAG_LIGATURE) &&
                KBTS__IN_SET64(Glyph->UseClass, HalantSet))
        {
          // Reordering stops at halants, apparently.
          // We want to write the vowels in the reverse order they appear in the glyph sequence.
          // Since we are iterating backwards, they already _are_ backwards in the PreBaseVowels array,
          // so there's no need to do anything.
          kbts_glyph *InsertAfter = Glyph;
          KBTS__FOR(PreBaseVowelIndex, 0, PreBaseVowelCount)
          {
            kbts_glyph *PreBaseVowel = PreBaseVowels[PreBaseVowelIndex];

            KBTS__DLLIST_REMOVE(PreBaseVowel);
            KBTS__DLLIST_INSERT_AFTER(PreBaseVowel, InsertAfter);
            InsertAfter = PreBaseVowel;
          }
          PreBaseVowelCount = 0;

          // Valid bases only show up before halants.
          SawBase = 0;
        }
      }

      kbts_glyph *DottedCircleInsertBefore = Storage->GlyphSentinel.Next;

      { // Flush the rest of the vowels.
        kbts_glyph *InsertAfter = (kbts_glyph *)&Storage->GlyphSentinel;
        KBTS__FOR(PreBaseVowelIndex, 0, PreBaseVowelCount)
        {
          kbts_glyph *PreBaseVowel = PreBaseVowels[PreBaseVowelIndex];

          KBTS__DLLIST_REMOVE(PreBaseVowel);
          KBTS__DLLIST_INSERT_AFTER(PreBaseVowel, InsertAfter);

          InsertAfter = PreBaseVowel;
        }
      }

      if(Scratchpad->RealCluster && !SawBase && Config->DottedCircle.Id)
      {
        kbts_glyph *DottedCircle = kbts__InsertGlyphBefore(Storage, DottedCircleInsertBefore, &Config->DottedCircle);
        if(!DottedCircle)
        {
          goto OutOfMemory;
        }

        DottedCircle->UserIdOrCodepointIndex = DottedCircleInsertBefore->UserIdOrCodepointIndex;
      }
    }
  } break;

  case KBTS_SHAPER_MYANMAR:
  if(Scratchpad->RealCluster)
  {
    kbts_glyph *BaseGlyph = (kbts_glyph *)&Storage->GlyphSentinel;
    kbts_glyph *First = BaseGlyph->Next;
    kbts_glyph *Second = First->Next;
    kbts_glyph *Third = Second->Next;
    kbts_glyph *OnePastReph = First;

    kbts_un MinimumGlyphCount = 0;

    if(kbts__GlyphIsValid(Storage, First))
    {
      MinimumGlyphCount += 1;

      if(kbts__GlyphIsValid(Storage, Second))
      {
        MinimumGlyphCount += 1;

        if(kbts__GlyphIsValid(Storage, Third))
        {
          MinimumGlyphCount += 1;
        }
      }
    }

    if((MinimumGlyphCount == 3) &&
       (First->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_RA) &&
       (Second->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_ASAT) &&
       (Third->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_HALANT))
    {
      First->SyllabicPosition = KBTS__SYLLABIC_POSITION_AFTER_MAIN;
      Second->SyllabicPosition = KBTS__SYLLABIC_POSITION_AFTER_MAIN;
      Third->SyllabicPosition = KBTS__SYLLABIC_POSITION_AFTER_MAIN;

      OnePastReph = Third->Next;
      BaseGlyph = First;
    }

    kbts_u64 BaseSet = KBTS__SET64((KBTS_INDIC_SYLLABIC_CLASS_CONSONANT)
                                   (KBTS_INDIC_SYLLABIC_CLASS_CONSONANT_WITH_STACKER)
                                   (KBTS_INDIC_SYLLABIC_CLASS_RA)
                                   (KBTS_INDIC_SYLLABIC_CLASS_VOWEL)
                                   (KBTS_INDIC_SYLLABIC_CLASS_PLACEHOLDER)
                                   (KBTS_INDIC_SYLLABIC_CLASS_DOTTED_CIRCLE));

    // Scan for a non-reph base glyph.
    for(kbts_glyph *Glyph = OnePastReph;
        kbts__GlyphIsValid(Storage, Glyph);
        Glyph = Glyph->Next)
    {
      kbts_indic_syllabic_class Class = Glyph->SyllabicClass;

      if(!kbts__GlyphIsValid(Storage, BaseGlyph) &&
         KBTS__IN_SET64(Class, BaseSet))
      {
        BaseGlyph = Glyph;

        break;
      }
    }

    // Otherwise, reph can be the base.
    // @Cleanup: I'm pretty sure this is @Duplication with the reph check above.
    if(!kbts__GlyphIsValid(Storage, BaseGlyph) &&
       (OnePastReph != First))
    {
      BaseGlyph = First;
    }

    if(kbts__GlyphIsValid(Storage, BaseGlyph))
    {
      kbts__syllabic_position LastPosition = KBTS__SYLLABIC_POSITION_SYLLABLE_BASE;
      kbts__syllabic_position SectionPosition = KBTS__SYLLABIC_POSITION_AFTER_MAIN;
      kbts_glyph *LastPreBaseMatra = (kbts_glyph *)&Storage->GlyphSentinel;
      for(kbts_glyph *Glyph = BaseGlyph->Next;
          kbts__GlyphIsValid(Storage, Glyph);
          )
      {
        kbts_glyph *Next = Glyph->Next; // Make sure we preserve the link when reversing.
        kbts__syllabic_position Position = SectionPosition;

        switch(Glyph->SyllabicClass)
        {
        case KBTS_INDIC_SYLLABIC_CLASS_MEDIAL_RA:
          Position = KBTS__SYLLABIC_POSITION_PREBASE_CONSONANT;
          break;

        case KBTS_INDIC_SYLLABIC_CLASS_VOWEL_PRE:
        {
          Position = KBTS__SYLLABIC_POSITION_PREBASE_MATRA;

          // According to Unicode 15.0:
          // For combining characters placed to the left of a base character, the combining characters start from the base
          // character and are arranged leftward.
          // Since these guys will get reordered into being pre-base, we need to flip them.
          if(kbts__GlyphIsValid(Storage, LastPreBaseMatra))
          {
            kbts__DllistReverseSublist(LastPreBaseMatra, Glyph->Next);
          }
          else
          {
            // When we reverse, this will become the "last" pre-base matra again, so we only need to set it once.
            LastPreBaseMatra = Glyph;
          }
        } break;

        case KBTS_INDIC_SYLLABIC_CLASS_VARIATION_SELECTOR:
          Position = LastPosition;
          break;

        case KBTS_INDIC_SYLLABIC_CLASS_VOWEL_BELOW:
          if(Position == KBTS__SYLLABIC_POSITION_AFTER_MAIN)
          {
            Position = KBTS__SYLLABIC_POSITION_BELOWBASE_CONSONANT;
          }
          else if(Position == KBTS__SYLLABIC_POSITION_BELOWBASE_CONSONANT)
          {
            Position = SectionPosition;
          }
          break;

        case KBTS_INDIC_SYLLABIC_CLASS_VEDIC_SIGN:
          if(Position == KBTS__SYLLABIC_POSITION_BELOWBASE_CONSONANT)
          {
            Position = KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED;
          }
          break;
        }

        if((SectionPosition == KBTS__SYLLABIC_POSITION_BELOWBASE_CONSONANT) && (Glyph->SyllabicClass == KBTS_INDIC_SYLLABIC_CLASS_VEDIC_SIGN))
        {
          SectionPosition = KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED;
          Position = SectionPosition;
        }

        Glyph->SyllabicPosition = Position;
        LastPosition = Position;
        Glyph = Next;
      }
    }

    if(MinimumGlyphCount > 1)
    {
      KBTS__DLLIST_SORT(Storage->GlyphSentinel.Next, (kbts_glyph *)&Storage->GlyphSentinel, SyllabicPosition);

      #ifdef KBTS_SANITY_CHECK
      {
        kbts_glyph *Left = C->GlyphSentinel.Next;
        kbts_glyph *Right = Left->Next;
        while(kbts__GlyphIsValid(C, Right))
        {
          kbts_glyph *Next = Right->Next;

          KBTS_ASSERT(Left->SyllabicPosition <= Right->SyllabicPosition);

          Left = Right;
          Right = Next;
        }
      }
      #endif
    }
  } break;
  }

  if(0)
  {
    OutOfMemory:;
    Scratchpad->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
  }
}

}}//qor::textshaping
