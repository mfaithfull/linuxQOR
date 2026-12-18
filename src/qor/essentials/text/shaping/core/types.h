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

// doc: docs/src/qor/essentials/text/shaping/core/types.md

#ifndef QOR_PP_H_TEXT_SHAPING_CORE_TYPES
#define QOR_PP_H_TEXT_SHAPING_CORE_TYPES

void kbts_FontCoverageTestBegin(kbts_font_coverage_test *Test, kbts_font *Font)
{
  Test->Font = Font;
  Test->BaseParentCount = 0;
  Test->BaseCodepoint = 0;
  Test->CurrentBaseError = 0;
  Test->Error = 0;
}

void kbts_FontCoverageTestCodepoint(kbts_font_coverage_test *Test, int Codepoint)
{
  if(!Test->Error)
  {
    kbts_u32 UCodepoint = (kbts_u32)Codepoint;
    int RecomposeBase = 0;

    if(!kbts__GetUnicodeCombiningClass(UCodepoint))
    {
      Test->Error |= Test->CurrentBaseError;
      Test->CurrentBaseError = 0;
      Test->BaseCodepoint = UCodepoint;

      RecomposeBase = 1;
    }
    else
    {
      kbts_u16 Id = (kbts_u16)kbts_CodepointToGlyphId(Test->Font, Codepoint);

      if(!Id)
      {
        KBTS__FOR(ParentIndex, 0, Test->BaseParentCount)
        {
          kbts_glyph_parent *Parent = &Test->BaseParents[ParentIndex];

          if(Parent->Codepoint1 == UCodepoint)
          {
            Test->BaseCodepoint = Parent->Codepoint;
            RecomposeBase = 1;

            break;
          }
        }

        if(!RecomposeBase)
        {
          Test->Error = 1;
        }
      }
    }

    if(RecomposeBase)
    {
      kbts_u32 BaseCodepoint = Test->BaseCodepoint;
      kbts_u16 BaseId = (kbts_u16)kbts_CodepointToGlyphId(Test->Font, (int)Test->BaseCodepoint);
      kbts_un BaseParentCount = 0;

      kbts_b32 Done = 0;
      while(!Done)
      {
        kbts_u32 ParentInfo = kbts__GetUnicodeParentInfo(BaseCodepoint);
        kbts_s32 *ParentDeltas = kbts__GetParentInfoDeltas(ParentInfo);

        BaseParentCount = 0;

        Done = 1;

        KBTS__FOR(ParentIndex, 0, BaseParentCount)
        {
          kbts_glyph_parent Parent = KBTS__ZERO;
          Parent.Codepoint = BaseCodepoint + (kbts_u32)ParentDeltas[ParentIndex];

          kbts_u64 Decomposition = kbts__GetUnicodeDecomposition(Parent.Codepoint);
          Parent.Codepoint1 = kbts__GetDecompositionCodepoint(Decomposition, 1);

          kbts_u16 RecompositionId = (kbts_u16)kbts_CodepointToGlyphId(Test->Font, (int)Parent.Codepoint);

          if(RecompositionId)
          {
            if(kbts__GetDecompositionSize(Decomposition) == 1)
            {
              BaseCodepoint = Parent.Codepoint;
              BaseId = RecompositionId;

              Done = 0;

              break;
            }
            else
            {
              Test->BaseParents[BaseParentCount++] = Parent;
            }
          }
        }
      }

      Test->BaseCodepoint = BaseCodepoint;
      Test->BaseParentCount = (kbts_u32)BaseParentCount;

      if(!BaseId)
      {
        Test->CurrentBaseError = 1;
      }
    }
  }
}

int kbts_FontCoverageTestEnd(kbts_font_coverage_test *Test)
{
  int Result = Test->CurrentBaseError | Test->Error;
  Test->Error = Result;
  return !Result;
}

typedef struct kbts__enabled_lookup
{
  kbts_u16 SequentialLookupIndex;
  kbts_u16 Value;
} kbts__enabled_lookup;

struct kbts_glyph_config
{
  kbts_allocator_function *Allocator;
  void *AllocatorData;

  kbts_u32 *EnabledLookupBits;
  kbts_u32 *DisabledLookupBits;

  kbts_glyph_flags EnabledFilterFlags;
  kbts_glyph_flags DisabledFilterFlags;

  kbts__enabled_lookup *NonBinaryEnabledLookups;
  kbts_u32 NonBinaryEnabledLookupCount;
};

