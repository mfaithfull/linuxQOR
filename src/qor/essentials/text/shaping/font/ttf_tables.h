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
  QOR_PP_TS__GLYPH_CLASS_BASE = 1,
  QOR_PP_TS__GLYPH_CLASS_LIGATURE = 2,
  QOR_PP_TS__GLYPH_CLASS_MARK = 3,
  QOR_PP_TS__GLYPH_CLASS_COMPONENT = 4,
};

enum
{
  QOR_PP_TS__LOOKUP_FLAG_RIGHT_TO_LEFT = 1 << 0,
  QOR_PP_TS__LOOKUP_FLAG_IGNORE_BASE_GLYPHS = 1 << 1,
  QOR_PP_TS__LOOKUP_FLAG_IGNORE_LIGATURES = 1 << 2,
  QOR_PP_TS__LOOKUP_FLAG_IGNORE_MARKS = 1 << 3,
  QOR_PP_TS__LOOKUP_FLAG_USE_MARK_FILTERING_SET = 1 << 4,

  QOR_PP_TS__LOOKUP_FLAG_MARK_ATTACHMENT_CLASS_FILTER = 0xFF00,
};

enum
{
  QOR_PP_TS__OS2_WIDTH_ULTRA_CONDENSED = 1,
  QOR_PP_TS__OS2_WIDTH_EXTRA_CONDENSED = 2,
  QOR_PP_TS__OS2_WIDTH_CONDENSED = 3,
  QOR_PP_TS__OS2_WIDTH_SEMI_CONDENSED = 4,
  QOR_PP_TS__OS2_WIDTH_MEDIUM = 5,
  QOR_PP_TS__OS2_WIDTH_SEMI_EXPANDED = 6,
  QOR_PP_TS__OS2_WIDTH_EXPANDED = 7,
  QOR_PP_TS__OS2_WIDTH_EXTRA_EXPANDED = 8,
  QOR_PP_TS__OS2_WIDTH_ULTRA_EXPANDED = 9,
};

enum
{
  QOR_PP_TS__VALUE_FORMAT_X_PLACEMENT = 1 << 0,
  QOR_PP_TS__VALUE_FORMAT_Y_PLACEMENT = 1 << 1,
  QOR_PP_TS__VALUE_FORMAT_X_ADVANCE = 1 << 2,
  QOR_PP_TS__VALUE_FORMAT_Y_ADVANCE = 1 << 3,
  QOR_PP_TS__VALUE_FORMAT_X_PLACEMENT_DEVICE = 1 << 4,
  QOR_PP_TS__VALUE_FORMAT_Y_PLACEMENT_DEVICE = 1 << 5,
  QOR_PP_TS__VALUE_FORMAT_X_ADVANCE_DEVICE = 1 << 6,
  QOR_PP_TS__VALUE_FORMAT_Y_ADVANCE_DEVICE = 1 << 7,
};

enum
{
  QOR_PP_TS__OS2_SELECTION_FLAG_NONE,

  QOR_PP_TS__OS2_SELECTION_FLAG_ITALIC = (1 << 0),
  QOR_PP_TS__OS2_SELECTION_FLAG_UNDERSCORE = (1 << 1),
  QOR_PP_TS__OS2_SELECTION_FLAG_NEGATIVE = (1 << 2),
  QOR_PP_TS__OS2_SELECTION_FLAG_OUTLINED = (1 << 3),
  QOR_PP_TS__OS2_SELECTION_FLAG_STRIKEOUT = (1 << 4),
  QOR_PP_TS__OS2_SELECTION_FLAG_BOLD = (1 << 5),
  QOR_PP_TS__OS2_SELECTION_FLAG_REGULAR = (1 << 6),
  QOR_PP_TS__OS2_SELECTION_FLAG_USE_TYPO_METRICS = (1 << 7),
  QOR_PP_TS__OS2_SELECTION_FLAG_WWS = (1 << 8),
  QOR_PP_TS__OS2_SELECTION_FLAG_OBLIQUE = (1 << 9),
};

#pragma pack(push, 1)

typedef struct TSscript_record
{
  uint32_t Tag;
  uint16_t Offset;
} TSscript_record;

