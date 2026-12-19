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

// doc: docs/src/qor/essentials/text/shaping/font/ttf_tables.md

#ifndef QOR_PP_H_TEXT_SHAPING_FONT_TTF_TABLES
#define QOR_PP_H_TEXT_SHAPING_FONT_TTF_TABLES

namespace qor{ namespace textshaping{

//
// TTF struct definitions.
//

enum
{
  KBTS__GLYPH_CLASS_BASE = 1,
  KBTS__GLYPH_CLASS_LIGATURE = 2,
  KBTS__GLYPH_CLASS_MARK = 3,
  KBTS__GLYPH_CLASS_COMPONENT = 4,
};

enum
{
  KBTS__LOOKUP_FLAG_RIGHT_TO_LEFT = 1 << 0,
  KBTS__LOOKUP_FLAG_IGNORE_BASE_GLYPHS = 1 << 1,
  KBTS__LOOKUP_FLAG_IGNORE_LIGATURES = 1 << 2,
  KBTS__LOOKUP_FLAG_IGNORE_MARKS = 1 << 3,
  KBTS__LOOKUP_FLAG_USE_MARK_FILTERING_SET = 1 << 4,

  KBTS__LOOKUP_FLAG_MARK_ATTACHMENT_CLASS_FILTER = 0xFF00,
};

enum
{
  KBTS__OS2_WIDTH_ULTRA_CONDENSED = 1,
  KBTS__OS2_WIDTH_EXTRA_CONDENSED = 2,
  KBTS__OS2_WIDTH_CONDENSED = 3,
  KBTS__OS2_WIDTH_SEMI_CONDENSED = 4,
  KBTS__OS2_WIDTH_MEDIUM = 5,
  KBTS__OS2_WIDTH_SEMI_EXPANDED = 6,
  KBTS__OS2_WIDTH_EXPANDED = 7,
  KBTS__OS2_WIDTH_EXTRA_EXPANDED = 8,
  KBTS__OS2_WIDTH_ULTRA_EXPANDED = 9,
};

enum
{
  KBTS__VALUE_FORMAT_X_PLACEMENT = 1 << 0,
  KBTS__VALUE_FORMAT_Y_PLACEMENT = 1 << 1,
  KBTS__VALUE_FORMAT_X_ADVANCE = 1 << 2,
  KBTS__VALUE_FORMAT_Y_ADVANCE = 1 << 3,
  KBTS__VALUE_FORMAT_X_PLACEMENT_DEVICE = 1 << 4,
  KBTS__VALUE_FORMAT_Y_PLACEMENT_DEVICE = 1 << 5,
  KBTS__VALUE_FORMAT_X_ADVANCE_DEVICE = 1 << 6,
  KBTS__VALUE_FORMAT_Y_ADVANCE_DEVICE = 1 << 7,
};

enum
{
  KBTS__OS2_SELECTION_FLAG_NONE,