typedef struct kbts__arena_block
{
  kbts_arena_block_header Header;
  void *BaseAllocation; // For freeing

  kbts_un Size;
  kbts_un Used;

  // char Memory[Size]; // if Memory is NULL
} kbts__arena_block;

typedef struct kbts__arena_lifetime
{
  kbts_arena *Arena;
  kbts_arena_block_header *BlockHeader;
  kbts_un Used;
} kbts__arena_lifetime;

typedef struct kbts__glyph_list
{
  kbts_glyph *SentinelPrev;
  kbts_glyph *SentinelNext;
  kbts_glyph *OneBeforeFirst;
  kbts_glyph *OnePastLast;
} kbts__glyph_list;

typedef struct kbts__baked_feature
{
  kbts_u16 *Indices;
  kbts_u32 Count;
  kbts_u32 FeatureTag;
  kbts_u32 FeatureId;
  kbts_u32 SkipFlags;
  kbts_u32 GlyphFilter;
} kbts__baked_feature;

struct kbts__bucketed_glyph
{
  kbts_glyph *Glyph;
  kbts_u32 SortKey;
  kbts_u16 FeatureValue;
};

typedef kbts_u32 kbts__indic_script;
enum kbts__indic_script_enum
{
  KBTS__INDIC_SCRIPT_NONE,
  KBTS__INDIC_SCRIPT_BENGALI,
  KBTS__INDIC_SCRIPT_DEVANAGARI,
  KBTS__INDIC_SCRIPT_GUJARATI,
  KBTS__INDIC_SCRIPT_GURMUKHI,
  KBTS__INDIC_SCRIPT_KANNADA,
  KBTS__INDIC_SCRIPT_MALAYALAM,
  KBTS__INDIC_SCRIPT_ODIA,
  KBTS__INDIC_SCRIPT_TAMIL,
  KBTS__INDIC_SCRIPT_TELUGU,

  KBTS__INDIC_SCRIPT_COUNT,
};

static kbts__indic_script kbts__IndicScriptFromScript(kbts_script Script)
{
  kbts__indic_script Result = KBTS__INDIC_SCRIPT_NONE;

  switch(Script)
  {
  case KBTS_SCRIPT_BENGALI: Result = KBTS__INDIC_SCRIPT_BENGALI; break;
  case KBTS_SCRIPT_DEVANAGARI: Result = KBTS__INDIC_SCRIPT_DEVANAGARI; break;
  case KBTS_SCRIPT_GUJARATI: Result = KBTS__INDIC_SCRIPT_GUJARATI; break;
  case KBTS_SCRIPT_GURMUKHI: Result = KBTS__INDIC_SCRIPT_GURMUKHI; break;
  case KBTS_SCRIPT_KANNADA: Result = KBTS__INDIC_SCRIPT_KANNADA; break;
  case KBTS_SCRIPT_MALAYALAM: Result = KBTS__INDIC_SCRIPT_MALAYALAM; break;
  case KBTS_SCRIPT_ODIA: Result = KBTS__INDIC_SCRIPT_ODIA; break;
  case KBTS_SCRIPT_TAMIL: Result = KBTS__INDIC_SCRIPT_TAMIL; break;
  case KBTS_SCRIPT_TELUGU: Result = KBTS__INDIC_SCRIPT_TELUGU; break;
  }

  return Result;
}