typedef struct TSscript_list
{
  uint16_t Count;
  // TSscript_record Records[Count];
} TSscript_list;

typedef struct TSot_script
{
  uint16_t DefaultLangsysOffset;
  uint16_t Count;
  // TSlangsys_record Records[Count];
} TSot_script;

typedef struct TSlangsys_record
{
  uint32_t Tag;
  uint16_t Offset;
} TSlangsys_record;

struct TSlangsys
{
  uint16_t LookupOrderOffset; // reserved
  uint16_t RequiredFeatureIndex;
  uint16_t FeatureIndexCount;
  // uint16_t FeatureIndices[FeatureIndexCount];
};

typedef struct TSfeature_list
{
  uint16_t Count;
  // TSfeature_record Records[Count];
} TSfeature_list;

typedef struct TSfeature_record
{
  uint32_t Tag;
  uint16_t Offset;
} TSfeature_record;

struct TSfeature
{
  uint16_t FeatureParamsOffset;
  uint16_t LookupIndexCount;
  // uint16_t LookupIndices[LookupIndexCount];
};

typedef struct TSlookup_list
{
  uint16_t Count;
  // uint16_t Offsets[Count];
} TSlookup_list;

// Lookups are used both in GSUB and GPOS.
// Type means either GSUB Lookup Type, or GPOS Lookup Type, depending on the table we are parsing.
typedef struct TSlookup
{
  uint16_t Type;
  uint16_t Flag;
  uint16_t SubtableCount;
  // uint16_t SubtableOffsets[SubtableCount];
  // If USE_MARK_FILTERING_SET:
  // uint16_t MarkFilteringSet;
} TSlookup;

typedef struct TScoverage
{
  uint16_t Format;
  uint16_t Count;
  // If Format == 1:
  //   uint16_t GlyphArray[Count];
  // If Format == 2:
  //   TSrange_record Ranges[Count];
} TScoverage;

typedef struct TSrange_record
{
  uint16_t StartGlyphId;
  uint16_t EndGlyphId;
  uint16_t StartCoverageIndex;
} TSrange_record;

typedef struct TSclass_definition_1
{
  uint16_t Format;
  uint16_t StartGlyphId;
  uint16_t GlyphCount;
  // uint16_t ClassValues[GlyphCount];
} TSclass_definition_1;

typedef struct TSclass_definition_2
{
  uint16_t Format;
  uint16_t Count;
  // TSclass_range_record Ranges[Count];
} TSclass_definition_2;

typedef struct TSclass_range_record
{
  uint16_t StartGlyphId;
  uint16_t EndGlyphId;
  uint16_t Class;
} TSclass_range_record;

typedef struct TSsequence_lookup_record
{
  uint16_t SequenceIndex;
  uint16_t LookupListIndex;
} TSsequence_lookup_record;

typedef struct TSsequence_rule
{
  uint16_t GlyphCount;
  uint16_t SequenceLookupCount;
  // uint16_t InputSequence[GlyphCount - 1];
  // TSsequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} TSsequence_rule;

typedef struct TSsequence_rule_set
{
  uint16_t Count;
  // uint16_t Offsets[Count];
} TSsequence_rule_set;

typedef struct TSsequence_context_1
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t SeqRuleSetCount;
  // uint16_t SeqRuleSetOffsets[];
} TSsequence_context_1;

typedef struct TSsequence_context_2
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t ClassDefOffset;
  uint16_t ClassSequenceRuleSetCount;
  // uint16_t ClassSequenceRuleSetOffsets[ClassSequenceRuleSetCount]; May be NULL!
} TSsequence_context_2;

typedef struct TSclass_sequence_rule_set
{
  uint16_t Count;
  // uint16_t ClassSequenceRuleOffsets[Count];
} TSclass_sequence_rule_set;