  KBTS__OS2_SELECTION_FLAG_ITALIC = (1 << 0),
  KBTS__OS2_SELECTION_FLAG_UNDERSCORE = (1 << 1),
  KBTS__OS2_SELECTION_FLAG_NEGATIVE = (1 << 2),
  KBTS__OS2_SELECTION_FLAG_OUTLINED = (1 << 3),
  KBTS__OS2_SELECTION_FLAG_STRIKEOUT = (1 << 4),
  KBTS__OS2_SELECTION_FLAG_BOLD = (1 << 5),
  KBTS__OS2_SELECTION_FLAG_REGULAR = (1 << 6),
  KBTS__OS2_SELECTION_FLAG_USE_TYPO_METRICS = (1 << 7),
  KBTS__OS2_SELECTION_FLAG_WWS = (1 << 8),
  KBTS__OS2_SELECTION_FLAG_OBLIQUE = (1 << 9),
};

#pragma pack(push, 1)

typedef struct kbts__script_record
{
  kbts_u32 Tag;
  kbts_u16 Offset;
} kbts__script_record;

typedef struct kbts__script_list
{
  kbts_u16 Count;
  // kbts__script_record Records[Count];
} kbts__script_list;

typedef struct kbts__ot_script
{
  kbts_u16 DefaultLangsysOffset;
  kbts_u16 Count;
  // kbts__langsys_record Records[Count];
} kbts__ot_script;

typedef struct kbts__langsys_record
{
  kbts_u32 Tag;
  kbts_u16 Offset;
} kbts__langsys_record;

struct kbts__langsys
{
  kbts_u16 LookupOrderOffset; // reserved
  kbts_u16 RequiredFeatureIndex;
  kbts_u16 FeatureIndexCount;
  // kbts_u16 FeatureIndices[FeatureIndexCount];
};

typedef struct kbts__feature_list
{
  kbts_u16 Count;
  // kbts__feature_record Records[Count];
} kbts__feature_list;

typedef struct kbts__feature_record
{
  kbts_u32 Tag;
  kbts_u16 Offset;
} kbts__feature_record;

struct kbts__feature
{
  kbts_u16 FeatureParamsOffset;
  kbts_u16 LookupIndexCount;
  // kbts_u16 LookupIndices[LookupIndexCount];
};

typedef struct kbts__lookup_list
{
  kbts_u16 Count;
  // kbts_u16 Offsets[Count];
} kbts__lookup_list;

// Lookups are used both in GSUB and GPOS.
// Type means either GSUB Lookup Type, or GPOS Lookup Type, depending on the table we are parsing.
typedef struct kbts__lookup
{
  kbts_u16 Type;
  kbts_u16 Flag;
  kbts_u16 SubtableCount;
  // kbts_u16 SubtableOffsets[SubtableCount];
  // If USE_MARK_FILTERING_SET:
  // kbts_u16 MarkFilteringSet;
} kbts__lookup;

typedef struct kbts__coverage
{
  kbts_u16 Format;
  kbts_u16 Count;
  // If Format == 1:
  //   kbts_u16 GlyphArray[Count];
  // If Format == 2:
  //   kbts__range_record Ranges[Count];
} kbts__coverage;

typedef struct kbts__range_record
{
  kbts_u16 StartGlyphId;
  kbts_u16 EndGlyphId;
  kbts_u16 StartCoverageIndex;
} kbts__range_record;

typedef struct kbts__class_definition_1
{
  kbts_u16 Format;
  kbts_u16 StartGlyphId;
  kbts_u16 GlyphCount;
  // kbts_u16 ClassValues[GlyphCount];
} kbts__class_definition_1;

typedef struct kbts__class_definition_2
{
  kbts_u16 Format;
  kbts_u16 Count;
  // kbts__class_range_record Ranges[Count];
} kbts__class_definition_2;

typedef struct kbts__class_range_record
{
  kbts_u16 StartGlyphId;
  kbts_u16 EndGlyphId;
  kbts_u16 Class;
} kbts__class_range_record;

typedef struct kbts__sequence_lookup_record
{
  kbts_u16 SequenceIndex;
  kbts_u16 LookupListIndex;
} kbts__sequence_lookup_record;

typedef struct kbts__sequence_rule
{
  kbts_u16 GlyphCount;
  kbts_u16 SequenceLookupCount;
  // kbts_u16 InputSequence[GlyphCount - 1];
  // kbts__sequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} kbts__sequence_rule;

typedef struct kbts__sequence_rule_set
{
  kbts_u16 Count;
  // kbts_u16 Offsets[Count];
} kbts__sequence_rule_set;

typedef struct kbts__sequence_context_1
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 SeqRuleSetCount;
  // kbts_u16 SeqRuleSetOffsets[];
} kbts__sequence_context_1;

typedef struct kbts__sequence_context_2
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 ClassDefOffset;
  kbts_u16 ClassSequenceRuleSetCount;
  // kbts_u16 ClassSequenceRuleSetOffsets[ClassSequenceRuleSetCount]; May be NULL!
} kbts__sequence_context_2;

typedef struct kbts__class_sequence_rule_set
{
  kbts_u16 Count;
  // kbts_u16 ClassSequenceRuleOffsets[Count];
} kbts__class_sequence_rule_set;

typedef struct kbts__class_sequence_rule
{
  kbts_u16 GlyphCount;
  kbts_u16 SequenceLookupCount;
  // kbts_u16 InputSequence[GlyphCount-1];
  // kbts__sequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} kbts__class_sequence_rule;

typedef struct kbts__sequence_context_3
{
  kbts_u16 Format;
  kbts_u16 GlyphCount;
  kbts_u16 SequenceLookupCount;
  // kbts_u16 CoverageOffsets[GlyphCount];
  // kbts__sequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} kbts__sequence_context_3;

typedef struct kbts__chained_sequence_context_1
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 ChainedSequenceRuleSetCount;
  // kbts_u16 ChainedSequenceRuleSetOffsets[ChainedSequenceRuleSetCount];
} kbts__chained_sequence_context_1;

typedef struct kbts__chained_sequence_rule_set
{
  kbts_u16 Count;
  // kbts_u16 Offsets[Count];
} kbts__chained_sequence_rule_set;

typedef struct kbts__chained_sequence_rule
{
  kbts_u16 BacktrackGlyphCount;
  // kbts_u16 BacktrackSequence[BacktrackCount];
  // kbts_u16 InputGlyphCount;
  // kbts_u16 InputSequence[InputGlyphCount - 1];
  // kbts_u16 LookaheadGlyphCount;
  // kbts_u16 LookaheadSequence[LookaheadGlyphCount];
  // kbts_u16 SequenceLookupCount;
  // kbts__sequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} kbts__chained_sequence_rule;

typedef struct kbts__chained_sequence_context_2
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 BacktrackClassDefOffset;
  kbts_u16 InputClassDefOffset;
  kbts_u16 LookaheadClassDefOffset;
  kbts_u16 ChainedClassSequenceRuleSetCount;
  // kbts_u16 ChainedClassSequenceRuleSetOffsets[ChainedClassSequenceRuleSetCount];
} kbts__chained_sequence_context_2;

typedef struct kbts__chained_sequence_context_3
{
  kbts_u16 Format;
  kbts_u16 BacktrackGlyphCount;
  // kbts_u16 BacktrackCoverageOffsets[BacktrackGlyphCount];
  // kbts_u16 InputGlyphCount;
  // kbts_u16 InputCoverageOffsets[InputGlyphCount];
  // kbts_u16 LookaheadGlyphCount;
  // kbts_u16 LookaheadCoverageOffsets[LookaheadGlyphCount];
  // kbts_u16 SequenceLookupCount;
  // kbts__sequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} kbts__chained_sequence_context_3;

typedef struct kbts__device
{
  union
  {
    struct
    {
      kbts_u16 StartSize;
      kbts_u16 EndSize;
    } Device; // If DeltaFormat <= 3

    struct
    {
      kbts_u16 DeltaSetOuterIndex;
      kbts_u16 DeltaSetInnerIndex;
    } VariationIndex; // If DeltaFormat == 0x8000
  } U;

  kbts_u16 DeltaFormat;
  // kbts_u16 DeltaValue[];
} kbts__device;

typedef struct kbts__feature_variations
{
  kbts_u16 Major;
  kbts_u16 Minor;
  kbts_u32 RecordCount;
  // kbts__feature_variation_record Records[RecordCount];
} kbts__feature_variations;

typedef struct kbts__feature_variation_record
{
  kbts_u32 ConditionSetOffset;
  kbts_u32 FeatureTableSubstitutionOffset;
} kbts__feature_variation_record;

typedef struct kbts__condition_set
{
  kbts_u16 Count;
  // kbts_u32 Offsets[Count];
} kbts__condition_set;

typedef struct kbts__fixed16_16
{
  kbts_s32 Value;
} kbts__fixed16_16;

typedef struct kbts__condition_1
{
  kbts_u16 Format;
  kbts_u16 AxisIndex;
  kbts_s16 FilterRangeMinValue;
  kbts_s16 FilterRangeMaxValue;
} kbts__condition_1;

typedef struct kbts__feature_table_substitution
{
  kbts_u16 Major;
  kbts_u16 Minor;
  kbts_u16 Count;
  // kbts__feature_table_substitution_record Records[Count];
} kbts__feature_table_substitution;

typedef struct kbts__feature_table_substitution_record
{
  kbts_u16 FeatureIndex;
  kbts_u32 AlternateFeatureOffset;
} kbts__feature_table_substitution_record;

typedef struct kbts__ttc_header
{
  kbts_u32 Magic; // ttcf
  kbts_u16 Major;
  kbts_u16 Minor;
  kbts_u32 FontCount;
  // kbts_u32 TableDirectoryOffsets[FontCount];

  // If Major == 2:
  // kbts_u32 DsigTag;
  // kbts_u32 DsigLength;
  // kbts_u32 DsigOffset;
} kbts__ttc_header;

typedef struct kbts__table_directory
{
  kbts_u32 Version;
  kbts_u16 TableCount;
  kbts_u16 SearchRange;
  kbts_u16 EntrySelector;
  kbts_u16 RangeShift;
  // kbts__table_record Records[TableCount];
} kbts__table_directory;

typedef struct kbts__table_record
{
  kbts_u32 Tag;
  kbts_u32 Checksum;
  kbts_u32 Offset;
  kbts_u32 Length;
} kbts__table_record;

typedef struct kbts__cmap
{
  kbts_u16 Version;
  kbts_u16 TableCount;
  // kbts__encoding_record Records[TableCount];
} kbts__cmap;

typedef struct kbts__encoding_record
{
  kbts_u16 PlatformId;
  kbts_u16 EncodingId;
  kbts_u32 SubtableOffset;
} kbts__encoding_record;

/* Precedence rules for cmap tables:
   - Tables are mutually exclusive, except for format 14 which completes the others.
   - 8, 10, 12 > 0, 2, 4, 6
   - Formats 4, 12, 13, 14 are used today.
   -   Formats 4 and 12 are basic cmap tables.
   -   Format 13 is for fallback fonts that want to map lots of codepoints to a few fallback glyphs.
   -   Format 14 is for Unicode Variation Sequences.
   - There can be Unicode and Windows tables with the same formats. In that case, we prefer the Windows tables.
*/

typedef struct kbts__cmap_0
{
  kbts_u16 Format;
  kbts_u16 Length;
  kbts_u16 Language;
  kbts_u8 GlyphIdArray[256];
} kbts__cmap_0;

typedef struct kbts__cmap_2
{
  kbts_u16 Format;
  kbts_u16 Length;
  kbts_u16 Language;
  kbts_u16 SubHeaderKeys[256];
  // kbts__sub_header SubHeaders[];
  // kbts_u16 GlyphIdArray[];
} kbts__cmap_2;

typedef struct kbts__sub_header
{
  kbts_u16 FirstCode;
  kbts_u16 EntryCount;
  kbts_s16 IdDelta;
  kbts_u16 IdRangeOffset;
} kbts__sub_header;

typedef struct kbts__cmap_4
{
  kbts_u16 Format;
  kbts_u16 Length;
  kbts_u16 Language;
  kbts_u16 SegmentCountTimesTwo;
  kbts_u16 SearchRange;
  kbts_u16 EntrySelector;
  kbts_u16 RangeShift;
  // kbts_u16 EndCode[SegmentCount];
  // kbts_u16 Reserved;
  // kbts_u16 StartCode[SegmentCount];
  // kbts_s16 IdDelta[SegmentCount];
  // kbts_u16 IdRangeOffsets[SegmentCount];
  // kbts_u16 GlyphIdArray[];
} kbts__cmap_4;

typedef struct kbts__cmap_6
{
  kbts_u16 Format;
  kbts_u16 Length;
  kbts_u16 Language;
  kbts_u16 FirstCode;
  kbts_u16 EntryCount;
  // kbts_u16 GlyphIdArray[EntryCount];
} kbts__cmap_6;

typedef struct kbts__cmap_12_13
{
  kbts_u16 Format;
  kbts_u16 Reserved;
  kbts_u32 Length;
  kbts_u32 Language;
  kbts_u32 GroupCount;
  // kbts__sequential_map_group Groups[GroupCount];
} kbts__cmap_12_13;

typedef struct kbts__sequential_map_group
{
  kbts_u32 StartCharacterCode;
  kbts_u32 EndCharacterCode;
  kbts_u32 StartGlyphId;
} kbts__sequential_map_group;

struct kbts__cmap_14
{
  kbts_u16 Format;
  kbts_u32 Length;
  kbts_u32 SelectorCount;
  // kbts__variation_selector Selectors[SelectorCount];
};

typedef struct kbts__variation_selector
{
  kbts_u8 Selector[3];
  kbts_u32 DefaultUvsOffset;
  kbts_u32 NonDefaultUvsOffset;
} kbts__variation_selector;

typedef struct kbts__default_uvs
{
  kbts_u32 RangeCount;
  // kbts__unicode_range Ranges[RangeCount];
} kbts__default_uvs;

typedef struct kbts__unicode_range
{
  kbts_u8 Start[3];
  kbts_u8 Count;
} kbts__unicode_range;

typedef struct kbts__non_default_uvs
{
  kbts_u32 MappingCount;
  // kbts__uvs_mapping Mappings[MappingCount];
} kbts__non_default_uvs;

typedef struct kbts__uvs_mapping
{
  kbts_u8 UnicodeValue[3];
  kbts_u16 GlyphId;
} kbts__uvs_mapping;

struct kbts__gsub_gpos
{
  kbts_u16 Major;
  kbts_u16 Minor;
  kbts_u16 ScriptListOffset;
  kbts_u16 FeatureListOffset;
  kbts_u16 LookupListOffset;
  kbts_u32 FeatureVariationsOffset; // Only present in v1.1. May be 0.
};

typedef struct kbts__single_substitution
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  union
  {
    kbts_s16 DeltaGlyphId; // Format == 1
    kbts_u16 GlyphCount;   // Format == 2
  } DeltaOrCount;
  // If Format == 2:
  // kbts_u16 SubstituteGlyphIds[GlyphCount];
} kbts__single_substitution;

typedef struct kbts__multiple_substitution
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 SequenceCount;
  // kbts_u16 SequenceOffsets[SequenceCount];
} kbts__multiple_substitution;

typedef struct kbts__sequence
{
  kbts_u16 GlyphCount;
  // kbts_u16 SubstituteGlyphIds[GlyphCount];
} kbts__sequence;

typedef struct kbts__alternate_substitution
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 AlternateSetCount;
  // kbts_u16 AlternateSetOffsets[AlternateSetCount];
} kbts__alternate_substitution;