#define KBTS__INDIC_SCRIPT_PROPERTY_WORD(ViramaCodepoint, BlwfPostOnly, RephPosition, RephEncoding, RightSideMatraPosition, AboveBaseMatraPosition, BelowBaseMatraPosition) (((kbts_u64)ViramaCodepoint) | ((kbts_u64)BlwfPostOnly << 21) | ((kbts_u64)RephPosition << 22) | ((kbts_u64)RephEncoding << 25) | ((kbts_u64)RightSideMatraPosition << 29) | ((kbts_u64)AboveBaseMatraPosition << 33) | ((kbts_u64)BelowBaseMatraPosition << 37))
static kbts_u64 kbts__IndicScriptProperties[KBTS__INDIC_SCRIPT_COUNT] = {
  /* NONE */       0,
  /* BENGALI */    KBTS__INDIC_SCRIPT_PROPERTY_WORD(0x9CD, 0, KBTS__REPH_POSITION_AFTER_SUBJOINED,  KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_NONE,             KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* DEVANAGARI */ KBTS__INDIC_SCRIPT_PROPERTY_WORD(0x94D, 0, KBTS__REPH_POSITION_BEFORE_POST,      KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED, KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED,  KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* GUJARATI */   KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xACD, 0, KBTS__REPH_POSITION_BEFORE_POST,      KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED,  KBTS__SYLLABIC_POSITION_AFTER_POST),
  /* GURMUKHI */   KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xA4D, 0, KBTS__REPH_POSITION_BEFORE_SUBJOINED, KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_AFTER_POST,       KBTS__SYLLABIC_POSITION_AFTER_POST),
  /* KANNADA */    KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xCCD, 1, KBTS__REPH_POSITION_AFTER_POST,       KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_NONE,            KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED, KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED),
  /* MALAYALAM */  KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xD4D, 0, KBTS__REPH_POSITION_AFTER_MAIN,       KBTS__REPH_ENCODING_LOGICAL_REPHA, KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_NONE,             KBTS__SYLLABIC_POSITION_AFTER_POST),
  /* ODIA */       KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xB4D, 0, KBTS__REPH_POSITION_AFTER_MAIN,       KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_AFTER_MAIN,       KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED),
  /* TAMIL */      KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xBCD, 0, KBTS__REPH_POSITION_AFTER_POST,       KBTS__REPH_ENCODING_IMPLICIT,      KBTS__SYLLABIC_POSITION_AFTER_POST,      KBTS__SYLLABIC_POSITION_AFTER_SUBJOINED,  KBTS__SYLLABIC_POSITION_AFTER_POST),
  /* TELUGU */     KBTS__INDIC_SCRIPT_PROPERTY_WORD(0xC4D, 1, KBTS__REPH_POSITION_AFTER_POST,       KBTS__REPH_ENCODING_EXPLICIT,      KBTS__SYLLABIC_POSITION_NONE,            KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED, KBTS__SYLLABIC_POSITION_BEFORE_SUBJOINED),
};
qor_pp_forceinline kbts_u32 kbts__IndicScriptProperties_ViramaCodepoint(kbts_u64 Properties)
{
  kbts_u32 Result = (kbts_u32)(Properties & 0x1FFFFF);
  return Result;
}
qor_pp_forceinline kbts_b32 kbts__IndicScriptProperties_BlwfPostOnly(kbts_u64 Properties)
{
  kbts_b32 Result = (kbts_b32)(Properties & 0x200000);
  return Result;
}
qor_pp_forceinline kbts__reph_position kbts__IndicScriptProperties_RephPosition(kbts_u64 Properties)
{
  kbts__reph_position Result = (kbts__reph_position)((Properties >> 22) & 7);
  return Result;
}
qor_pp_forceinline kbts__reph_encoding kbts__IndicScriptProperties_RephEncoding(kbts_u64 Properties)
{
  kbts__reph_encoding Result = (kbts__reph_encoding)((Properties >> 25) & 0xF);
  return Result;
}
qor_pp_forceinline kbts__syllabic_position kbts__IndicScriptProperties_RightSideMatraPosition(kbts_u64 Properties)
{
  kbts__syllabic_position Result = (kbts__syllabic_position)((Properties >> 29) & 0xF);
  return Result;
}
qor_pp_forceinline kbts__syllabic_position kbts__IndicScriptProperties_AboveBaseMatraPosition(kbts_u64 Properties)
{
  kbts__syllabic_position Result = (kbts__syllabic_position)((Properties >> 33) & 0xF);
  return Result;
}
qor_pp_forceinline kbts__syllabic_position kbts__IndicScriptProperties_BelowBaseMatraPosition(kbts_u64 Properties)
{
  kbts__syllabic_position Result = (kbts__syllabic_position)((Properties >> 37) & 0xF);
  return Result;
}

typedef struct kbts__bucketed_glyph_block_header
{
  struct kbts__bucketed_glyph_block_header *Prev;
  struct kbts__bucketed_glyph_block_header *Next;
} kbts__bucketed_glyph_block_header;

typedef struct kbts__bucketed_glyph_block
{
  kbts__bucketed_glyph_block_header Header;
  kbts_b32 StartOfAllocation;
  kbts_u32 Count;
  kbts__bucketed_glyph Glyphs[KBTS__BUCKETED_GLYPHS_PER_BLOCK];
} kbts__bucketed_glyph_block;