typedef struct TSclass_sequence_rule
{
  uint16_t GlyphCount;
  uint16_t SequenceLookupCount;
  // uint16_t InputSequence[GlyphCount-1];
  // TSsequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} TSclass_sequence_rule;

typedef struct TSsequence_context_3
{
  uint16_t Format;
  uint16_t GlyphCount;
  uint16_t SequenceLookupCount;
  // uint16_t CoverageOffsets[GlyphCount];
  // TSsequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} TSsequence_context_3;

typedef struct TSchained_sequence_context_1
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t ChainedSequenceRuleSetCount;
  // uint16_t ChainedSequenceRuleSetOffsets[ChainedSequenceRuleSetCount];
} TSchained_sequence_context_1;

typedef struct TSchained_sequence_rule_set
{
  uint16_t Count;
  // uint16_t Offsets[Count];
} TSchained_sequence_rule_set;

typedef struct TSchained_sequence_rule
{
  uint16_t BacktrackGlyphCount;
  // uint16_t BacktrackSequence[BacktrackCount];
  // uint16_t InputGlyphCount;
  // uint16_t InputSequence[InputGlyphCount - 1];
  // uint16_t LookaheadGlyphCount;
  // uint16_t LookaheadSequence[LookaheadGlyphCount];
  // uint16_t SequenceLookupCount;
  // TSsequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} TSchained_sequence_rule;

typedef struct TSchained_sequence_context_2
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t BacktrackClassDefOffset;
  uint16_t InputClassDefOffset;
  uint16_t LookaheadClassDefOffset;
  uint16_t ChainedClassSequenceRuleSetCount;
  // uint16_t ChainedClassSequenceRuleSetOffsets[ChainedClassSequenceRuleSetCount];
} TSchained_sequence_context_2;

typedef struct TSchained_sequence_context_3
{
  uint16_t Format;
  uint16_t BacktrackGlyphCount;
  // uint16_t BacktrackCoverageOffsets[BacktrackGlyphCount];
  // uint16_t InputGlyphCount;
  // uint16_t InputCoverageOffsets[InputGlyphCount];
  // uint16_t LookaheadGlyphCount;
  // uint16_t LookaheadCoverageOffsets[LookaheadGlyphCount];
  // uint16_t SequenceLookupCount;
  // TSsequence_lookup_record SequenceLookupRecords[SequenceLookupCount];
} TSchained_sequence_context_3;

typedef struct TSdevice
{
  union
  {
    struct
    {
      uint16_t StartSize;
      uint16_t EndSize;
    } Device; // If DeltaFormat <= 3

    struct
    {
      uint16_t DeltaSetOuterIndex;
      uint16_t DeltaSetInnerIndex;
    } VariationIndex; // If DeltaFormat == 0x8000
  } U;

  uint16_t DeltaFormat;
  // uint16_t DeltaValue[];
} TSdevice;

typedef struct TSfeature_variations
{
  uint16_t Major;
  uint16_t Minor;
  uint32_t RecordCount;
  // TSfeature_variation_record Records[RecordCount];
} TSfeature_variations;

typedef struct TSfeature_variation_record
{
  uint32_t ConditionSetOffset;
  uint32_t FeatureTableSubstitutionOffset;
} TSfeature_variation_record;

typedef struct TScondition_set
{
  uint16_t Count;
  // uint32_t Offsets[Count];
} TScondition_set;

typedef struct TSfixed16_16
{
  int32_t Value;
} TSfixed16_16;

typedef struct TScondition_1
{
  uint16_t Format;
  uint16_t AxisIndex;
  int16_t FilterRangeMinValue;
  int16_t FilterRangeMaxValue;
} TScondition_1;

typedef struct TSfeature_table_substitution
{
  uint16_t Major;
  uint16_t Minor;
  uint16_t Count;
  // TSfeature_table_substitution_record Records[Count];
} TSfeature_table_substitution;

typedef struct TSfeature_table_substitution_record
{
  uint16_t FeatureIndex;
  uint32_t AlternateFeatureOffset;
} TSfeature_table_substitution_record;

typedef struct TSttc_header
{
  uint32_t Magic; // ttcf
  uint16_t Major;
  uint16_t Minor;
  uint32_t FontCount;
  // uint32_t TableDirectoryOffsets[FontCount];

  // If Major == 2:
  // uint32_t DsigTag;
  // uint32_t DsigLength;
  // uint32_t DsigOffset;
} TSttc_header;

typedef struct TStable_directory
{
  uint32_t Version;
  uint16_t TableCount;
  uint16_t SearchRange;
  uint16_t EntrySelector;
  uint16_t RangeShift;
  // TStable_record Records[TableCount];
} TStable_directory;

typedef struct TStable_record
{
  uint32_t Tag;
  uint32_t Checksum;
  uint32_t Offset;
  uint32_t Length;
} TStable_record;

typedef struct TScmap
{
  uint16_t Version;
  uint16_t TableCount;
  // TSencoding_record Records[TableCount];
} TScmap;

typedef struct TSencoding_record
{
  uint16_t PlatformId;
  uint16_t EncodingId;
  uint32_t SubtableOffset;
} TSencoding_record;

/* Precedence rules for cmap tables:
   - Tables are mutually exclusive, except for format 14 which completes the others.
   - 8, 10, 12 > 0, 2, 4, 6
   - Formats 4, 12, 13, 14 are used today.
   -   Formats 4 and 12 are basic cmap tables.
   -   Format 13 is for fallback fonts that want to map lots of codepoints to a few fallback glyphs.
   -   Format 14 is for Unicode Variation Sequences.
   - There can be Unicode and Windows tables with the same formats. In that case, we prefer the Windows tables.
*/

typedef struct TScmap_0
{
  uint16_t Format;
  uint16_t Length;
  uint16_t Language;
  uint8_t GlyphIdArray[256];
} TScmap_0;

typedef struct TScmap_2
{
  uint16_t Format;
  uint16_t Length;
  uint16_t Language;
  uint16_t SubHeaderKeys[256];
  // TSsub_header SubHeaders[];
  // uint16_t GlyphIdArray[];
} TScmap_2;

typedef struct TSsub_header
{
  uint16_t FirstCode;
  uint16_t EntryCount;
  int16_t IdDelta;
  uint16_t IdRangeOffset;
} TSsub_header;

typedef struct TScmap_4
{
  uint16_t Format;
  uint16_t Length;
  uint16_t Language;
  uint16_t SegmentCountTimesTwo;
  uint16_t SearchRange;
  uint16_t EntrySelector;
  uint16_t RangeShift;
  // uint16_t EndCode[SegmentCount];
  // uint16_t Reserved;
  // uint16_t StartCode[SegmentCount];
  // int16_t IdDelta[SegmentCount];
  // uint16_t IdRangeOffsets[SegmentCount];
  // uint16_t GlyphIdArray[];
} TScmap_4;

typedef struct TScmap_6
{
  uint16_t Format;
  uint16_t Length;
  uint16_t Language;
  uint16_t FirstCode;
  uint16_t EntryCount;
  // uint16_t GlyphIdArray[EntryCount];
} TScmap_6;

typedef struct TScmap_12_13
{
  uint16_t Format;
  uint16_t Reserved;
  uint32_t Length;
  uint32_t Language;
  uint32_t GroupCount;
  // TSsequential_map_group Groups[GroupCount];
} TScmap_12_13;

typedef struct TSsequential_map_group
{
  uint32_t StartCharacterCode;
  uint32_t EndCharacterCode;
  uint32_t StartGlyphId;
} TSsequential_map_group;

struct TScmap_14
{
  uint16_t Format;
  uint32_t Length;
  uint32_t SelectorCount;
  // TSvariation_selector Selectors[SelectorCount];
};

typedef struct TSvariation_selector
{
  uint8_t Selector[3];
  uint32_t DefaultUvsOffset;
  uint32_t NonDefaultUvsOffset;
} TSvariation_selector;

typedef struct TSdefault_uvs
{
  uint32_t RangeCount;
  // TSunicode_range Ranges[RangeCount];
} TSdefault_uvs;

typedef struct TSunicode_range
{
  uint8_t Start[3];
  uint8_t Count;
} TSunicode_range;

typedef struct TSnon_default_uvs
{
  uint32_t MappingCount;
  // TSuvs_mapping Mappings[MappingCount];
} TSnon_default_uvs;

typedef struct TSuvs_mapping
{
  uint8_t UnicodeValue[3];
  uint16_t GlyphId;
} TSuvs_mapping;

struct TSgsub_gpos
{
  uint16_t Major;
  uint16_t Minor;
  uint16_t ScriptListOffset;
  uint16_t FeatureListOffset;
  uint16_t LookupListOffset;
  uint32_t FeatureVariationsOffset; // Only present in v1.1. May be 0.
};

typedef struct TSsingle_substitution
{
  uint16_t Format;
  uint16_t CoverageOffset;
  union
  {
    int16_t DeltaGlyphId; // Format == 1
    uint16_t GlyphCount;   // Format == 2
  } DeltaOrCount;
  // If Format == 2:
  // uint16_t SubstituteGlyphIds[GlyphCount];
} TSsingle_substitution;

typedef struct TSmultiple_substitution
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t SequenceCount;
  // uint16_t SequenceOffsets[SequenceCount];
} TSmultiple_substitution;