typedef struct kbts__alternate_set
{
  kbts_u16 GlyphCount;
  // kbts_u16 AlternateGlyphIds[GlyphCount];
} kbts__alternate_set;

typedef struct kbts__ligature_substitution
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 LigatureSetCount;
  // kbts_u16 LigatureSetOffsets[LigatureSetCount];
} kbts__ligature_substitution;

typedef struct kbts__ligature_set
{
  kbts_u16 Count;
  // kbts_u16 Offsets[Count];
} kbts__ligature_set;

typedef struct kbts__ligature
{
  kbts_u16 Glyph;
  kbts_u16 ComponentCount;
  // kbts_u16 ComponentGlyphIds[ComponentCount - 1];
} kbts__ligature;

typedef struct kbts__extension
{
  kbts_u16 Format;
  kbts_u16 LookupType;
  kbts_u32 Offset;
} kbts__extension;

typedef struct kbts__reverse_chain_substitution
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 BacktrackGlyphCount;
  // kbts_u16 BacktrackCoverageOffsets[BacktrackGlyphCount];
  // kbts_u16 LookaheadGlyphCount;
  // kbts_u16 LookaheadCoverageOffsets[LookaheadGlyphCount];
  // kbts_u16 GlyphCount;
  // kbts_u16 SubstituteGlyphIds[GlyphCount];
} kbts__reverse_chain_substitution;