#define KBTS__MAX_VARIATION_AXIS_COUNT 32
#define KBTS_MAX_SIMULTANEOUS_FEATURES 256
#define KBTS_MAX_OUTPUT_GLYPHS_PER_INPUT_GLYPH 256
typedef struct kbts__item_variation_store kbts__item_variation_store;
struct kbts_shape_scratchpad
{
  kbts_allocator_function *Allocator;
  void *AllocatorData;
  kbts_b32 SelfAllocated;

  void *ScratchMemory;

  kbts_shape_config *Config;

  kbts_u32 ApproximateInputGlyphCount;
  kbts_u32 ApproximateOutputGlyphCount;

  kbts_u32 *GlyphLookupSubtableMatrix;
  kbts_u32 *LookupSubtableIndexOffsets;
  kbts_u32 GlyphIdCount;
  kbts_u32 LookupSubtableCount;
  kbts_u32 GposLookupIndexOffset;
  kbts_u32 SequentialLookupCount;

  kbts_s16 *VariationVectorNormalized;

  kbts__item_variation_store *GdefItemVariationStore;

  kbts__bucketed_glyph_block_header *LookupGlyphBuckets;
  kbts__bucketed_glyph_block_header FreeBucketedBlockSentinel;

  kbts__feature_set LookupFeatures;

  kbts__glyph_list Cluster;
  kbts_b32 RealCluster;
  kbts_b32 ClusterAtStartOfWord;

  kbts_glyph *LookupOnePastLastGlyph;
  kbts_u32 LookupOnePastLastGlyphIndex;

  kbts_u32 NextGlyphUid;

  kbts_u32 Ip;
  kbts__op_kind OpKind;

  kbts_direction RunDirection;

  kbts_u32 SequentialLookupIndexIndex;
  kbts_u32 FeatureStagesRead;

  kbts_shape_error Error;
};

#define KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB 6
#define KBTS__INPUT_CODEPOINT_ONE_PAST_LAST_BLOCK_MSB 27

typedef kbts_u32 kbts__context_font_flags;
enum kbts__context_font_flags_enum
{
  KBTS__CONTEXT_FONT_FLAG_NONE = 0,
  KBTS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY = 1,
};

typedef struct kbts__interned_context_font_info
{
  kbts_font *Font;
  float *VariationVector;
  kbts_s16 *VariationVectorNormalized;
  kbts_u32 Hash;
} kbts__interned_context_font_info;

typedef struct kbts__context_font_info
{
  kbts_font *Font;
  float *VariationVector;

  kbts__interned_context_font_info *Interned;
  kbts__context_font_flags Flags;
} kbts__context_font_info;

typedef struct kbts__existing_shape_config
{
  kbts_shape_config *Config;
  kbts_u32 ConfigWriteCursor;
  kbts_u32 CacheBinIndex;

  kbts_u32 FontHash;
  kbts_u32 LastUsedTimestamp;
} kbts__existing_shape_config;

typedef kbts_u32 kbts__context_flags;
enum kbts__context_flags_enum
{
  KBTS__CONTEXT_FLAG_NONE,

  KBTS__CONTEXT_FLAG_MANUAL_SEGMENTATION = 1,
  KBTS__CONTEXT_FLAG_START_OF_MANUAL_RUN = 2,
  KBTS__CONTEXT_FLAG_USE_MANUAL_BREAK_INFO = 4,
  KBTS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY = 8,
  KBTS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY = 0x10,
};

typedef struct kbts__context_font
{
  kbts__arena_lifetime Lifetime;
  kbts__context_font_info Info;
  kbts_u16 Generation;
} kbts__context_font;

typedef struct kbts__existing_glyph_config
{
  kbts_glyph_config *GlyphConfig;

  kbts_feature_override *FeatureOverrides;
  int FeatureOverrideCount;

  kbts_u32 ConfigSize;
  kbts_u32 ConfigWriteCursor;
  kbts_u32 Hash;
} kbts__existing_glyph_config;

typedef struct kbts__existing_shape_config_block_header
{
  struct kbts__existing_shape_config_block_header *Prev;
  struct kbts__existing_shape_config_block_header *Next;
} kbts__existing_shape_config_block_header;

#define KBTS__EXISTING_SHAPE_CONFIGS_PER_BLOCK 32
typedef struct kbts__existing_shape_config_block
{
  kbts__existing_shape_config_block_header Header;

  kbts_u32 OccupiedBits;
  kbts__existing_shape_config Items[KBTS__EXISTING_SHAPE_CONFIGS_PER_BLOCK];
} kbts__existing_shape_config_block;