typedef struct TSsequence
{
  uint16_t GlyphCount;
  // uint16_t SubstituteGlyphIds[GlyphCount];
} TSsequence;

typedef struct TSalternate_substitution
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t AlternateSetCount;
  // uint16_t AlternateSetOffsets[AlternateSetCount];
} TSalternate_substitution;

typedef struct TSalternate_set
{
  uint16_t GlyphCount;
  // uint16_t AlternateGlyphIds[GlyphCount];
} TSalternate_set;

typedef struct TSligature_substitution
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t LigatureSetCount;
  // uint16_t LigatureSetOffsets[LigatureSetCount];
} TSligature_substitution;

typedef struct TSligature_set
{
  uint16_t Count;
  // uint16_t Offsets[Count];
} TSligature_set;

typedef struct TSligature
{
  uint16_t Glyph;
  uint16_t ComponentCount;
  // uint16_t ComponentGlyphIds[ComponentCount - 1];
} TSligature;

typedef struct TSextension
{
  uint16_t Format;
  uint16_t LookupType;
  uint32_t Offset;
} TSextension;

typedef struct TSreverse_chain_substitution
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t BacktrackGlyphCount;
  // uint16_t BacktrackCoverageOffsets[BacktrackGlyphCount];
  // uint16_t LookaheadGlyphCount;
  // uint16_t LookaheadCoverageOffsets[LookaheadGlyphCount];
  // uint16_t GlyphCount;
  // uint16_t SubstituteGlyphIds[GlyphCount];
} TSreverse_chain_substitution;