typedef struct kbts__mark_glyph_sets
{
  kbts_u16 Format;
  kbts_u16 MarkGlyphSetCount;
  // kbts_u32 CoverageOffsets[MarkGlyphSetCount];
} kbts__mark_glyph_sets;

struct kbts__gdef
{
  kbts_u16 Major;
  kbts_u16 Minor;
  kbts_u16 ClassDefinitionOffset;               // May be 0
  kbts_u16 AttachListOffset;                    // May be 0
  kbts_u16 LigatureCaretListOffset;             // May be 0
  kbts_u16 MarkAttachmentClassDefinitionOffset; // May be 0
  kbts_u16 MarkGlyphSetsDefinitionOffset;       // v1.2 and up; may be 0
  kbts_u32 ItemVariationStoreOffset;            // v1.3 and up; may be 0
};

typedef struct kbts__anchor
{
  kbts_u16 Format;
  kbts_s16 X;
  kbts_s16 Y;
  union
  {
    kbts_u16 AnchorPoint;   // If Format == 2
    kbts_u16 XDeviceOffset; // If Format == 3
  } U;
  kbts_u16 YDeviceOffset; // If Format == 3
} kbts__anchor;

typedef struct kbts__mark_record
{
  kbts_u16 Class;
  kbts_u16 AnchorOffset;
} kbts__mark_record;