typedef struct kbts__huge_shape_config
{
  kbts__existing_shape_config_block *Block;
  kbts_u32 IndexWithinBlock;
} kbts__huge_shape_config;

typedef struct kbts__existing_glyph_config_block_header
{
  struct kbts__existing_glyph_config_block_header *Prev;
  struct kbts__existing_glyph_config_block_header *Next;
} kbts__existing_glyph_config_block_header;

#define KBTS__EXISTING_GLYPH_CONFIGS_PER_BLOCK 32
typedef struct kbts__existing_glyph_config_block
{
  kbts__existing_glyph_config_block_header Header;

  kbts_u32 OccupiedBits;
  kbts__existing_glyph_config Items[KBTS__EXISTING_GLYPH_CONFIGS_PER_BLOCK];
} kbts__existing_glyph_config_block;

struct kbts__shape_codepoint
{
  kbts__interned_context_font_info *FontInfo; // Only set when (BreakFlags & KBTS_BREAK_FLAG_GRAPHEME) != 0.

  kbts_feature_override *FeatureOverrides;
  int FeatureOverrideCount;

  int Codepoint;
  int UserId;

  // @Memory: Pack these into u8s.
  kbts_break_flags BreakFlags;
  kbts_script Script; // Only set when (BreakFlags & KBTS_BREAK_FLAG_SCRIPT) != 0.
  kbts_direction Direction; // Only set when (BreakFlags & KBTS_BREAK_FLAG_DIRECTION) != 0.
  kbts_direction ParagraphDirection; // Only set when (BreakFlags & KBTS_BREAK_FLAG_PARAGRAPH_DIRECTION) != 0.
};

typedef struct kbts__context_font_block_header
{
  struct kbts__context_font_block_header *Prev;
  struct kbts__context_font_block_header *Next;

  kbts_b32 Visited;
} kbts__context_font_block_header;

#ifndef KBTS_CONTEXT_FONTS_PER_BLOCK
#define KBTS_CONTEXT_FONTS_PER_BLOCK 32
#endif

// Hopefully, this is enough of a safeguard against weird user #defines..?
#define KBTS__CONTEXT_FONTS_PER_BLOCK (KBTS_CONTEXT_FONTS_PER_BLOCK)

typedef struct kbts__context_font_block
{
  kbts__context_font_block_header Header;

  kbts__context_font Fonts[KBTS__CONTEXT_FONTS_PER_BLOCK];
} kbts__context_font_block;

enum {KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT = 3};

static const kbts_u32 kbts__ShapeConfigCacheBinSizes[KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT + 1] = {
  8 * 1024,
  32 * 1024,
  128 * 1024,
  512 * 1024,
};

typedef struct kbts__fifo_bin
{
  char *Base;
  kbts_u32 WriteCursor;
} kbts__fifo_bin;

enum {
  KBTS__GLYPH_CONFIG_CACHE_BIN_SIZE = 4096,
  KBTS__HUGE_SHAPE_CONFIG_CAPACITY = 6,
};

struct kbts_shape_context
{
  kbts_arena PermanentArena;
  kbts_arena FontArena;
  kbts_arena ConfigArena;
  kbts_arena ScratchArena;

  kbts_allocator_function *SelfAllocator;
  void *SelfAllocatorData;

  kbts__interned_context_font_info DummyFontInfo;

  kbts__shape_codepoint *LastGraphemeBreak;
  kbts_u32 LastGraphemeBreakIndex;
  kbts_u32 LastLineBreakIndex;
  kbts_u32 BreakStartIndex;

  kbts_u32 FontCount;
  kbts__context_font_block_header FontBlockSentinel;

  kbts_un InputCodepointCount;
  int NextUserId;
  kbts__shape_codepoint *InputBlocks[KBTS__INPUT_CODEPOINT_ONE_PAST_LAST_BLOCK_MSB - KBTS__INPUT_CODEPOINT_FIRST_BLOCK_MSB];

  kbts_glyph_storage GlyphStorage;

  kbts_shape_context_flags PublicFlags; // Flags that can be set by the user at creation time.
  kbts__context_flags Flags;
  kbts_direction ManualRunDirection;
  kbts_script ManualRunScript;