typedef struct TSmark_glyph_sets
{
  uint16_t Format;
  uint16_t MarkGlyphSetCount;
  // uint32_t CoverageOffsets[MarkGlyphSetCount];
} TSmark_glyph_sets;

struct TSgdef
{
  uint16_t Major;
  uint16_t Minor;
  uint16_t ClassDefinitionOffset;               // May be 0
  uint16_t AttachListOffset;                    // May be 0
  uint16_t LigatureCaretListOffset;             // May be 0
  uint16_t MarkAttachmentClassDefinitionOffset; // May be 0
  uint16_t MarkGlyphSetsDefinitionOffset;       // v1.2 and up; may be 0
  uint32_t ItemVariationStoreOffset;            // v1.3 and up; may be 0
};

typedef struct TSanchor
{
  uint16_t Format;
  int16_t X;
  int16_t Y;
  union
  {
    uint16_t AnchorPoint;   // If Format == 2
    uint16_t XDeviceOffset; // If Format == 3
  } U;
  uint16_t YDeviceOffset; // If Format == 3
} TSanchor;

typedef struct TSmark_record
{
  uint16_t Class;
  uint16_t AnchorOffset;
} TSmark_record;

typedef struct TSmark_array
{
  uint16_t Count;
  // TSmark_record Records[Count];
} TSmark_array;

typedef struct TSsingle_adjustment_1
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t ValueFormat;
  // ValueRecord;
} TSsingle_adjustment_1;

typedef struct TSsingle_adjustment_2
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t ValueFormat;
  uint16_t RecordCount;
  // ValueRecord Records[RecordCount];
} TSsingle_adjustment_2;

typedef struct TSpair_value_record
{
  uint16_t SecondGlyph;
  // ValueRecord Record1;
  // ValueRecord Record2;
} TSpair_value_record;