typedef struct kbts__mark_array
{
  kbts_u16 Count;
  // kbts__mark_record Records[Count];
} kbts__mark_array;

typedef struct kbts__single_adjustment_1
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 ValueFormat;
  // ValueRecord;
} kbts__single_adjustment_1;

typedef struct kbts__single_adjustment_2
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 ValueFormat;
  kbts_u16 RecordCount;
  // ValueRecord Records[RecordCount];
} kbts__single_adjustment_2;

typedef struct kbts__pair_value_record
{
  kbts_u16 SecondGlyph;
  // ValueRecord Record1;
  // ValueRecord Record2;
} kbts__pair_value_record;

typedef struct kbts__pair_set
{
  kbts_u16 Count;
  // kbts__pair_value_record PairValueRecords[Count];
} kbts__pair_set;

typedef struct kbts__pair_adjustment_1
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 ValueFormat1; // May be 0
  kbts_u16 ValueFormat2; // May be 0
  kbts_u16 SetCount;
  // kbts_u16 SetOffsets[PairSetCount];
} kbts__pair_adjustment_1;

typedef struct kbts__pair_adjustment_2
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 ValueFormat1; // May be 0
  kbts_u16 ValueFormat2; // May be 0
  kbts_u16 ClassDefinition1Offset;
  kbts_u16 ClassDefinition2Offset;
  kbts_u16 Class1Count;
  kbts_u16 Class2Count;
  // ValueRecord ValueRecords[Class1Count][Class2Count][2];
} kbts__pair_adjustment_2;