  kbts_feature_override *CurrentFeatureOverrides;
  kbts_variation *CurrentGlobalVariations;
  kbts_u32 CurrentFeatureOverrideCount;
  kbts_u32 CurrentGlobalVariationCount;

  kbts_direction ParagraphDirection;
  kbts_language Language;

  kbts__interned_context_font_info *RunFontInfo;
  kbts_script RunScript;
  // This may be different from ParagraphDirection if ParagraphDirection == KBTS_DIRECTION_DONT_KNOW.
  kbts_direction RunParagraphDirection;
  kbts_direction RunDirection;
  kbts_shape_codepoint_iterator RunCodepointIterator;
  kbts_b32 DoneShapingRuns;

  kbts_u32 FindOrCreateShapeConfigTimestamp;
  kbts_u32 FindOrCreateGlyphConfigTimestamp;
  kbts__existing_shape_config_block_header ExistingShapeConfigBlockSentinel;
  kbts__existing_glyph_config_block_header ExistingGlyphConfigBlockSentinel;

  kbts_u32 HugeShapeConfigCount;
  kbts__huge_shape_config HugeShapeConfigs[KBTS__HUGE_SHAPE_CONFIG_CAPACITY];

  kbts__fifo_bin ShapeConfigCacheBins[KBTS__SHAPE_CONFIG_CACHE_BIN_COUNT];
  kbts__fifo_bin GlyphConfigCacheBin;

  kbts_u32 ScratchFeatureOverrideCount;
  kbts_feature_override ScratchFeatureOverrides[KBTS_MAX_SIMULTANEOUS_FEATURES];

  kbts_u32 ScratchGlobalVariationCount;
  kbts_variation ScratchGlobalVariations[KBTS__MAX_VARIATION_AXIS_COUNT];

  kbts_break_state BreakState;

  kbts_shape_error Error;
};

qor_pp_forceinline kbts_b32 kbts__ExistingShapeConfigBlockIsValid(kbts_shape_context *Context, kbts__existing_shape_config_block *Block)
{
  kbts_b32 Result = &Block->Header != &Context->ExistingShapeConfigBlockSentinel;
  return Result;
}
qor_pp_forceinline kbts_b32 kbts__ExistingGlyphConfigBlockIsValid(kbts_shape_context *Context, kbts__existing_glyph_config_block *Block)
{
  kbts_b32 Result = &Block->Header != &Context->ExistingGlyphConfigBlockSentinel;
  return Result;
}

typedef struct kbts__indic_script_properties
{
  kbts_u32 ViramaCodepoint;
  kbts_u8 BlwfPostOnly;
  kbts__reph_position RephPosition;
  kbts__reph_encoding RephEncoding;
  kbts__syllabic_position RightSideMatraPosition;
  kbts__syllabic_position AboveBaseMatraPosition;
  kbts__syllabic_position BelowBaseMatraPosition;
} kbts__indic_script_properties;

typedef struct kbts__sequential_lookup
{
  kbts_u32 GlyphFilter;
  kbts_u32 SkipFlags;
  kbts_u16 LookupIndex;
} kbts__sequential_lookup;

typedef kbts_u32 kbts_shape_config_flags;
enum kbts__shape_config_flags_enum
{
  KBTS__SHAPE_CONFIG_FLAG_NONE = 0,
  KBTS__SHAPE_CONFIG_FLAG_INDIC3
};

#define KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK 3
struct kbts_shape_config
{
  kbts_allocator_function *Allocator;
  void *AllocatorData;

  kbts_font *Font;
  kbts_script Script;
  kbts__langsys *Langsys[KBTS_SHAPING_TABLE_COUNT];
  kbts__op_list OpList;

  kbts_shaper Shaper;
  kbts_shaper_properties *ShaperProperties;

  kbts_uid Uid;
  kbts_u32 SizeNotCountingAlignment;

  kbts__feature *Blwf;
  kbts__feature *Pref;
  kbts__feature *Pstf;
  kbts__feature *Locl;
  kbts__feature *Rphf;
  kbts__feature *Half;
  kbts__feature *Vatu;

  kbts_u32 GlyphCount;
  kbts_u32 LookupCount;
  kbts_u32 OffsetToFeatureStageFirstLookupIndices; // u16 [OpList.FeatureStageCount + 1]
  kbts_u32 OffsetToSequentialLookups; // sequential_lookups[LookupCount]
  kbts_u32 OffsetToIdSequentialLookupMatrix; // u32[]