typedef struct TSpair_set
{
  uint16_t Count;
  // TSpair_value_record PairValueRecords[Count];
} TSpair_set;

typedef struct TSpair_adjustment_1
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t ValueFormat1; // May be 0
  uint16_t ValueFormat2; // May be 0
  uint16_t SetCount;
  // uint16_t SetOffsets[PairSetCount];
} TSpair_adjustment_1;

typedef struct TSpair_adjustment_2
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t ValueFormat1; // May be 0
  uint16_t ValueFormat2; // May be 0
  uint16_t ClassDefinition1Offset;
  uint16_t ClassDefinition2Offset;
  uint16_t Class1Count;
  uint16_t Class2Count;
  // ValueRecord ValueRecords[Class1Count][Class2Count][2];
} TSpair_adjustment_2;

typedef struct TSentry_exit
{
  uint16_t EntryAnchorOffset;
  uint16_t ExitAnchorOffset;
} TSentry_exit;

typedef struct TScursive_attachment
{
  uint16_t Format;
  uint16_t CoverageOffset;
  uint16_t EntryExitCount;
  // TSentry_exit Records[EntryExitCount];
} TScursive_attachment;

typedef struct TSbase_array
{
  uint16_t BaseCount;
  // uint16_t BaseAnchorOffsets[BaseCount][MarkClassCount]; // May be NULL
} TSbase_array;

typedef struct TSmark_to_base_attachment
{
  uint16_t Format;
  uint16_t MarkCoverageOffset;
  uint16_t BaseCoverageOffset;
  uint16_t MarkClassCount;
  uint16_t MarkArrayOffset;
  uint16_t BaseArrayOffset;
} TSmark_to_base_attachment;

typedef struct TSligature_attach
{
  uint16_t Count;
  // uint16_t LigatureAnchorOffsets[Count][MarkClassCount]; // May be NULL
} TSligature_attach;

typedef struct TSligature_array
{
  uint16_t Count;
  // uint16_t LigatureAttachOffsets[Count];
} TSligature_array;

typedef struct TSmark_to_ligature_attachment
{
  uint16_t Format;
  uint16_t MarkCoverageOffset;
  uint16_t LigatureCoverageOffset;
  uint16_t MarkClassCount;
  uint16_t MarkArrayOffset;
  uint16_t LigatureArrayOffset;
} TSmark_to_ligature_attachment;

typedef struct TSlong_mtx
{
  uint16_t Advance;
  int16_t PreviousSideBearing;
} TSlong_mtx;

struct TShead
{
  uint16_t Major;
  uint16_t Minor;
  uint32_t Revision;
  uint32_t ChecksumAdjustment;
  uint32_t MagicNumber;
  uint16_t Flags;
  uint16_t UnitsPerEm;
  int64_t CreatedTime;
  int64_t LastModifiedTime;
  int16_t XMin;
  int16_t YMin;
  int16_t XMax;
  int16_t YMax;
  uint16_t MacStyle; // OS/2 style takes priority on Windows.
  uint16_t LowestRecommendedPpem;
  int16_t DirectionHint; // Deprecated. Should ~always be 2.
  int16_t IndexToLocFormat;
  int16_t GlyphDataFormat; // Only 0 is defined.
};

struct TShea
{
  uint16_t Major;
  uint16_t Minor;

  // According to Microsoft, these metrics are deprecated.
  // The OS/2 table is the preferred way to get these, now.
  int16_t Ascent;
  int16_t Descent;
  int16_t LineGap;

  uint16_t MaxAdvance;
  int16_t MinPreviousSideBearing;
  int16_t MinNextSideBearing;
  int16_t MaxExtent;

  int16_t CaretSlopeRise;
  int16_t CaretSlopeRun;
  int16_t CaretOffset;

  uint16_t Reserved[4];

  int16_t MetricDataFormat;
  uint16_t MetricCount;
};