typedef struct kbts__entry_exit
{
  kbts_u16 EntryAnchorOffset;
  kbts_u16 ExitAnchorOffset;
} kbts__entry_exit;

typedef struct kbts__cursive_attachment
{
  kbts_u16 Format;
  kbts_u16 CoverageOffset;
  kbts_u16 EntryExitCount;
  // kbts__entry_exit Records[EntryExitCount];
} kbts__cursive_attachment;

typedef struct kbts__base_array
{
  kbts_u16 BaseCount;
  // kbts_u16 BaseAnchorOffsets[BaseCount][MarkClassCount]; // May be NULL
} kbts__base_array;

typedef struct kbts__mark_to_base_attachment
{
  kbts_u16 Format;
  kbts_u16 MarkCoverageOffset;
  kbts_u16 BaseCoverageOffset;
  kbts_u16 MarkClassCount;
  kbts_u16 MarkArrayOffset;
  kbts_u16 BaseArrayOffset;
} kbts__mark_to_base_attachment;

typedef struct kbts__ligature_attach
{
  kbts_u16 Count;
  // kbts_u16 LigatureAnchorOffsets[Count][MarkClassCount]; // May be NULL
} kbts__ligature_attach;

typedef struct kbts__ligature_array
{
  kbts_u16 Count;
  // kbts_u16 LigatureAttachOffsets[Count];
} kbts__ligature_array;

typedef struct kbts__mark_to_ligature_attachment
{
  kbts_u16 Format;
  kbts_u16 MarkCoverageOffset;
  kbts_u16 LigatureCoverageOffset;
  kbts_u16 MarkClassCount;
  kbts_u16 MarkArrayOffset;
  kbts_u16 LigatureArrayOffset;
} kbts__mark_to_ligature_attachment;

typedef struct kbts__long_mtx
{
  kbts_u16 Advance;
  kbts_s16 PreviousSideBearing;
} kbts__long_mtx;

struct kbts__head
{
  kbts_u16 Major;
  kbts_u16 Minor;
  kbts_u32 Revision;
  kbts_u32 ChecksumAdjustment;
  kbts_u32 MagicNumber;
  kbts_u16 Flags;
  kbts_u16 UnitsPerEm;
  kbts_s64 CreatedTime;
  kbts_s64 LastModifiedTime;
  kbts_s16 XMin;
  kbts_s16 YMin;
  kbts_s16 XMax;
  kbts_s16 YMax;
  kbts_u16 MacStyle; // OS/2 style takes priority on Windows.
  kbts_u16 LowestRecommendedPpem;
  kbts_s16 DirectionHint; // Deprecated. Should ~always be 2.
  kbts_s16 IndexToLocFormat;
  kbts_s16 GlyphDataFormat; // Only 0 is defined.
};

struct kbts__hea
{
  kbts_u16 Major;
  kbts_u16 Minor;

  // According to Microsoft, these metrics are deprecated.
  // The OS/2 table is the preferred way to get these, now.
  kbts_s16 Ascent;
  kbts_s16 Descent;
  kbts_s16 LineGap;

  kbts_u16 MaxAdvance;
  kbts_s16 MinPreviousSideBearing;
  kbts_s16 MinNextSideBearing;
  kbts_s16 MaxExtent;

  kbts_s16 CaretSlopeRise;
  kbts_s16 CaretSlopeRun;
  kbts_s16 CaretOffset;

  kbts_u16 Reserved[4];

  kbts_s16 MetricDataFormat;
  kbts_u16 MetricCount;
};