  kbts_u32 BytesPerMatrixBlockIndex; // 1, 2 or 4. 0 means uncompressed.
  kbts_u32 MatrixBlockEquivalenceClassCount; // Maps a flat block index to a deduped block index.
  kbts_u32 OffsetToMatrixBlockEquivalenceClassesPacked; // u_BytesPerMatrixBlockIndex[MatrixBlockEquivalenceClassCount]

  // Indic
  kbts_glyph Virama;

  kbts_glyph DottedCircle;
  kbts_glyph Whitespace;

  // Thai
  kbts_glyph Nikhahit;
  kbts_glyph SaraAa;
};
qor_pp_forceinline kbts_u16 *kbts__shape_config_FeatureStageFirstLookupIndices(kbts_shape_config *Config)
{
  kbts_u16 *Result = KBTS__POINTER_OFFSET(kbts_u16, Config, Config->OffsetToFeatureStageFirstLookupIndices);
  return Result;
}
qor_pp_forceinline kbts__sequential_lookup *kbts__shape_config_SequentialLookups(kbts_shape_config *Config)
{
  kbts__sequential_lookup *Result = KBTS__POINTER_OFFSET(kbts__sequential_lookup, Config, Config->OffsetToSequentialLookups);
  return Result;
}
qor_pp_forceinline kbts_u32 *kbts__shape_config_IdSequentialLookupMatrix(kbts_shape_config *Config)
{
  kbts_u32 *Result = KBTS__POINTER_OFFSET(kbts_u32, Config, Config->OffsetToIdSequentialLookupMatrix);
  return Result;
}

qor_pp_forceinline kbts_un kbts__ReadPackedUnsigned(void *Base, kbts_un Index, kbts_un Width)
{
  kbts_un Result;
  if(Width == 1)
  {
    Result = ((kbts_u8 *)Base)[Index];
  }
  else if(Width == 2)
  {
    Result = ((kbts_u16 *)Base)[Index];
  }
  else
  {
    Result = ((kbts_u32 *)Base)[Index];
  }
  return Result;
}

qor_pp_forceinline kbts_un kbts__MatrixWordsPerRow(kbts_un SequentialLookupCount)
{
  kbts_un Result = (SequentialLookupCount + 31) / 32;
  return Result;
}

qor_pp_forceinline kbts_u32 kbts__BlockMatrixWord(kbts_shape_config *Config, void *BlockEquivalenceClassesPacked, kbts_u32 *Blocks, kbts_un FlatWordIndex)
{
  kbts_un BlockIndex = FlatWordIndex >> KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK;
  kbts_un EquivalenceClassCount = Config->MatrixBlockEquivalenceClassCount;

  if(BlockIndex >= EquivalenceClassCount)
  {
    BlockIndex = EquivalenceClassCount - 1;
  }

  kbts_un Block = kbts__ReadPackedUnsigned(BlockEquivalenceClassesPacked, BlockIndex, Config->BytesPerMatrixBlockIndex);

  kbts_u32 Result = Blocks[(Block << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK) + (FlatWordIndex & ((1u << KBTS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK) - 1))];
  return Result;
}

static const kbts_u8 kbts__CmapFormatPrecedence[14] = {1, 0, 1, 0, 2, 0, 1, 0, 3, 0, 3, 0, 4, 5};

static int kbts__ShaperClearsMarkAdvancesInPostGposFixup(kbts_u32 Shaper)
{
  int Result = (1 << Shaper) & ((1 << KBTS_SHAPER_ARABIC) | (1 << KBTS_SHAPER_DEFAULT) | (1 << KBTS_SHAPER_HEBREW));
  return Result;
}

qor_pp_forceinline kbts_u32 kbts__ReadU32Unaligned_(kbts_u32 *Data)
{
  kbts_u32 Result;
  std::memcpy(&Result, (void *)Data, sizeof(kbts_u32));
  return Result;
}
qor_pp_forceinline kbts_u16 kbts__ReadU16Unaligned_(const kbts_u16 *Data)
{
  kbts_u16 Result;
  std::memcpy(&Result, (void *)Data, sizeof(kbts_u16));
  return Result;
}
qor_pp_forceinline kbts_s16 kbts__ReadS16Unaligned_(kbts_s16 *Data)
{
  kbts_s16 Result;
  std::memcpy(&Result, (void *)Data, sizeof(kbts_s16));
  return Result;
}
qor_pp_forceinline void kbts__WriteU32Unaligned_(kbts_u32 *Dest, kbts_u32 Value)
{
  std::memcpy((void *)Dest, &Value, sizeof(kbts_u32));
}
qor_pp_forceinline void kbts__WriteU16Unaligned_(kbts_u16 *Dest, kbts_u16 Value)
{
  std::memcpy((void *)Dest, &Value, sizeof(kbts_u16));
}

