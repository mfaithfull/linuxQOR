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

// doc: docs/src/qor/essentials/text/shaping/engine/shaping_ops.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../ucd/tables.h"
#include "../segment/classification.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_access.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../engine/lookup_filter.h"
#include "../font/blob.h"
#include "../engine/script_shaper.h"
#include "../engine/glyph_list.h"
#include "../engine/glyph_storage.h"
#include "../engine/bucketed_glyphs.h"
#include "../engine/glyph_storage_ops.h"
#include "../engine/gpos_adjust.h"
#include "../engine/shaper_support.h"
#include "../engine/gsub_substitution.h"
#include "../engine/driver_support.h"
#include "../engine/shaping_ops.h"

namespace qor{ namespace textshaping{

void kbts__ExecuteOp(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage)
{
  KBTS_INSTRUMENT_FUNCTION_BEGIN;
  kbts_shape_config *Config = Scratchpad->Config;

  if(Config)
  {
    kbts_font *Font = Config->Font;
    kbts__op_kind OpKind = Scratchpad->OpKind;

    switch(OpKind)
    {
    case KBTS__OP_KIND_PRE_NORMALIZE_DOTTED_CIRCLES:
    {
      KBTS_INSTRUMENT_BLOCK_BEGIN(PRE_NORMALIZE_DOTTED_CIRCLES);

      // Before even trying to normalize anything, there are some _exceptions_ we have to take care of.
      // The USE spec gives us a list of codepoint sequences which necessitate insertion of a dotted circle.
      // These sequences are from IndicShapingInvalidClusters.txt.
      kbts_u64 Codepoints; Codepoints = 0; // 0xABBBBBCCCCCDDDDD
      KBTS__FOR_GLYPH(Storage, Glyph)
      {
        kbts_u32 NewCodepoint; NewCodepoint = Glyph->Codepoint & 0x1FFFFF;
        Codepoints = (Codepoints << 21) | NewCodepoint;

        // This switch is faster than any table lookup I could come up with in my tests.
        #define KBTS_C2(A, B) case (((kbts_u64)(A) << 21) | (kbts_u64)(B)):
        switch(Codepoints & (((kbts_u64)1 << 42) - 1))
        {
        default:
          if((Codepoints & (((kbts_u64)1 << 63) - 1)) == (((kbts_u64)0x930 << 42) | ((kbts_u64)0x94D << 21) | ((kbts_u64)0x907)))
          {
          KBTS_C2(0x905, 0x93A)
          KBTS_C2(0x905, 0x93B)
          KBTS_C2(0x905, 0x93E)
          KBTS_C2(0x905, 0x945)
          KBTS_C2(0x905, 0x946)
          KBTS_C2(0x905, 0x949)
          KBTS_C2(0x905, 0x94A)
          KBTS_C2(0x905, 0x94B)
          KBTS_C2(0x905, 0x94C)
          KBTS_C2(0x905, 0x94F)
          KBTS_C2(0x905, 0x956)
          KBTS_C2(0x905, 0x957)
          KBTS_C2(0x906, 0x93A)
          KBTS_C2(0x906, 0x945)
          KBTS_C2(0x906, 0x946)
          KBTS_C2(0x906, 0x947)
          KBTS_C2(0x906, 0x948)
          KBTS_C2(0x909, 0x941)
          KBTS_C2(0x90F, 0x945)
          KBTS_C2(0x90F, 0x946)
          KBTS_C2(0x90F, 0x947)
          KBTS_C2(0x985, 0x9BE)
          KBTS_C2(0x98B, 0x9C3)
          KBTS_C2(0x98C, 0x9E2)
          KBTS_C2(0xA05, 0xA3E)
          KBTS_C2(0xA05, 0xA48)
          KBTS_C2(0xA05, 0xA4C)
          KBTS_C2(0xA72, 0xA3F)
          KBTS_C2(0xA72, 0xA40)
          KBTS_C2(0xA72, 0xA47)
          KBTS_C2(0xA73, 0xA41)
          KBTS_C2(0xA73, 0xA42)
          KBTS_C2(0xA73, 0xA4B)
          KBTS_C2(0xA85, 0xABE)
          KBTS_C2(0xA85, 0xAC5)
          KBTS_C2(0xA85, 0xAC7)
          KBTS_C2(0xA85, 0xAC8)
          KBTS_C2(0xA85, 0xAC9)
          KBTS_C2(0xA85, 0xACB)
          KBTS_C2(0xA85, 0xACC)
          KBTS_C2(0xAC5, 0xABE)
          KBTS_C2(0xB05, 0xB3E)
          KBTS_C2(0xB0F, 0xB57)
          KBTS_C2(0xB13, 0xB57)
          KBTS_C2(0xB85, 0xBC2)
          KBTS_C2(0xC12, 0xC4C)
          KBTS_C2(0xC12, 0xC55)
          KBTS_C2(0xC3F, 0xC55)
          KBTS_C2(0xC46, 0xC55)
          KBTS_C2(0xC4A, 0xC55)
          KBTS_C2(0xC89, 0xCBE)
          KBTS_C2(0xC8B, 0xCBE)
          KBTS_C2(0xC92, 0xCCC)
          KBTS_C2(0xD07, 0xD57)
          KBTS_C2(0xD09, 0xD57)
          KBTS_C2(0xD0E, 0xD46)
          KBTS_C2(0xD12, 0xD3E)
          KBTS_C2(0xD12, 0xD57)
          KBTS_C2(0xD85, 0xDCF)
          KBTS_C2(0xD85, 0xDD0)
          KBTS_C2(0xD85, 0xDD1)
          KBTS_C2(0xD8B, 0xDDF)
          KBTS_C2(0xD8D, 0xDD8)
          KBTS_C2(0xD8F, 0xDDF)
          KBTS_C2(0xD91, 0xDCA)
          KBTS_C2(0xD91, 0xDD9)
          KBTS_C2(0xD91, 0xDDA)
          KBTS_C2(0xD91, 0xDDC)
          KBTS_C2(0xD91, 0xDDD)
          KBTS_C2(0xD91, 0xDDE)
          KBTS_C2(0xD94, 0xDDF)
          KBTS_C2(0x11005, 0x11038)
          KBTS_C2(0x1100B, 0x1103E)
          KBTS_C2(0x1100F, 0x11042)
          KBTS_C2(0x11200, 0x1122C)
          KBTS_C2(0x11200, 0x11231)
          KBTS_C2(0x11200, 0x11233)
          KBTS_C2(0x11206, 0x1122C)
          KBTS_C2(0x1122C, 0x11230)
          KBTS_C2(0x1122C, 0x11231)
          KBTS_C2(0x11240, 0x1122E)
          KBTS_C2(0x112B0, 0x112E0)
          KBTS_C2(0x112B0, 0x112E5)
          KBTS_C2(0x112B0, 0x112E6)
          KBTS_C2(0x112B0, 0x112E7)
          KBTS_C2(0x112B0, 0x112E8)
          KBTS_C2(0x11481, 0x114B0)
          KBTS_C2(0x1148B, 0x114BA)
          KBTS_C2(0x1148D, 0x114BA)
          KBTS_C2(0x114AA, 0x114B5)
          KBTS_C2(0x114AA, 0x114B6)
          KBTS_C2(0x11600, 0x11639)
          KBTS_C2(0x11600, 0x1163A)
          KBTS_C2(0x11601, 0x11639)
          KBTS_C2(0x11601, 0x1163A)
          KBTS_C2(0x11680, 0x116AD)
          KBTS_C2(0x11680, 0x116B4)
          KBTS_C2(0x11680, 0x116B5)
          KBTS_C2(0x11686, 0x116B2)
          {
            kbts_glyph *NewGlyph = kbts__InsertGlyphBefore(Storage, Glyph, &Config->DottedCircle);
            if(!NewGlyph)
            {
              goto OutOfMemory;
            }
            NewGlyph->UserIdOrCodepointIndex = Glyph->UserIdOrCodepointIndex;
          } break;
          }
        }
        #undef KBTS_C2
      }

      KBTS_INSTRUMENT_BLOCK_END(PRE_NORMALIZE_DOTTED_CIRCLES);
    } break;

    case KBTS__OP_KIND_NORMALIZE:
    {
      KBTS_INSTRUMENT_BLOCK_BEGIN(NORMALIZE);

      KBTS_INSTRUMENT_BLOCK_BEGIN(Decompose);
      { // Full NFD decomposition
        kbts_glyph *DecompositionGlyphs = (kbts_glyph *)Scratchpad->ScratchMemory;
        kbts_un CodepointsToDecomposeCount = 0;
        kbts_un InputGlyphCount = 0;

        KBTS__FOR_GLYPH(Storage, Glyph)
        {
          InputGlyphCount += 1;

          kbts_u64 GlyphDecomposition = kbts__GetUnicodeDecomposition(Glyph->Codepoint);

          if(kbts__GetDecompositionSize(GlyphDecomposition))
          {
            kbts_glyph *PrevAnchor = Glyph->Prev;

            DecompositionGlyphs[0] = *Glyph;
            CodepointsToDecomposeCount = 1;

            kbts__FreeGlyph(Scratchpad, Storage, Glyph);

            while(CodepointsToDecomposeCount)
            {
              kbts_glyph GlyphToDecompose = DecompositionGlyphs[--CodepointsToDecomposeCount];
              kbts_u64 Decomposition = 0;
              kbts_u32 DecompositionSize = 0;
              int AnyUnsupported = 0;
              kbts_glyph Decomposed[2];

              if(!(GlyphToDecompose.Flags & KBTS_GLYPH_FLAG_DO_NOT_DECOMPOSE))
              {
                Decomposition = kbts__GetUnicodeDecomposition(GlyphToDecompose.Codepoint);
                DecompositionSize = kbts__GetDecompositionSize(Decomposition);

                // Only do single decompositions if the current glyph is not supported.
                if((DecompositionSize == 2) ||
                   !GlyphToDecompose.Id)
                {
                  // Only decompose when the font supports the decomposed form.
                  KBTS__FOR(DecompositionIndex, 0, DecompositionSize)
                  {
                    kbts_glyph DecompositionGlyph = kbts_CodepointToGlyph(Font, (int)kbts__GetDecompositionCodepoint(Decomposition, DecompositionIndex), GlyphToDecompose.Config, GlyphToDecompose.UserIdOrCodepointIndex);

                    AnyUnsupported |= !DecompositionGlyph.Id;
                    Decomposed[DecompositionIndex] = DecompositionGlyph;
                  }
                }
                else
                {
                  AnyUnsupported = 1;
                }
              }

              if(AnyUnsupported | !DecompositionSize)
              {
                kbts_glyph *NewGlyph = kbts__InsertGlyphAfter(Storage, PrevAnchor, &GlyphToDecompose);
                if(!NewGlyph)
                {
                  goto OutOfMemory;
                }

                PrevAnchor = NewGlyph;
              }
              else
              {
                KBTS_ASSERT((CodepointsToDecomposeCount + DecompositionSize) <= KBTS__MAXIMUM_DECOMPOSITION_CODEPOINTS);

                if(Decomposition & KBTS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE0)
                {
                  Decomposed[0].Flags |= KBTS_GLYPH_FLAG_DO_NOT_DECOMPOSE;
                }
                if(Decomposition & KBTS_UNICODE_DECOMPOSITION_DO_NOT_RECURSE1)
                {
                  Decomposed[1].Flags |= KBTS_GLYPH_FLAG_DO_NOT_DECOMPOSE;
                }

                KBTS__FOR(DecompositionIndex, 0, DecompositionSize)
                {
                  // We reverse the glyphs here because we use a stack.
                  DecompositionGlyphs[CodepointsToDecomposeCount++] = Decomposed[DecompositionSize - 1 - DecompositionIndex];
                }
              }
            }

            Glyph = PrevAnchor;
          }
        }

        Scratchpad->ApproximateInputGlyphCount = (kbts_u32)InputGlyphCount;
        Scratchpad->ApproximateOutputGlyphCount = (kbts_u32)InputGlyphCount;
      }
      KBTS_INSTRUMENT_BLOCK_END(Decompose);

      KBTS_INSTRUMENT_BLOCK_BEGIN(Recompose);
      { // Selective recomposition.
        // The OpenType shaping documents say that Hebrew Alphabetic Presentation Form compositions aren't canonical,
        // but looking at UnicodeData.txt, it seems like they totally are, so they are handled here.
        kbts_glyph *LastBase = 0;
        kbts_un LastBaseParentCount = 0;
        kbts_un PreSlashDecimalDigitCount = 0;
        kbts_glyph *PreSlashGlyph = 0;
        kbts_glyph *DigitGlyph = 0;
        kbts_un DecimalDigitCount = 0;
        kbts_b32 InFraction = 0;
        kbts_b32 FetchedLastBaseParents = 0;
        kbts_u32 LastBaseParentsLoaded = 0;
        kbts_glyph_parent LastBaseParents[KBTS_MAXIMUM_RECOMPOSITION_PARENTS];
        kbts_u16 LastBaseParentIds[KBTS_MAXIMUM_RECOMPOSITION_PARENTS];

        kbts_u32 BeforeFractionSlashGlyphFlags = KBTS_GLYPH_FLAG_NUMR | KBTS_GLYPH_FLAG_FRAC;
        kbts_u32 AfterFractionSlashGlyphFlags = KBTS_GLYPH_FLAG_DNOM | KBTS_GLYPH_FLAG_FRAC;
        if(kbts__ShaperRtl(Config->Shaper))
        {
          // RTL needs to invert NUMR and DNOM.
          kbts_u32 Swap = BeforeFractionSlashGlyphFlags;
          BeforeFractionSlashGlyphFlags = AfterFractionSlashGlyphFlags;
          AfterFractionSlashGlyphFlags = Swap;
        }

        kbts_b32 ShouldFlip = (Scratchpad->RunDirection == KBTS_DIRECTION_RTL);

        KBTS__FOR_GLYPH(Storage, Glyph)
        {
          Glyph->Uid = kbts__NextGlyphUid(Scratchpad);

          // In RTL, mirror all glyphs when their mirror is covered.
          if(ShouldFlip &&
             (Glyph->UnicodeFlags & KBTS_UNICODE_FLAG_MIRRORED))
          {
            kbts_u32 MatchingBracketCodepoint = kbts__GetUnicodeMirrorCodepoint(Glyph->Codepoint);
            kbts_glyph MatchingBracket = kbts_CodepointToGlyph(Font, (int)MatchingBracketCodepoint, Glyph->Config, 0);
            if(MatchingBracket.Id)
            {
              kbts__SetGlyphPreserveLinksAndUserId(Glyph, &MatchingBracket);
            }
          }


          if(!Glyph->CombiningClass)
          {
            LastBase = Glyph;
            FetchedLastBaseParents = 0;
          }

          kbts_b32 Recomposed = 0;

          if(LastBase &&
             (Glyph->UnicodeFlags & KBTS_UNICODE_FLAG_RECOMPOSITION_RHS))
          {
            if(!FetchedLastBaseParents)
            {
              // From the Microsoft docs:
              // USE decomposes split vowel characters belonging to UISC = Vowel_Dependent according to character
              // decomposition mappings defined in UnicodeData.txt
              // Cluster validation, is done based on the decomposed state of a split vowel.
              //
              // (Note: our Matra corresponds to Vowel_Dependent + Pure_Killer.)
              if((Config->Shaper != KBTS_SHAPER_USE) ||
                 (LastBase->SyllabicClass != KBTS_INDIC_SYLLABIC_CLASS_MATRA))
              {
                kbts__LoadParents(LastBase, LastBaseParents, &LastBaseParentCount, &LastBaseParentsLoaded);
              }
              else
              {
                LastBaseParentCount = 0;
              }

              FetchedLastBaseParents = 1;
            }

            kbts_un DoubleRecompositionCount = LastBaseParentCount;

            KBTS_INSTRUMENT_BLOCK_BEGIN(ParentNSquaredStupidity);
            KBTS__FOR(ParentIndex, 0, DoubleRecompositionCount)
            {
              kbts_glyph_parent *Parent = &LastBaseParents[ParentIndex];
              kbts_u32 Codepoint1 = Parent->Codepoint1;

              if(Glyph->Codepoint == Codepoint1)
              {
                kbts_u16 ParentId = LastBaseParentIds[ParentIndex];

                if(!(LastBaseParentsLoaded & (1u << ParentIndex)))
                {
                  ParentId = (kbts_u16)kbts_CodepointToGlyphId(Font, (int)Parent->Codepoint);
                  LastBaseParentIds[ParentIndex] = ParentId;
                }

                if(ParentId)
                {
                  // Both match. Reclaim space.
                  kbts_glyph ParentGlyph = kbts_CodepointToGlyph(Font, (int)Parent->Codepoint, 0, 0);
                  ParentGlyph.Uid = LastBase->Uid;
                  ParentGlyph.UserIdOrCodepointIndex = LastBase->UserIdOrCodepointIndex;
                  ParentGlyph.Config = LastBase->Config;

                  kbts_glyph *Next = Glyph->Next;
                  kbts__FreeGlyph(Scratchpad, Storage, Glyph);
                  Glyph = Next;

                  Recomposed = 1;
                  kbts__SetGlyphPreserveLinksAndUserId(LastBase, &ParentGlyph);

                  // Refresh the parent list for nested recompositions.
                  kbts__LoadParents(LastBase, LastBaseParents, &LastBaseParentCount, &LastBaseParentsLoaded);

                  break;
                }
                else
                {
                  // This glyph is never good. Forget it.
                  LastBaseParents[ParentIndex] = LastBaseParents[LastBaseParentCount - 1];
                  LastBaseParentIds[ParentIndex] = LastBaseParentIds[LastBaseParentCount - 1];
                  LastBaseParentsLoaded &= ~(1u << ParentIndex);
                  LastBaseParentsLoaded |= (LastBaseParentsLoaded & (1u << (LastBaseParentCount - 1))) >> (LastBaseParentCount - 1 - ParentIndex);

                  LastBaseParentCount -= 1;
                  DoubleRecompositionCount -= 1;
                  ParentIndex -= 1;
                }
              }
            }
            KBTS_INSTRUMENT_BLOCK_END(ParentNSquaredStupidity);
          }

          // It is safe to look for fractions here, because decimal digits/the fraction slash are not marks or
          // jamos, so they should not get reordered after this pass.
          if(Glyph->UnicodeFlags & KBTS_UNICODE_FLAG_DECIMAL_DIGIT)
          {
            if(InFraction)
            {
              // We are in the post-slash part of the fraction.
              Glyph->Flags |= AfterFractionSlashGlyphFlags;
              // Only flag the pre-slash part of the fraction if there is a post-slash part.
              KBTS__FOR(DecimalDigitIndex, 0, PreSlashDecimalDigitCount)
              {
                PreSlashGlyph->Flags |= BeforeFractionSlashGlyphFlags;
                PreSlashGlyph = PreSlashGlyph->Next;
              }
              PreSlashDecimalDigitCount = 0;
            }
            if(!DecimalDigitCount)
            {
              DigitGlyph = Glyph;
            }
            DecimalDigitCount += 1;
          }
          else if((Glyph->Codepoint == 0x2044) &&
                  (!InFraction || DecimalDigitCount))
          {
            // Fraction slash.
            Glyph->Flags |= KBTS_GLYPH_FLAG_FRAC;
            PreSlashDecimalDigitCount = DecimalDigitCount;
            PreSlashGlyph = DigitGlyph;
            InFraction = DecimalDigitCount != 0;
            DecimalDigitCount = 0;
          }
          else
          {
            InFraction = 0;
          }

          if(Recomposed)
          {
            // @Robustness: This doesn't work when LastBase != Glyph->Prev, does it?
            Glyph = Glyph->Prev; // Handle recursive recomposition.
          }
        }
      }
      KBTS_INSTRUMENT_BLOCK_END(Recompose);

      KBTS_INSTRUMENT_BLOCK_BEGIN(MarkReordering);
      { // Unicode mark reordering.
        for(kbts_glyph *Glyph = Storage->GlyphSentinel.Next;
            kbts__GlyphIsValid(Storage, Glyph);
            )
        {
          kbts_u8 CombiningClass = Glyph->CombiningClass;

          if(CombiningClass)
          {
            Glyph->MarkOrdering = CombiningClass;

            kbts_glyph *SequenceGlyph = Glyph->Next;
            for(;
                kbts__GlyphIsValid(Storage, SequenceGlyph);
                SequenceGlyph = SequenceGlyph->Next)
            {
              kbts_u8 SequenceGlyphCombiningClass = SequenceGlyph->CombiningClass;
              if(SequenceGlyphCombiningClass)
              {
                SequenceGlyph->MarkOrdering = SequenceGlyphCombiningClass;
              }
              else
              {
                break;
              }
            }

            kbts_glyph *AfterSequence = SequenceGlyph;
            if(kbts__GlyphIsValid(Storage, AfterSequence))
            {
              AfterSequence = AfterSequence->Next;
            }

            KBTS__DLLIST_SORT(Glyph, SequenceGlyph, MarkOrdering);

  #ifdef KBTS_SANITY_CHECK
            {
              kbts_glyph *Glyph0 = OneBeforeSequence->Next;
              kbts_glyph *Glyph1 = Glyph0->Next;
              KBTS__FOR(SequenceIndex, 1, MarkSequenceLength)
              {
                KBTS_ASSERT(Glyph0->MarkOrdering <= Glyph1->MarkOrdering);

                Glyph0 = Glyph0->Next;
                Glyph1 = Glyph1->Next;
              }
            }
            #endif

            Glyph = AfterSequence;
          }
          else
          {
            Glyph = Glyph->Next;
          }
        }
      }
      KBTS_INSTRUMENT_BLOCK_END(MarkReordering);

      if(Config->Script == KBTS_SCRIPT_ARABIC)
      {
        enum {KBTS_REMAPPED_CCC_33 = 27};

        for(kbts_glyph *Glyph = Storage->GlyphSentinel.Next;
            kbts__GlyphIsValid(Storage, Glyph);
            )
        {
          kbts_glyph *Next = Glyph->Next;

          // Find a mark sequence.
          kbts_u8 CombiningClass = Glyph->CombiningClass;

          if(CombiningClass)
          {
            // Arabic: Reorder sequences of mark glyphs.
            //
            // From the Unicode standard:
            // - Move any shadda characters (ccc=33) to the beginning of S.
            // - If a sequence of ccc=230 characters begins with any MCM characters, move the sequence of such MCM
            // characters
            //   to the beginning of S (before any characters with ccc=33).
            // - If a sequence of ccc=220 characters begins with any MCM characters, move the sequence of such MCM
            // characters
            //   to the beginning of S (before any MCM with ccc=230 or ccc=33).
            //
            // Final ordering: 220 230 shadda other

            kbts__mcm_sequence_state Mcm220SequenceState = 0;
            kbts__mcm_sequence_state Mcm230SequenceState = 0;

            kbts_glyph *SequenceGlyph = Glyph;
            for(;
                kbts__GlyphIsValid(Storage, SequenceGlyph);
                SequenceGlyph = SequenceGlyph->Next)
            {
              kbts_u16 SequenceGlyphCombiningClass = SequenceGlyph->CombiningClass;
              kbts_u16 SequenceGlyphFlags = SequenceGlyph->UnicodeFlags;

              kbts_u8 MarkOrdering = 3;

              if(SequenceGlyphCombiningClass == KBTS_REMAPPED_CCC_33)
              {
                MarkOrdering = 2;
              }
              else if(SequenceGlyphCombiningClass == 220)
              {
                if(SequenceGlyphFlags & KBTS_UNICODE_FLAG_MODIFIER_COMBINING_MARK)
                {
                  if(Mcm220SequenceState != KBTS__MCM_SEQUENCE_STATE_OUT)
                  {
                    Mcm220SequenceState = KBTS__MCM_SEQUENCE_STATE_IN;
                  }
                }
                else
                {
                  Mcm220SequenceState = KBTS__MCM_SEQUENCE_STATE_OUT;
                }

                if(Mcm220SequenceState == KBTS__MCM_SEQUENCE_STATE_IN)
                {
                  MarkOrdering = 0;
                }

                Mcm230SequenceState = KBTS__MCM_SEQUENCE_STATE_NONE;
              }
              else if(SequenceGlyphCombiningClass == 230)
              {
                if(SequenceGlyphFlags & KBTS_UNICODE_FLAG_MODIFIER_COMBINING_MARK)
                {
                  if(Mcm230SequenceState != KBTS__MCM_SEQUENCE_STATE_OUT)
                  {
                    Mcm230SequenceState = KBTS__MCM_SEQUENCE_STATE_IN;
                  }
                }
                else
                {
                  Mcm230SequenceState = KBTS__MCM_SEQUENCE_STATE_OUT;
                }

                if(Mcm230SequenceState == KBTS__MCM_SEQUENCE_STATE_IN)
                {
                  MarkOrdering = 1;
                }
              }
              else if(SequenceGlyphCombiningClass)
              {
                Mcm220SequenceState = KBTS__MCM_SEQUENCE_STATE_NONE;
                Mcm230SequenceState = KBTS__MCM_SEQUENCE_STATE_NONE;
              }
              else
              {
                break;
              }

              SequenceGlyph->MarkOrdering = MarkOrdering;
            }

            KBTS__DLLIST_SORT(Glyph, SequenceGlyph, MarkOrdering);

            #ifdef KBTS_SANITY_CHECK
            {
              kbts_glyph *Glyph0 = OneBeforeGlyph->Next;
              for(kbts_glyph *Glyph1 = Glyph0->Next;
                  Glyph1 != SequenceGlyph;
                  Glyph1 = Glyph1->Next)
              {
                KBTS_ASSERT(Glyph0->MarkOrdering <= Glyph1->MarkOrdering);
                Glyph0 = Glyph1;
              }
            }
            #endif

            Next = SequenceGlyph;
          }

          Glyph = Next;
        }
      }
      else if((Config->Script == KBTS_SCRIPT_THAI) ||
              (Config->Script == KBTS_SCRIPT_LAO))
      {
        // Decompose sara/sala ams.
        kbts_glyph *AboveBaseGlyph; AboveBaseGlyph = 0;

        KBTS__FOR_GLYPH(Storage, Glyph)
        {
          kbts_u32 Codepoint = Glyph->Codepoint;

          switch(Codepoint)
          {
          // Sara am/sala am.
          // We match both because storing the sara am codepoint that corresponds to the current script
          // doesn't seem that worthwhile, given that this is already a pretty big switch case.
          // If we choose to use a unicode flag or indic syllabic category to notate above-base marks,
          // then this loops gets a lot tighter and it would probably become the right call to pre-determine
          // the sara am codepoint.
          case 0xE33: case 0xEB3: // Sara am
          {
            if(!AboveBaseGlyph)
            {
              AboveBaseGlyph = Glyph;
            }

            kbts_glyph *NewGlyph = kbts__InsertGlyphBefore(Storage, AboveBaseGlyph, &Config->Nikhahit);
            if(!NewGlyph)
            {
              goto OutOfMemory;
            }

            kbts_glyph_config *GlyphConfig = Glyph->Config;

            NewGlyph->UserIdOrCodepointIndex = Glyph->UserIdOrCodepointIndex;
            NewGlyph->Config = GlyphConfig;

            kbts__SetGlyphPreserveLinksAndUserId(Glyph, &Config->SaraAa);
            Glyph->Config = GlyphConfig;

            AboveBaseGlyph = 0;
          } break;

          case 0xE31: case 0xE34: case 0xE35: case 0xE36: case 0xE37: case 0xE3B:
          case 0xE47: case 0xE48: case 0xE49: case 0xE4A: case 0xE4B: case 0xE4C: case 0xE4D: case 0xE4E:
          case 0xEB1: case 0xEB4: case 0xEB5: case 0xEB6: case 0xEB7: case 0xEBB:
          case 0xEC7: case 0xEC8: case 0xEC9: case 0xECA: case 0xECB: case 0xECC: case 0xECD: case 0xECE:
            if(!AboveBaseGlyph)
            {
              AboveBaseGlyph = Glyph;
            }
            break;

          default:
            AboveBaseGlyph = 0;
            break;
          }
        }
      }

      { // Apply variation selectors.
        kbts__cmap_14 *Cmap14 = Font->Cmap14;

        if(Cmap14)
        {
          char *Cmap14End = (char *)Cmap14 + kbts__ReadU32Unaligned(&Cmap14->Length);
          kbts__variation_selector *Selectors = KBTS__POINTER_AFTER(kbts__variation_selector, Cmap14);
          kbts_un SelectorCount = kbts__ReadU32Unaligned(&Cmap14->SelectorCount);

          if(SelectorCount &&
             ((char *)(Selectors + SelectorCount) <= Cmap14End))
          {
            kbts_glyph *Prev = Storage->GlyphSentinel.Next;

            if(kbts__GlyphIsValid(Storage, Prev))
            {
              for(kbts_glyph *Glyph = Prev->Next;
                  kbts__GlyphIsValid(Storage, Glyph);
                  )
              {
                kbts_glyph *Next = Glyph->Next;
                kbts_u32 Codepoint1 = Glyph->Codepoint;

                if(((Codepoint1 >= 0xFE00) && (Codepoint1 <= 0xFE0F)) ||
                   ((Codepoint1 >= 0xE0100) && (Codepoint1 <= 0xE01EF)) ||
                   ((Codepoint1 >= 0x180B) && (Codepoint1 <= 0x180D)) ||
                   (Codepoint1 == 0x180F))
                {
                  kbts_u32 Codepoint0 = Prev->Codepoint;
                  kbts_un SelectorsLeft = SelectorCount;
                  kbts__variation_selector *ThisSelector = Selectors;

                  while(SelectorsLeft > 1)
                  {
                    kbts_un HalfCount = SelectorsLeft / 2;
                    ThisSelector = (kbts__ReadU24BeUnaligned(ThisSelector[HalfCount - 1].Selector) < Codepoint1) ? (ThisSelector + HalfCount) : ThisSelector;
                    SelectorsLeft -= HalfCount;
                  }

                  if(kbts__ReadU24BeUnaligned(ThisSelector->Selector) == Codepoint1)
                  {
                    kbts_un NonDefaultUvsOffset = kbts__ReadU32Unaligned(&ThisSelector->NonDefaultUvsOffset);
                    kbts_un DefaultUvsOffset = kbts__ReadU32Unaligned(&ThisSelector->DefaultUvsOffset);

                    kbts_b32 Matched = 0;

                    if(NonDefaultUvsOffset)
                    {
                      kbts__non_default_uvs *NonDefaultUvs = KBTS__POINTER_OFFSET(kbts__non_default_uvs, Cmap14, NonDefaultUvsOffset);
                      kbts__uvs_mapping *Mappings = KBTS__POINTER_AFTER(kbts__uvs_mapping, NonDefaultUvs);

                      if((char *)Mappings <= Cmap14End)
                      {
                        kbts_un MappingCount = kbts__ReadU32Unaligned(&NonDefaultUvs->MappingCount);

                        if(MappingCount &&
                           ((char *)(Mappings + MappingCount) <= Cmap14End))
                        {
                          while(MappingCount > 1)
                          {
                            kbts_un HalfCount = MappingCount / 2;
                            Mappings = (kbts__ReadU24BeUnaligned(Mappings[HalfCount - 1].UnicodeValue) < Codepoint0) ? (Mappings + HalfCount) : Mappings;
                            MappingCount -= HalfCount;
                          }

                          if(kbts__ReadU24BeUnaligned(Mappings->UnicodeValue) == Codepoint0)
                          {
                            // We have a match.
                            Prev->Id = kbts__ReadU16Unaligned(&Mappings->GlyphId);

                            Matched = 1;
                          }
                        }
                      }
                    }

                    if(DefaultUvsOffset && !Matched)
                    {
                      kbts__default_uvs *DefaultUvs = KBTS__POINTER_OFFSET(kbts__default_uvs, Cmap14, DefaultUvsOffset);
                      kbts__unicode_range *Ranges = KBTS__POINTER_AFTER(kbts__unicode_range, DefaultUvs);

                      if((char *)Ranges <= Cmap14End)
                      {
                        kbts_un RangeCount = kbts__ReadU32Unaligned(&DefaultUvs->RangeCount);

                        if(RangeCount &&
                           ((char *)(Ranges + RangeCount) <= Cmap14End))
                        {
                          while(RangeCount > 1)
                          {
                            kbts_un HalfCount = RangeCount / 2;
                            Ranges = ((kbts__ReadU24BeUnaligned(Ranges[HalfCount - 1].Start) + Ranges[HalfCount - 1].Count) < Codepoint0) ? (Ranges + HalfCount) : Ranges;
                            RangeCount -= HalfCount;
                          }

                          kbts_u32 Start = kbts__ReadU24BeUnaligned(Ranges->Start);
                          if((Codepoint0 >= Start) && (Codepoint0 <= (Start + Ranges->Count)))
                          {
                            Matched = 1;
                          }
                        }
                      }
                    }

                    if(Matched)
                    {
                      kbts__FreeGlyph(Scratchpad, Storage, Glyph);

                      Glyph = 0; // To set Prev to 0.
                    }
                  }
                }

                Prev = Glyph;
                Glyph = Next;
              }
            }
          }
        }
      }

      KBTS_INSTRUMENT_BLOCK_END(NORMALIZE);
    } break;

    case KBTS__OP_KIND_NORMALIZE_HANGUL:
    {
      KBTS_INSTRUMENT_BLOCK_BEGIN(NORMALIZE_HANGUL);

      for(kbts_glyph *Glyph = Storage->GlyphSentinel.Next;
          kbts__GlyphIsValid(Storage, Glyph);
          )
      {
        kbts_glyph *Next = Glyph->Next;
        int UserId = Glyph->UserIdOrCodepointIndex;
        kbts_glyph_config *GlyphConfig = Glyph->Config;

        kbts_un L = 0;
        kbts_un V = 0;
        kbts_un T = 0;
        kbts_un LvtGlyphCount = 0;
        kbts_glyph LvtGlyphs[4];

        kbts__hangul_syllable_info LInfo = kbts__HangulSyllableInfo(Glyph->Codepoint);
        if(LInfo.Type >= KBTS__HANGUL_SYLLABLE_TYPE_LV)
        {
          kbts_un SIndex = (Glyph->Codepoint - 0xAC00);

          L = 0x1100 + SIndex / 588;
          V = 0x1161 + (SIndex % 588) / 28;

          kbts_un TIndex = SIndex % 28;
          if(TIndex)
          {
            T = 0x11A7 + TIndex;
          }
        }
        else if(LInfo.Type == KBTS__HANGUL_SYLLABLE_TYPE_L)
        {
          L = Glyph->Codepoint;
        }

        if(L)
        {
          kbts__hangul_syllable_info VInfo = KBTS__ZERO;

          if(!V && kbts__GlyphIsValid(Storage, Next))
          {
            kbts_u32 VCodepoint = Next->Codepoint;
            kbts__hangul_syllable_info MaybeVInfo = kbts__HangulSyllableInfo(VCodepoint);

            if(MaybeVInfo.Type == KBTS__HANGUL_SYLLABLE_TYPE_V)
            {
              V = VCodepoint;
              VInfo = MaybeVInfo;

              Next = Next->Next;
            }
          }

          if(V)
          {
            kbts__hangul_syllable_info TInfo = KBTS__ZERO;

            if(!T && kbts__GlyphIsValid(Storage, Next))
            {
              kbts_u32 TCodepoint = Next->Codepoint;

              kbts__hangul_syllable_info MaybeTInfo = kbts__HangulSyllableInfo(TCodepoint);

              if(MaybeTInfo.Type == KBTS__HANGUL_SYLLABLE_TYPE_T)
              {
                T = TCodepoint;
                TInfo = MaybeTInfo;

                Next = Next->Next;
              }
            }

            // Check for any tone marks that we need to swap to the front of the syllable.
            // The OpenType shaping documents say that we need to do this after applying GSUB features, but
            // harfbuzz does it before, so it's probably fine to do it here?
            // It's also basically free to do here, which is nice.
            if(kbts__GlyphIsValid(Storage, Next))
            {
              kbts_u32 ToneMarkCodepoint = Next->Codepoint;

              if((ToneMarkCodepoint >= 0x302E) && (ToneMarkCodepoint <= 0x302F))
              {
                LvtGlyphs[LvtGlyphCount++] = kbts_CodepointToGlyph(Font, (int)ToneMarkCodepoint, GlyphConfig, UserId);

                Next = Next->Next;
              }
            }

            if(LInfo.Composable & VInfo.Composable & TInfo.Composable)
            {
              // Try LVT.
              kbts_un LvtCodepoint = 0xAC00 + (L - 0x1100) * 588 + (V - 0x1161) * 28 + (T - 0x11A7);

              kbts_glyph LvtGlyph = kbts_CodepointToGlyph(Font, (int)LvtCodepoint, GlyphConfig, UserId);
              if(LvtGlyph.Id)
              {
                LvtGlyphs[LvtGlyphCount++] = LvtGlyph;
              }
            }

            if(!LvtGlyphCount)
            {
              kbts_glyph LvGlyph = KBTS__ZERO;
              if(LInfo.Composable & VInfo.Composable)
              {
                // Try LV.
                kbts_un LvCodepoint = 0xAC00 + (L - 0x1100) * 588 + (V - 0x1161) * 28;

                LvGlyph = kbts_CodepointToGlyph(Font, (int)LvCodepoint, GlyphConfig, UserId);
              }

              if(LvGlyph.Id)
              {
                LvtGlyphs[LvtGlyphCount++] = LvGlyph;
              }
              else
              {
                // Do L-V.
                kbts_glyph LGlyph = kbts_CodepointToGlyph(Font, (int)L, GlyphConfig, UserId);
                LGlyph.Flags |= KBTS_GLYPH_FLAG_LJMO;

                kbts_glyph VGlyph = kbts_CodepointToGlyph(Font, (int)V, GlyphConfig, UserId);
                VGlyph.Flags |= KBTS_GLYPH_FLAG_VJMO;

                LvtGlyphs[LvtGlyphCount++] = LGlyph;
                LvtGlyphs[LvtGlyphCount++] = VGlyph;
              }

              if(T)
              {
                kbts_glyph TGlyph = kbts_CodepointToGlyph(Font, (int)T, GlyphConfig, UserId);
                TGlyph.Flags |= KBTS_GLYPH_FLAG_TJMO;

                LvtGlyphs[LvtGlyphCount++] = TGlyph;
              }
            }
          }
        }

        if(!LvtGlyphCount)
        {
          kbts_glyph NewGlyph = kbts_CodepointToGlyph(Font, (int)Glyph->Codepoint, GlyphConfig, UserId);

          LvtGlyphs[LvtGlyphCount++] = NewGlyph;
        }

        { // Insert the LVT glyphs.
          kbts_glyph *LastConsumed = Next->Prev;

          // Remove the sub-list from the main list.
          Glyph->Prev->Next = LastConsumed->Next;
          LastConsumed->Next->Prev = Glyph->Prev;

          // Send it to the free list.
          Glyph->Prev = (kbts_glyph *)&Storage->FreeGlyphSentinel;
          LastConsumed->Next = Storage->FreeGlyphSentinel.Next;
          Glyph->Prev->Next = Glyph;
          LastConsumed->Next->Prev = LastConsumed;

          for(kbts_un LvtGlyphIndex = 0;
              LvtGlyphIndex < LvtGlyphCount;
              ++LvtGlyphIndex)
          {
            kbts_glyph *LvtGlyph = &LvtGlyphs[LvtGlyphIndex];
            kbts_glyph *NewGlyph = kbts__InsertGlyphBefore(Storage, Next, LvtGlyph);

            if(!NewGlyph)
            {
              goto OutOfMemory;
            }
          }
        }

        Glyph = Next;
      }

      KBTS_INSTRUMENT_BLOCK_END(NORMALIZE_HANGUL);
    }
    break;

    case KBTS__OP_KIND_BEGIN_GSUB:
    {
      enum{SortKeyInterval = 0x10000};
      kbts_un RunningSortKey = SortKeyInterval;

      KBTS__FOR_GLYPH(Storage, Glyph)
      {
        Glyph->SortKey = (kbts_u32)RunningSortKey;
        Glyph->SortKeyInterval = SortKeyInterval;

        kbts__BucketGlyph(Scratchpad, Glyph, 0, 0);

        RunningSortKey += SortKeyInterval;
      }
    } break;

    case KBTS__OP_KIND_GSUB_FEATURES:
    {
      KBTS_INSTRUMENT_BLOCK_BEGIN(GSUB_FEATURES);

      // @Duplication
      kbts__gsub_gpos *FontGsub = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_GSUB, kbts__gsub_gpos);
      kbts__lookup_list *LookupList = kbts__GetLookupList(FontGsub);

      kbts__gsub_frame *Frames = (kbts__gsub_frame *)Scratchpad->ScratchMemory;

      kbts_u32 FilterMask = (Config->Shaper == KBTS_SHAPER_USE) ? KBTS__USE_GLYPH_FEATURE_MASK : KBTS__GLYPH_FEATURE_MASK;

      kbts_un FeatureStageIndex = kbts__CurrentBakedFeatureStageIndex(Scratchpad);
      kbts_un FirstSequentialLookupIndex = kbts__shape_config_FeatureStageFirstLookupIndices(Config)[FeatureStageIndex];
      kbts_un OnePastLastSequentialLookupIndex = kbts__shape_config_FeatureStageFirstLookupIndices(Config)[FeatureStageIndex + 1];
      KBTS__FOR(SequentialLookupIndex, FirstSequentialLookupIndex, OnePastLastSequentialLookupIndex)
      {
        kbts__sequential_lookup *SequentialLookup = &kbts__shape_config_SequentialLookups(Config)[SequentialLookupIndex];
        kbts_un LookupIndex = SequentialLookup->LookupIndex;
        kbts_u32 SkipFlags = SequentialLookup->SkipFlags;
        kbts_u32 GlyphFilter = SequentialLookup->GlyphFilter;

        kbts__bucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[SequentialLookupIndex];

        if(Sentinel->Next != Sentinel)
        {
          kbts_u16 PackedLookup_Type = 0;
          {
            kbts__lookup *PackedLookup = kbts__GetLookup(LookupList, LookupIndex);

            if(PackedLookup)
            {
              PackedLookup_Type = kbts__ReadU16Unaligned(&PackedLookup->Type);
            }
          }
          kbts_b32 LookupTypeIs8 = (PackedLookup_Type == 8);

          KBTS_INSTRUMENT_BLOCK_BEGIN(GsubSortBucket);

          if(PackedLookup_Type >= 4)
          {
            kbts__SortGlyphBucket(Scratchpad, SequentialLookupIndex);
          }

          KBTS_INSTRUMENT_BLOCK_END(GsubSortBucket);

          for(kbts__bucketed_glyph_block_header *BlockHeader = (LookupTypeIs8) ? Sentinel->Prev : Sentinel->Next;
              BlockHeader != Sentinel;
              BlockHeader = (LookupTypeIs8) ? BlockHeader->Prev : BlockHeader->Next)
          {
            kbts__bucketed_glyph_block *Block = (kbts__bucketed_glyph_block *)BlockHeader;
            kbts_un BlockGlyphCount = Block->Count;

            KBTS__FOR(GlyphIndex_, 0, BlockGlyphCount)
            {
              kbts_un GlyphIndex = (LookupTypeIs8) ? (BlockGlyphCount - 1 - GlyphIndex_) : GlyphIndex_;
              kbts__bucketed_glyph *Bucketed = &Block->Glyphs[GlyphIndex];

              if(kbts__BucketedGlyphIsValid(Bucketed))
              {
                kbts_glyph *Glyph = Bucketed->Glyph;
                kbts_u16 FeatureValue = Bucketed->FeatureValue;
                kbts_u32 GlyphFlags = Glyph->Flags;
                kbts_glyph *Prev = Glyph->Prev;

                if(Glyph->Config)
                {
                  GlyphFlags |= Glyph->Config->EnabledFilterFlags;
                  GlyphFlags &= ~Glyph->Config->DisabledFilterFlags;
                }

                kbts__BeginLookupApplication(Scratchpad, Glyph);
                kbts_u32 EffectiveGlyphFilter = GlyphFilter & FilterMask;

                if((GlyphFlags & EffectiveGlyphFilter) == EffectiveGlyphFilter)
                {
                  kbts__gsub_frame FirstFrame = KBTS__ZERO;
                  FirstFrame.LookupIndex = (kbts_u16)LookupIndex;
                  FirstFrame.InputGlyph = Glyph;

                  Frames[0] = FirstFrame;
                  kbts_un FrameCount = 1;

                  while(FrameCount)
                  {
                    // These flags are used by USE.
                    kbts_u32 GeneratedGlyphFlags = GlyphFilter & (KBTS_GLYPH_FLAG_RPHF | KBTS_GLYPH_FLAG_PREF);
                    kbts__DoSubstitution(Scratchpad, Config, Storage, LookupList, SequentialLookupIndex, FeatureValue, Frames, &FrameCount, 0, SkipFlags, GeneratedGlyphFlags);

                    if((Scratchpad->ApproximateOutputGlyphCount / Scratchpad->ApproximateInputGlyphCount) >= KBTS_MAX_OUTPUT_GLYPHS_PER_INPUT_GLYPH)
                    {
                      Scratchpad->Error = KBTS_SHAPE_ERROR_GENERATED_TOO_MANY_GLYPHS;
                      return;
                    }
                  }
                }

                kbts_glyph *OnePastLast = kbts__EndLookupApplication(Scratchpad);

                KBTS_INSTRUMENT_BLOCK_BEGIN(GsubRebucketTouchedGlyphs);

                for(kbts_glyph *MatchedGlyph = Prev->Next;
                    MatchedGlyph != OnePastLast;
                    MatchedGlyph = MatchedGlyph->Next)
                {
                  // Queue for the next bucket.
                  if(MatchedGlyph->Bucketed &&
                     (MatchedGlyph->BucketedBucketIndex == SequentialLookupIndex))
                  {
                    // We are scheduled for the current bucket. Cancel that, and move on to the next.
                    kbts__UnbucketGlyph(Scratchpad, MatchedGlyph);
                    kbts__BucketGlyph(Scratchpad, MatchedGlyph, SequentialLookupIndex + 1, 0);
                  }
                }

                KBTS_INSTRUMENT_BLOCK_END(GsubRebucketTouchedGlyphs);
              }
            }
          }
        }

        kbts__FreeGlyphBucket(Scratchpad, SequentialLookupIndex);
      }

      Scratchpad->SequentialLookupIndexIndex = (kbts_u32)OnePastLastSequentialLookupIndex;

      KBTS_INSTRUMENT_BLOCK_END(GSUB_FEATURES);
    }
    break;

    case KBTS__OP_KIND_FLAG_JOINING_LETTERS:
    {
      KBTS_INSTRUMENT_BLOCK_BEGIN(FLAG_JOINING_LETTERS);
      kbts_u64 JoiningTypesMatchLookup =
        (((1ull << KBTS_UNICODE_JOINING_TYPE_RIGHT) | (1ull << KBTS_UNICODE_JOINING_TYPE_DUAL) | (1ull << KBTS_UNICODE_JOINING_TYPE_FORCE)) << (8 * KBTS_UNICODE_JOINING_TYPE_LEFT)) |
        (((1ull << KBTS_UNICODE_JOINING_TYPE_RIGHT) | (1ull << KBTS_UNICODE_JOINING_TYPE_DUAL) | (1ull << KBTS_UNICODE_JOINING_TYPE_FORCE)) << (8 * KBTS_UNICODE_JOINING_TYPE_DUAL)) |
        (((1ull << KBTS_UNICODE_JOINING_TYPE_RIGHT) | (1ull << KBTS_UNICODE_JOINING_TYPE_DUAL) | (1ull << KBTS_UNICODE_JOINING_TYPE_FORCE)) << (8 * KBTS_UNICODE_JOINING_TYPE_FORCE));

      kbts_u64 JoiningFeatureTransition = ((kbts_u64)KBTS_JOINING_FEATURE_INIT << (8 * KBTS_JOINING_FEATURE_ISOL)) | ((kbts_u64)KBTS_JOINING_FEATURE_MEDI << (8 * KBTS_JOINING_FEATURE_FINA)) |
                                          ((kbts_u64)KBTS_JOINING_FEATURE_MEDI << (8 * KBTS_JOINING_FEATURE_MEDI)) | ((kbts_u64)KBTS_JOINING_FEATURE_MED2 << (8 * KBTS_JOINING_FEATURE_MED2));

      // Tag letters for joining features.
      kbts_glyph PreviousGlyph_ = KBTS__ZERO;
      kbts_glyph *PreviousGlyph = &PreviousGlyph_;
      KBTS__FOR_GLYPH(Storage, Glyph)
      {
        if(Glyph->JoiningType != KBTS_UNICODE_JOINING_TYPE_TRANSPARENT)
        {
          Glyph->JoiningFeature = (kbts_joining_feature)(!PreviousGlyph->JoiningType ? KBTS_JOINING_FEATURE_INIT : KBTS_JOINING_FEATURE_FINA);

          if(JoiningTypesMatchLookup & (1ull << (Glyph->JoiningType + 8 * PreviousGlyph->JoiningType)))
          {
            PreviousGlyph->JoiningFeature = (JoiningFeatureTransition >> (8 * PreviousGlyph->JoiningFeature)) & 0xFF;
            PreviousGlyph->Flags = (PreviousGlyph->Flags & ~KBTS__JOINING_FEATURE_MASK) | KBTS__JOINING_FEATURE_TO_GLYPH_FLAG(PreviousGlyph->JoiningFeature);

            Glyph->JoiningFeature = KBTS_JOINING_FEATURE_FINA;
          }
          else
          {
            Glyph->JoiningFeature = KBTS_JOINING_FEATURE_ISOL;
          }

          if(Glyph->JoiningFeature)
          {
            // Be careful that this properly maps kbts_joining_feature to KBTS_GLYPH_FLAG!
            Glyph->Flags = (Glyph->Flags & ~KBTS__JOINING_FEATURE_MASK) | KBTS__JOINING_FEATURE_TO_GLYPH_FLAG(Glyph->JoiningFeature);
          }

          PreviousGlyph = Glyph;
        }
      }

      KBTS_INSTRUMENT_BLOCK_END(FLAG_JOINING_LETTERS);
    }
    break;

    case KBTS__OP_KIND_GPOS_METRICS:
    {
      KBTS_INSTRUMENT_BLOCK_BEGIN(GPOS_METRICS);
      // hmtx/vmtx pass.
      kbts_b32 ClearMarkAdvances = (Config->Shaper == KBTS_SHAPER_MYANMAR) || (Config->Shaper == KBTS_SHAPER_USE);

      kbts_u32 Orientation = KBTS_ORIENTATION_HORIZONTAL; // @Hardcoded
      kbts_blob_table_id HeaTableId = KBTS_BLOB_TABLE_ID_HHEA;
      kbts_blob_table_id MtxTableId = KBTS_BLOB_TABLE_ID_HMTX;
      if(Orientation == KBTS_ORIENTATION_VERTICAL)
      {
        HeaTableId = KBTS_BLOB_TABLE_ID_VHEA;
        MtxTableId = KBTS_BLOB_TABLE_ID_VMTX;
      }

      kbts__hea *Hea = kbts__BlobTableDataType(Font->Blob, HeaTableId, kbts__hea);
      kbts_u16 *Mtx = kbts__BlobTableDataType(Font->Blob, MtxTableId, kbts_u16);
      kbts__hvar_vvar_common *Hvar = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_HVAR, kbts__hvar_vvar_common);
      kbts__item_variation_store *HvarStore = Hvar ? KBTS__POINTER_OFFSET(kbts__item_variation_store, Hvar, kbts__ReadU32Unaligned(&Hvar->ItemVariationStoreOffset)) : 0;
      kbts_s16 *VariationVectorNormalized = Scratchpad->VariationVectorNormalized;

      kbts_un Hea_MetricCount = Hea ? kbts__ReadU16Unaligned(&Hea->MetricCount) : 0;
      kbts_un Mtx_MetricCapacity = 0;

      kbts__long_mtx *LongMetrics = 0;
      // :LeftSideBearing
      // kbts_s16 *ShortMetrics = 0;
      if(Hea && Mtx)
      {
        LongMetrics = (kbts__long_mtx *)Mtx;
        // :LeftSideBearing
        // ShortMetrics = (kbts_s16 *)(LongMetrics + Hea->MetricCount);

        Mtx_MetricCapacity = Font->Blob->Tables[MtxTableId].Length / sizeof(kbts__long_mtx);
      }

      kbts_un MetricCapacity = KBTS__MIN(Hea_MetricCount, Mtx_MetricCapacity);

      kbts__long_mtx DefaultMetric = {1024, 0};
      kbts__head *Head = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_HEAD, kbts__head);
      if(Head)
      {
        DefaultMetric.Advance = kbts__ReadU16Unaligned(&Head->UnitsPerEm);
        if(Orientation == KBTS_ORIENTATION_HORIZONTAL)
        {
          DefaultMetric.Advance /= 2;
        }
      }

      KBTS__FOR_GLYPH(Storage, Glyph)
      {
        kbts__SetCursiveFlags(Glyph, 0);

        kbts__long_mtx Metric = DefaultMetric;
        if(LongMetrics)
        {
          kbts_u32 Id = Glyph->Id;

          // At the end of shaping, default ignorable glyphs that are not generated by GSUB are replaced with zero-width
          // whitespace glyphs (or a zero-width empty glyph if no whitespace glyph is present).
          // (By the way, we do this because Harfbuzz does it, and Harfbuzz does it probably because Uniscribe does it.)
          // We handle this in two steps:
          // - The first is here. We want cursive attachments, and mark-to-base attachments, and other relative placements
          //   to take the zero width into account, and zeroing the width right at the beginning of GPOS is the most
          //   straighforward way to accomplish this.
          //   (@Incomplete: It is likely that we also need to take the default ignorable case into account when accumulating
          //    cursive offsets.)
          // - In POST_GPOS_FIXUP, we perform the glyph ID substitution. We have to wait until all GPOS features have been
          //   executed to do this because they might possibly match the original ID.
          if(!(Glyph->Flags & KBTS_GLYPH_FLAG_GENERATED_BY_GSUB) &&
             (Glyph->UnicodeFlags & KBTS_UNICODE_FLAG_DEFAULT_IGNORABLE))
          {
            Metric.Advance = 0;
            // :LeftSideBearing
            // Metric.PreviousSideBearing = 0;
          }
          else if(Id < MetricCapacity)
          {
            std::memcpy(&Metric, &LongMetrics[Id], sizeof(Metric));
          }
          else if(MetricCapacity)
          {
            Metric.Advance = kbts__ReadU16Unaligned(&LongMetrics[MetricCapacity - 1].Advance);
            // :LeftSideBearing
            // Metric.PreviousSideBearing = ShortMetrics[Id - MetricCapacity];
          }
        }

        if(Hvar)
        {
          kbts_un OuterIndex = 0;
          kbts_un InnerIndex = (kbts_un)Glyph->Id;
          kbts_un Hvar_AdvanceWidthMappingOffset = kbts__ReadU32Unaligned(&Hvar->AdvanceWidthMappingOffset);

          if(Hvar_AdvanceWidthMappingOffset)
          {
            kbts__delta_set_index_map *AdvanceIndexMap = KBTS__POINTER_OFFSET(kbts__delta_set_index_map, Hvar, Hvar_AdvanceWidthMappingOffset);
            kbts_un MapCount = 0;
            char *Map = 0;

            switch(AdvanceIndexMap->Format)
            {
            case 0:
            {
              kbts_u16 *MapCount_ = KBTS__POINTER_AFTER(kbts_u16, AdvanceIndexMap);

              MapCount = kbts__ReadU16Unaligned(MapCount_);
              Map = KBTS__POINTER_AFTER(char, MapCount_);
            } break;

            case 1:
            {
              kbts_u32 *MapCount_ = KBTS__POINTER_AFTER(kbts_u32, AdvanceIndexMap);

              MapCount = kbts__ReadU32Unaligned(MapCount_);
              Map = KBTS__POINTER_AFTER(char, MapCount_);
            } break;
            }

            if(MapCount)
            {
              kbts_un MapLookupIndex = (InnerIndex < MapCount) ? InnerIndex : (MapCount - 1);
              kbts_un BytesPerEntry = kbts__DeltaSetIndexMapBytesPerEntry(AdvanceIndexMap);
              kbts_un BitsPerInnerIndex = kbts__DeltaSetIndexMapBitsPerInnerIndex(AdvanceIndexMap);

              char *AtLookupEntry = Map + MapLookupIndex * BytesPerEntry;
              kbts_u32 LookupEntry = 0;
              switch(BytesPerEntry)
              {
              case 1: LookupEntry = *(kbts_u8 *)AtLookupEntry; break;
              case 2: LookupEntry = kbts__ReadU16Unaligned((kbts_u16 *)AtLookupEntry); break;
              case 3: LookupEntry = kbts__ReadU24BeUnaligned(AtLookupEntry); break;
              case 4: LookupEntry = kbts__ReadU32Unaligned((kbts_u32 *)AtLookupEntry); break;
              }

              InnerIndex = LookupEntry & ((1 << BitsPerInnerIndex) - 1);
              OuterIndex = LookupEntry >> BitsPerInnerIndex;
            }
          }

          float Delta = kbts__ItemVariationStoreDelta(HvarStore, OuterIndex, InnerIndex, VariationVectorNormalized);
          Metric.Advance += (kbts_u16)kbts__Round32(Delta);
        }

        if(!ClearMarkAdvances | (Glyph->Classes.Class != KBTS__GLYPH_CLASS_MARK))
        {
          if(Orientation == KBTS_ORIENTATION_HORIZONTAL)
          {
            // :LeftSideBearing
            // Why does harfbuzz not take bearings into account in these tests?
            // P.X += Metric.PreviousSideBearing;
            Glyph->AdvanceX = Metric.Advance;
          }
          else
          {
            // :LeftSideBearing
            // Why does harfbuzz not take bearings into account in these tests?
            // P.Y += Metric.PreviousSideBearing;
            Glyph->AdvanceY = Metric.Advance;
          }
        }
      }

      KBTS_INSTRUMENT_BLOCK_END(GPOS_METRICS);
    }
    break;