typedef struct kbts__os2
{
  kbts_u16 Version;
  kbts_s16 AverageCharacterWidth;
  kbts_u16 WeightClass;
  kbts_u16 WidthClass;
  kbts_u16 Type;
  kbts_s16 SubscriptXSize;
  kbts_s16 SubscriptYSize;
  kbts_s16 SubscriptXOffset;
  kbts_s16 SubscriptYOffset;
  kbts_s16 SuperscriptXSize;
  kbts_s16 SuperscriptYSize;
  kbts_s16 SuperscriptXOffset;
  kbts_s16 SuperscriptYOffset;
  kbts_s16 StrikeoutSize;
  kbts_s16 StrikeoutPosition;
  kbts_s16 FamilyClass;
  kbts_u8 Panose[10]; // 32
  kbts_u32 UnicodeRange[4]; // 42
  kbts_u32 VendorId; // 58
  kbts_u16 Selection; // 62
  kbts_u16 FirstCharacterIndex; // 64
  kbts_u16 LastCharacterIndex; // 66

  // Some version 0 fonts support this, others do not.
  kbts_s16 TypoAscender; // 68
  kbts_s16 TypoDescender; // 70
  kbts_s16 TypoLineGap; // 72
  kbts_u16 WinAscent;
  kbts_u16 WinDescent;

  // If Version >= 1:
  kbts_u32 CodePageRange[2];

  // If Version >= 2:
  kbts_s16 Height;
  kbts_s16 CapHeight;
  kbts_u16 DefaultChar;
  kbts_u16 BreakChar;
  kbts_u16 MaxContext;

  // If Version >= 5:
  kbts_u16 LowerOpticalPointSize;
  kbts_u16 UpperOpticalPointSize;
} kbts__os2;

typedef struct kbts__lang_tag_record
{
  kbts_u16 Length;
  kbts_u16 LangTagOffset;
} kbts__lang_tag_record;

typedef struct kbts__name_record
{
  kbts_u16 PlatformId;
  kbts_u16 EncodingId;
  kbts_u16 LanguageId;
  kbts_u16 NameId;
  kbts_u16 Length;
  kbts_u16 StringOffset;
} kbts__name_record;

typedef struct kbts__name
{
  kbts_u16 Version;
  kbts_u16 Count;
  kbts_u16 StringStorageOffset;
  // kbts__name_record Records[Count];

  // If Version == 1:
  // kbts_u16 LangTagCount;
  // kbts__lang_tag_record LangTags[LangTagCount];
} kbts__name;

enum kbts__variation_axis_flags_enum
{
  KBTS__VARIATION_AXIS_FLAG_NONE = 0,
  KBTS__VARIATION_AXIS_FLAG_HIDDEN = (1 << 0), // Hide from UI
};

typedef struct kbts__variation_axis_record
{
  kbts_u32 Tag;
  kbts__fixed16_16 MinValue;
  kbts__fixed16_16 DefaultValue;
  kbts__fixed16_16 MaxValue;
  kbts_u16 Flags;
  kbts_u16 AxisNameId; // See 'name' table for display names.
} kbts__variation_axis_record;

typedef struct kbts__instance_record
{
  kbts_u16 SubfamilyNameId; // The full string can be looked up in the 'name' table.
  kbts_u16 Flags; // Always 0.
  // kbts__fixed16_16 Coordinates[AxisCount];
  // kbts_u16 PostscriptNameId; // Optional (check InstanceSize). Full string is in 'name'.
} kbts__instance_record;

typedef struct kbts__avar
{
  kbts_u16 Major; // 1
  kbts_u16 Minor; // 0
  kbts_u16 Reserved; // 0
  kbts_u16 AxisCount; // Same as the one in fvar
  // kbts__segment_maps AxisSegmentMaps[AxisCount];
} kbts__avar;

typedef struct kbts__segment_maps
{
  kbts_u16 PositionMapCount;
  // kbts__axis_value_map AxisValueMaps[PositionMapCount];
} kbts__segment_maps;

typedef struct kbts__axis_value_map
{
  kbts_s16 FromCoordinate;
  kbts_s16 ToCoordinate;
} kbts__axis_value_map;

typedef struct kbts__fvar
{
  kbts_u16 Major;
  kbts_u16 Minor;
  kbts_u16 AxesArrayOffset;
  kbts_u16 Reserved; // Always 2.
  kbts_u16 AxisCount;
  kbts_u16 AxisSize; // Must be 20 "for this version" of OpenType.
  kbts_u16 InstanceCount;
  kbts_u16 InstanceSize; // Must be (AxisCount * sizeof(fixed16_16) + 4) or (AxisCount * sizeof(fixed16_16) + 6).
} kbts__fvar;

typedef struct kbts__hvar_vvar_common
{
  kbts_u16 Major; // 1
  kbts_u16 Minor; // 0
  kbts_u32 ItemVariationStoreOffset;
  kbts_u32 AdvanceWidthMappingOffset; // May be 0.
  kbts_u32 LsbMappingOffset; // May be 0.
  kbts_u32 RsbMappingOffset; // May be 0.
} kbts__hvar_vvar_common;