typedef struct TSos2
{
  uint16_t Version;
  int16_t AverageCharacterWidth;
  uint16_t WeightClass;
  uint16_t WidthClass;
  uint16_t Type;
  int16_t SubscriptXSize;
  int16_t SubscriptYSize;
  int16_t SubscriptXOffset;
  int16_t SubscriptYOffset;
  int16_t SuperscriptXSize;
  int16_t SuperscriptYSize;
  int16_t SuperscriptXOffset;
  int16_t SuperscriptYOffset;
  int16_t StrikeoutSize;
  int16_t StrikeoutPosition;
  int16_t FamilyClass;
  uint8_t Panose[10]; // 32
  uint32_t UnicodeRange[4]; // 42
  uint32_t VendorId; // 58
  uint16_t Selection; // 62
  uint16_t FirstCharacterIndex; // 64
  uint16_t LastCharacterIndex; // 66

  // Some version 0 fonts support this, others do not.
  int16_t TypoAscender; // 68
  int16_t TypoDescender; // 70
  int16_t TypoLineGap; // 72
  uint16_t WinAscent;
  uint16_t WinDescent;

  // If Version >= 1:
  uint32_t CodePageRange[2];

  // If Version >= 2:
  int16_t Height;
  int16_t CapHeight;
  uint16_t DefaultChar;
  uint16_t BreakChar;
  uint16_t MaxContext;

  // If Version >= 5:
  uint16_t LowerOpticalPointSize;
  uint16_t UpperOpticalPointSize;
} TSos2;

typedef struct TSlang_tag_record
{
  uint16_t Length;
  uint16_t LangTagOffset;
} TSlang_tag_record;

typedef struct TSname_record
{
  uint16_t PlatformId;
  uint16_t EncodingId;
  uint16_t LanguageId;
  uint16_t NameId;
  uint16_t Length;
  uint16_t StringOffset;
} TSname_record;

typedef struct TSname
{
  uint16_t Version;
  uint16_t Count;
  uint16_t StringStorageOffset;
  // TSname_record Records[Count];

  // If Version == 1:
  // uint16_t LangTagCount;
  // TSlang_tag_record LangTags[LangTagCount];
} TSname;

enum TSvariation_axis_flags_enum
{
  QOR_PP_TS__VARIATION_AXIS_FLAG_NONE = 0,
  QOR_PP_TS__VARIATION_AXIS_FLAG_HIDDEN = (1 << 0), // Hide from UI
};

typedef struct TSvariation_axis_record
{
  uint32_t Tag;
  TSfixed16_16 MinValue;
  TSfixed16_16 DefaultValue;
  TSfixed16_16 MaxValue;
  uint16_t Flags;
  uint16_t AxisNameId; // See 'name' table for display names.
} TSvariation_axis_record;

typedef struct TSinstance_record
{
  uint16_t SubfamilyNameId; // The full string can be looked up in the 'name' table.
  uint16_t Flags; // Always 0.
  // TSfixed16_16 Coordinates[AxisCount];
  // uint16_t PostscriptNameId; // Optional (check InstanceSize). Full string is in 'name'.
} TSinstance_record;

typedef struct TSavar
{
  uint16_t Major; // 1
  uint16_t Minor; // 0
  uint16_t Reserved; // 0
  uint16_t AxisCount; // Same as the one in fvar
  // TSsegment_maps AxisSegmentMaps[AxisCount];
} TSavar;

typedef struct TSsegment_maps
{
  uint16_t PositionMapCount;
  // TSaxis_value_map AxisValueMaps[PositionMapCount];
} TSsegment_maps;

typedef struct TSaxis_value_map
{
  int16_t FromCoordinate;
  int16_t ToCoordinate;
} TSaxis_value_map;

typedef struct TSfvar
{
  uint16_t Major;
  uint16_t Minor;
  uint16_t AxesArrayOffset;
  uint16_t Reserved; // Always 2.
  uint16_t AxisCount;
  uint16_t AxisSize; // Must be 20 "for this version" of OpenType.
  uint16_t InstanceCount;
  uint16_t InstanceSize; // Must be (AxisCount * sizeof(fixed16_16) + 4) or (AxisCount * sizeof(fixed16_16) + 6).
} TSfvar;

typedef struct TShvar_vvar_common
{
  uint16_t Major; // 1
  uint16_t Minor; // 0
  uint32_t ItemVariationStoreOffset;
  uint32_t AdvanceWidthMappingOffset; // May be 0.
  uint32_t LsbMappingOffset; // May be 0.
  uint32_t RsbMappingOffset; // May be 0.
} TShvar_vvar_common;