#ifndef kbts__ReadU16Unaligned
#define kbts__ReadU16Unaligned(Pointer) kbts__ReadU16Unaligned_(Pointer)
#endif
#ifndef kbts__ReadU32Unaligned
#define kbts__ReadU32Unaligned(Pointer) kbts__ReadU32Unaligned_(Pointer)
#endif
#ifndef kbts__ReadS16Unaligned
#define kbts__ReadS16Unaligned(Pointer) kbts__ReadS16Unaligned_(Pointer)
#endif
#ifndef kbts__WriteU16Unaligned
#define kbts__WriteU16Unaligned(Pointer, Value) kbts__WriteU16Unaligned_(Pointer, Value)
#endif
#ifndef kbts__OverwriteU16Unaligned
#define kbts__OverwriteU16Unaligned(Pointer, Value) kbts__WriteU16Unaligned_(Pointer, Value)
#endif
#ifndef kbts__WriteU32Unaligned
#define kbts__WriteU32Unaligned(Pointer, Value) kbts__WriteU32Unaligned_(Pointer, Value)
#endif
#ifndef kbts__MarkOkToRead
#define kbts__MarkOkToRead(Pointer, Size)
#endif

qor_pp_forceinline kbts_u32 kbts__ReadU32UnalignedEndOfBuffer(void *Data, kbts_un Left)
{
  kbts_un Overhang = 4 - Left;
  kbts_u32 Result = kbts__ReadU32Unaligned((kbts_u32 *)((char *)Data - Overhang));
  // @Endianness
  Result >>= Overhang * 8;
  return Result;
}

static void kbts__ByteSwapArray16Unchecked(kbts_u16 *Array, kbts_un Count)
{
  KBTS__FOR(It, 0, Count)
  {
    kbts_u16 X = kbts__ReadU16Unaligned(&Array[It]);
    kbts__WriteU16Unaligned(&Array[It], kbts__ByteSwap16(X));
  }
}

static void kbts__ByteSwapArray32Unchecked(kbts_u32 *Array, kbts_un Count)
{
  KBTS__FOR(WordIndex, 0, Count)
  {
    kbts_u32 Word = kbts__ReadU32Unaligned(&Array[WordIndex]);
    Word = kbts__ByteSwap32(Word);
    kbts__WriteU32Unaligned(&Array[WordIndex], Word);
  }
}

qor_pp_forceinline kbts_u16 kbts__ReadU16Be(kbts_u16 *Pointer)
{
  // We use ReadU16Unaligned_ instead of the wrapper macro because validation only happens once we
  // start byteswapping.
  kbts_u16 Result = kbts__ByteSwap16(kbts__ReadU16Unaligned_(Pointer));
  return Result;
}

static kbts_u16 kbts__ByteSwap16InPlaceUnchecked(kbts_u16 *X)
{
  kbts_u16 Result = kbts__ReadU16Unaligned(X);
  Result = kbts__ByteSwap16(Result);
  kbts__WriteU16Unaligned(X, Result);
  return Result;
}

static kbts_u32 kbts__ByteSwap32InPlaceUnchecked(kbts_u32 *X)
{
  kbts_u32 Result = kbts__ReadU32Unaligned(X);
  Result = kbts__ByteSwap32(Result);
  kbts__WriteU32Unaligned(X, Result);
  return Result;
}

static kbts_u64 kbts__ContainsFeature(kbts__feature_set *Set, kbts__feature_id Id)
{
  kbts_un WordIndex = Id / 64;
  kbts_un BitIndex = Id % 64;

  kbts_u64 Result = Set->Flags[WordIndex] & (1ull << BitIndex);
  return Result;
}

static void kbts__AddFeature(kbts__feature_set *Set, kbts__feature_id Id)
{
  kbts_un WordIndex = Id / 64;
  kbts_un BitIndex = Id % 64;

  Set->Flags[WordIndex] |= 1ull << BitIndex;
}

#endif//QOR_PP_H_TEXT_SHAPING_CORE_TYPES