typedef struct kbts__vvar
{
  kbts__hvar_vvar_common Common;
  kbts_u32 OriginMappingOffset; // May be 0.
} kbts__vvar;

typedef struct kbts__mvar
{
  kbts_u16 Major; // 1
  kbts_u16 Minor; // 0
  kbts_u16 Reserved; // 0
  kbts_u16 ValueRecordSize;
  kbts_u16 ValueRecordCount;
  kbts_u16 ItemVariationStoreOffset;
  // kbts__mvar_value_record ValueRecords[ValueRecordCount]
} kbts__mvar;

typedef struct kbts__mvar_value_record
{
  kbts_u32 Tag;
  kbts_u16 DeltaSetOuterIndex;
  kbts_u16 DeltaSetInnerIndex;
} kbts__mvar_value_record;

typedef struct kbts__delta_set_index_map
{
  kbts_u8 Format;
  kbts_u8 EntryFormat;

  // If Format == 0:
  // kbts_u16 MapCount;
  // kbts_u8 MapData[];

  // If Format == 1:
  // kbts_u32 MapCount;
  // kbts_u8 MapData[];
} kbts__delta_set_index_map;

typedef struct kbts__variation_region_list
{
  kbts_u16 AxisCount;
  kbts_u16 RegionCount;

  // variation_region VariationRegions[RegionCount];
  // aka. kbts__region_axis_coordinates RegionAxes[RegionCount][AxisCount];
} kbts__variation_region_list;

typedef struct kbts__region_axis_coordinates
{
  kbts_s16 StartCoord;
  kbts_s16 PeakCoord;
  kbts_s16 EndCoord;
} kbts__region_axis_coordinates;

struct kbts__item_variation_store
{
  kbts_u16 Format;

  // !!! Compiler bug !!!
  // For some reason, #pragma pack does not work on this struct.
  // Use macros to access these members.
  // kbts_u32 VariationRegionListOffset;
  // kbts_u16 ItemVariationDataCount;
  // kbts_u32 ItemVariationDataOffsets[ItemVariationDataCount]; // Each offset can be 0.
};
#define kbts__item_variation_store_VariationRegionListOffset(Store) KBTS__POINTER_OFFSET(kbts_u32, (Store), 2)
#define kbts__item_variation_store_ItemVariationDataCount(Store) KBTS__POINTER_OFFSET(kbts_u16, (Store), 6)
#define kbts__item_variation_store_ItemVariationDataOffsets(Store) KBTS__POINTER_OFFSET(kbts_u32, (Store), 8)

typedef struct kbts__item_variation_data
{
  kbts_u16 ItemCount;
  kbts_u16 WordDeltaCount;
  kbts_u16 RegionIndexCount;
  // kbts_u16 RegionIndexes[RegionIndexCount];

  // If WordDeltaCount & 0x8000:
  // struct
  // {
  //   kbts_s32 Words[WordDeltaCount & 0x7FFF];
  //   kbts_s16 HalfWords[RegionIndexCount - (WordDeltaCount & 0x7FFF)];
  // } DeltaSets[ItemCount];
  //
  // If !(WordDeltaCount & 0x8000):
  // struct
  // {
  //   kbts_s16 Words[WordDeltaCount & 0x7FFF];
  //   kbts_s8 HalfWords[RegionIndexCount - (WordDeltaCount & 0x7FFF)];
  // } DeltaSets[ItemCount];
} kbts__item_variation_data;

struct kbts__maxp
{
  kbts_u16 Major;
  kbts_u16 Minor;

  // If "version 0.5" (Major == 0, Minor == 0x5000):
  kbts_u16 GlyphCount;

  // If Major == 1:
  kbts_u16 MaxPointCount;
  kbts_u16 MaxContourCount;
  kbts_u16 MaxCompositePointCount;
  kbts_u16 MaxCompositeContourCount;
  kbts_u16 MaxZoneCount;
  kbts_u16 MaxTwilightPointCount;
  kbts_u16 StorageAreaCount;
  kbts_u16 FunctionDefinitionCount;
  kbts_u16 InstructionDefinitionCount;
  kbts_u16 MaximumStackDepth;
  kbts_u16 MaximumInstructionSize;
  kbts_u16 MaximumTopLevelComponentCount;
  kbts_u16 MaximumComponentDepth;
};

#pragma pack(pop)

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_TABLES