typedef struct TSvvar
{
  TShvar_vvar_common Common;
  uint32_t OriginMappingOffset; // May be 0.
} TSvvar;

typedef struct TSmvar
{
  uint16_t Major; // 1
  uint16_t Minor; // 0
  uint16_t Reserved; // 0
  uint16_t ValueRecordSize;
  uint16_t ValueRecordCount;
  uint16_t ItemVariationStoreOffset;
  // TSmvar_value_record ValueRecords[ValueRecordCount]
} TSmvar;

typedef struct TSmvar_value_record
{
  uint32_t Tag;
  uint16_t DeltaSetOuterIndex;
  uint16_t DeltaSetInnerIndex;
} TSmvar_value_record;

typedef struct TSdelta_set_index_map
{
  uint8_t Format;
  uint8_t EntryFormat;

  // If Format == 0:
  // uint16_t MapCount;
  // uint8_t MapData[];

  // If Format == 1:
  // uint32_t MapCount;
  // uint8_t MapData[];
} TSdelta_set_index_map;

typedef struct TSvariation_region_list
{
  uint16_t AxisCount;
  uint16_t RegionCount;

  // variation_region VariationRegions[RegionCount];
  // aka. TSregion_axis_coordinates RegionAxes[RegionCount][AxisCount];
} TSvariation_region_list;

typedef struct TSregion_axis_coordinates
{
  int16_t StartCoord;
  int16_t PeakCoord;
  int16_t EndCoord;
} TSregion_axis_coordinates;

struct TSitem_variation_store
{
  uint16_t Format;

  // !!! Compiler bug !!!
  // For some reason, #pragma pack does not work on this struct.
  // Use macros to access these members.
  // uint32_t VariationRegionListOffset;
  // uint16_t ItemVariationDataCount;
  // uint32_t ItemVariationDataOffsets[ItemVariationDataCount]; // Each offset can be 0.
};
#define TSitem_variation_store_VariationRegionListOffset(Store) QOR_PP_TS__POINTER_OFFSET(uint32_t, (Store), 2)
#define TSitem_variation_store_ItemVariationDataCount(Store) QOR_PP_TS__POINTER_OFFSET(uint16_t, (Store), 6)
#define TSitem_variation_store_ItemVariationDataOffsets(Store) QOR_PP_TS__POINTER_OFFSET(uint32_t, (Store), 8)

typedef struct TSitem_variation_data
{
  uint16_t ItemCount;
  uint16_t WordDeltaCount;
  uint16_t RegionIndexCount;
  // uint16_t RegionIndexes[RegionIndexCount];

  // If WordDeltaCount & 0x8000:
  // struct
  // {
  //   int32_t Words[WordDeltaCount & 0x7FFF];
  //   int16_t HalfWords[RegionIndexCount - (WordDeltaCount & 0x7FFF)];
  // } DeltaSets[ItemCount];
  //
  // If !(WordDeltaCount & 0x8000):
  // struct
  // {
  //   int16_t Words[WordDeltaCount & 0x7FFF];
  //   int8_t HalfWords[RegionIndexCount - (WordDeltaCount & 0x7FFF)];
  // } DeltaSets[ItemCount];
} TSitem_variation_data;

struct TSmaxp
{
  uint16_t Major;
  uint16_t Minor;

  // If "version 0.5" (Major == 0, Minor == 0x5000):
  uint16_t GlyphCount;

  // If Major == 1:
  uint16_t MaxPointCount;
  uint16_t MaxContourCount;
  uint16_t MaxCompositePointCount;
  uint16_t MaxCompositeContourCount;
  uint16_t MaxZoneCount;
  uint16_t MaxTwilightPointCount;
  uint16_t StorageAreaCount;
  uint16_t FunctionDefinitionCount;
  uint16_t InstructionDefinitionCount;
  uint16_t MaximumStackDepth;
  uint16_t MaximumInstructionSize;
  uint16_t MaximumTopLevelComponentCount;
  uint16_t MaximumComponentDepth;
};

#pragma pack(pop)

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_FONT_TTF_TABLES