    case KBTS__OP_KIND_GPOS_FEATURES:
    {
      KBTS_INSTRUMENT_BLOCK_BEGIN(GPOS_FEATURES);

      kbts__gsub_gpos *Gpos = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_GPOS, kbts__gsub_gpos);
      kbts__gdef *Gdef = kbts__BlobTableDataType(Font->Blob, KBTS_BLOB_TABLE_ID_GDEF, kbts__gdef);

      kbts__lookup_list *LookupList = kbts__GetLookupList(Gpos);
      kbts_un FeatureStageIndex = kbts__CurrentBakedFeatureStageIndex(Scratchpad);

      kbts_un FirstSequentialLookupIndex = kbts__shape_config_FeatureStageFirstLookupIndices(Config)[FeatureStageIndex];
      kbts_un OnePastLastSequentialLookupIndex = kbts__shape_config_FeatureStageFirstLookupIndices(Config)[FeatureStageIndex + 1];
      KBTS__FOR(SequentialLookupIndex, FirstSequentialLookupIndex, OnePastLastSequentialLookupIndex)
      {
        kbts__sequential_lookup *SequentialLookup = &kbts__shape_config_SequentialLookups(Config)[SequentialLookupIndex];
        kbts_un LookupIndex = SequentialLookup->LookupIndex;
        kbts_u32 SkipFlags = SequentialLookup->SkipFlags;

        kbts__bucketed_glyph_block_header *Sentinel = &Scratchpad->LookupGlyphBuckets[SequentialLookupIndex];

        if(Sentinel->Next != Sentinel)
        {
          kbts__lookup *PackedLookup = kbts__GetLookup(LookupList, LookupIndex);

          kbts__unpacked_lookup Lookup = KBTS__ZERO;
          if(PackedLookup)
          {
            Lookup = kbts__UnpackLookup(Gdef, PackedLookup);
          }

          KBTS_INSTRUMENT_BLOCK_BEGIN(GposSortBucket);

          if(Lookup.Type >= 2)
          {
            kbts__SortGlyphBucket(Scratchpad, SequentialLookupIndex);
          }

          KBTS_INSTRUMENT_BLOCK_END(GposSortBucket);

          for(kbts__bucketed_glyph_block_header *BlockHeader = Sentinel->Next;
              BlockHeader != Sentinel;
              BlockHeader = BlockHeader->Next)
          {
            kbts__bucketed_glyph_block *Block = (kbts__bucketed_glyph_block *)BlockHeader;
            kbts_un BlockGlyphCount = Block->Count;

            KBTS__FOR(GlyphIndex, 0, BlockGlyphCount)
            {
              kbts__bucketed_glyph *Bucketed = &Block->Glyphs[GlyphIndex];

              if(kbts__BucketedGlyphIsValid(Bucketed))
              {
                kbts_glyph *Glyph = Bucketed->Glyph;
                kbts__BeginLookupApplication(Scratchpad, Glyph);

                KBTS__FOR(SubtableIndex, 0, Lookup.SubtableCount)
                {
                  kbts_u16 *Subtable = KBTS__POINTER_OFFSET(kbts_u16, PackedLookup, kbts__ReadU16Unaligned(&Lookup.SubtableOffsets[SubtableIndex]));

                  if(kbts__DoSingleAdjustment(Scratchpad, Config, Storage,
                                              LookupList, LookupIndex, SubtableIndex, Lookup, Subtable,
                                              Glyph, 0, SkipFlags, 0))
                  {
                    break;
                  }
                }

                kbts_glyph *OnePastLast = kbts__EndLookupApplication(Scratchpad);

                KBTS_INSTRUMENT_BLOCK_BEGIN(GposRebucketTouchedGlyphs);

                // @Speed: We can record just the IDs of the glyphs we traverse here into a flat array
                // so that attachment lookups are faster.
                for(kbts_glyph *MatchedGlyph = Glyph;
                    MatchedGlyph != OnePastLast;
                    MatchedGlyph = MatchedGlyph->Next)
                {
                  // Queue for the next bucket.

                  if(MatchedGlyph->Bucketed &&
                     (MatchedGlyph->BucketedBucketIndex == SequentialLookupIndex))
                  {
                    // We are scheduled for the current bucket. Cancel that, and move on to the next.
                    kbts__UnbucketGlyph(Scratchpad, MatchedGlyph);
                    kbts__BucketGlyph(Scratchpad, MatchedGlyph, SequentialLookupIndex + 1, 1);
                  }
                }

                KBTS_INSTRUMENT_BLOCK_END(GposRebucketTouchedGlyphs);
              }
            }
          }
        }

        kbts__FreeGlyphBucket(Scratchpad, SequentialLookupIndex);
      }

      KBTS_INSTRUMENT_BLOCK_END(GPOS_FEATURES);
    }
    break;

    case KBTS__OP_KIND_POST_GPOS_FIXUP:
    {
      KBTS_INSTRUMENT_BLOCK_BEGIN(POST_GPOS_FIXUP);
      kbts_glyph WhitespaceGlyph = Config->Whitespace;
      int ClearMarkAdvances = kbts__ShaperClearsMarkAdvancesInPostGposFixup(Config->Shaper);

      if(Scratchpad->RunDirection == KBTS_DIRECTION_RTL)
      {
        // Flip direction.
        // This might seem like a totally superfluous thing to do, because we have to do a bunch
        // of work to reverse glyph order while still preserving their relative positions.
        // However, for mainly LTR documents, the anchor position will naturally be left-aligned,
        // while, in RTL documents, it will naturally right-align.
        // As such, going through the glyph sequence and reversing it is needed _anyway_ at some point,
        // and we might as well do it here, because this is where we can take resolve attachments
        // for relatively cheap, since they are always back-looking. (The next paragraph explains this
        // in more detail.)

        // The unintuitive part about this pass is the glyph advances.
        // Normally, when iterating over a sequence of glyphs, we see base glyphs before marks. Obviously.
        // However, when flipping the sequence, we see the marks before seeing the bases, which means we
        // won't have accumulated the base glyph's advance yet! So we have to go through the sequence here
        // and compensate for missing advances by precomputing them and baking them into the marks.
        // Another way to reach the same result would be to keep marks on the same side as their bases when
        // flipping, but that is not what Harfbuzz does, and, the day we decide we want to diverge from Harfbuzz,
        // we will very likely be better off not flipping the sequence at all and deleting all of this garbage code.
        kbts_s32 MarkAttachAdvanceX = 0;
        kbts_s32 MarkAttachAdvanceY = 0;
        KBTS__FOR_GLYPH(Storage, Glyph)
        {
          kbts_glyph *Attach = Glyph->AttachGlyph;
          if(Attach)
          {
            kbts_s32 AttachAdvanceX = MarkAttachAdvanceX;
            kbts_s32 AttachAdvanceY = MarkAttachAdvanceY;
            if(Attach->Classes.Class != KBTS__GLYPH_CLASS_MARK)
            {
              AttachAdvanceX = Attach->AdvanceX;
              AttachAdvanceY = Attach->AdvanceY;
            }
            Glyph->OffsetX += AttachAdvanceX;
            Glyph->OffsetY += AttachAdvanceY;
            MarkAttachAdvanceX = AttachAdvanceX;
            MarkAttachAdvanceY = AttachAdvanceY;
          }
        }

        // Swap.
        // @Speed: We could just choose the correct links when traversing instead.
        kbts__DllistReverseSublist((kbts_glyph *)&Storage->GlyphSentinel, (kbts_glyph *)&Storage->GlyphSentinel);
      }

      // Make default ignorables that weren't explicitly created by the font invisible.
      //
      // It is tempting to put this loop inside of an if(WhitespaceGlyph.Id), just like we do
      // for dotted circle insertion. However, Harfbuzz does not do this!
      // When the font does not contain a dotted circle, nothing is inserted, but when the font
      // does not contain a whitespace glyph, _we still insert an empty glyph_.
      for(kbts_glyph *Glyph = Storage->GlyphSentinel.Next;
          kbts__GlyphIsValid(Storage, Glyph);
          )
      {
        kbts_glyph *Next = Glyph->Next;
        int Keep = 0;

        // It might be tempting to keep glyphs that were used in GPOS, but Harfbuzz doesn't care.
        if(!(Glyph->Flags & KBTS_GLYPH_FLAG_GENERATED_BY_GSUB) && (Glyph->UnicodeFlags & KBTS_UNICODE_FLAG_DEFAULT_IGNORABLE))
        {
          // This glyph is default ignorable and should be ignored.
          if(WhitespaceGlyph.Id)
          {
            Keep = 1;

            kbts_glyph_config *GlyphConfig = Glyph->Config;
            kbts__SetGlyphPreserveLinksAndUserId(Glyph, &WhitespaceGlyph);
            Glyph->Config = GlyphConfig;
          }
        }
        else
        {
          if(ClearMarkAdvances && (Glyph->Classes.Class == KBTS__GLYPH_CLASS_MARK))
          {
            Glyph->AdvanceX = Glyph->AdvanceY = 0;
          }
          Keep = 1;
        }

        if(!Keep)
        {
          kbts__FreeGlyph(Scratchpad, Storage, Glyph);
        }

        Glyph = Next;
      }

      KBTS_INSTRUMENT_BLOCK_END(POST_GPOS_FIXUP);
    }
    break;

    case KBTS__OP_KIND_STCH_POSTPASS:
    {
      #if 0
      KBTS__FOR_GLYPH(ShapeState, Glyph)
      {
        if(Glyph->Flags & (KBTS_GLYPH_FLAG_STCH_ENDPOINT | KBTS_GLYPH_FLAG_STCH_EXTENSION))
        {
          kbts_glyph *Extension = 0;

          kbts_s32 EndpointWidth = 0;
          kbts_s32 ExtensionWidth = 0;

          while(kbts__GlyphIsValid(ShapeState, Glyph))
          {
            kbts_glyph *AtGlyph = &Glyphs[At];

            if(AtGlyph->Flags & KBTS_GLYPH_FLAG_STCH_ENDPOINT)
            {
              EndpointWidth += AtGlyph->AdvanceX;

              At += 1;
            }
            else if(AtGlyph->Flags & KBTS_GLYPH_FLAG_STCH_EXTENSION)
            {
              ExtensionIndex = At;
              ExtensionWidth += AtGlyph->AdvanceX;
              SawExtension = 1;

              At += 1;
            }
            else
            {
              break;
            }
          }

          kbts_sn WordWidth = 0;

          while(At < GlyphArray->Count)
          {
            kbts_glyph *AtGlyph = &Glyphs[At];

            int Ok = 0;

            if(!(AtGlyph->Flags & (KBTS_GLYPH_FLAG_STCH_ENDPOINT | KBTS_GLYPH_FLAG_STCH_EXTENSION)) && (AtGlyph->UnicodeFlags & KBTS_UNICODE_FLAG_PART_OF_WORD))
            {
              Ok = 1;
            }

            if(Ok)
            {
              WordWidth += AtGlyph->AdvanceX;

              At += 1;
            }
            else
            {
              break;
            }
          }

          if(WordWidth > EndpointWidth)
          {
            kbts_sn ExtensionCount = (WordWidth - EndpointWidth) / ExtensionWidth;
            if((ExtensionWidth * ExtensionCount) < (WordWidth - EndpointWidth))
            {
              ExtensionCount += 1;
            }

            (void)ExtensionCount;
            (void)ExtensionIndex;
            (void)SawExtension;
            /* @Incomplete
            kbts_glyph_adjustment *ExtensionAdjustment = &Positions[ExtensionIndex];
            ExtensionAdjustment->LastRepeatIndex = ExtensionCount - 1;
            ExtensionAdjustment->RepeatOffsetX = (WordWidth - EndpointWidth - ExtensionWidth) / ExtensionCount;
            */
          }

          GlyphIndex = At;
        }
      }
      #endif
    }
    break;
    }

    if(0)
    {
      OutOfMemory:;
      Scratchpad->Error = KBTS_SHAPE_ERROR_OUT_OF_MEMORY;
    }
  }

  KBTS_INSTRUMENT_FUNCTION_END;
}

}}//qor::textshaping
