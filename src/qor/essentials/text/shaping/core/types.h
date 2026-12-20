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

namespace qor{ namespace textshaping{

	struct TSenabled_lookup
	{
		uint16_t SequentialLookupIndex;
		uint16_t Value;
	};

	struct TS_glyph_config
	{
		TS_allocator_function *Allocator;
		void *AllocatorData;

		uint32_t *EnabledLookupBits;
		uint32_t *DisabledLookupBits;

		TS_glyph_flags EnabledFilterFlags;
		TS_glyph_flags DisabledFilterFlags;

		TSenabled_lookup *NonBinaryEnabledLookups;
		uint32_t NonBinaryEnabledLookupCount;
	};

	struct TSarena_block
	{
		TS_arena_block_header Header;
		void *BaseAllocation; // For freeing

		size_t Size;
		size_t Used;

		// char Memory[Size]; // if Memory is NULL
	};

	struct TSarena_lifetime
	{
		TS_arena *Arena;
		TS_arena_block_header *BlockHeader;
		size_t Used;
	};

	struct TSglyph_list
	{
		TS_glyph *SentinelPrev;
		TS_glyph *SentinelNext;
		TS_glyph *OneBeforeFirst;
		TS_glyph *OnePastLast;
	};

	struct TSbaked_feature
	{
		uint16_t *Indices;
		uint32_t Count;
		uint32_t FeatureTag;
		uint32_t FeatureId;
		uint32_t SkipFlags;
		uint32_t GlyphFilter;
	};

	struct TSbucketed_glyph
	{
		TS_glyph *Glyph;
		uint32_t SortKey;
		uint16_t FeatureValue;
	};

	typedef uint32_t TSindic_script;

	enum TSindic_script_enum
	{
		QOR_PP_TS__INDIC_SCRIPT_NONE,
		QOR_PP_TS__INDIC_SCRIPT_BENGALI,
		QOR_PP_TS__INDIC_SCRIPT_DEVANAGARI,
		QOR_PP_TS__INDIC_SCRIPT_GUJARATI,
		QOR_PP_TS__INDIC_SCRIPT_GURMUKHI,
		QOR_PP_TS__INDIC_SCRIPT_KANNADA,
		QOR_PP_TS__INDIC_SCRIPT_MALAYALAM,
		QOR_PP_TS__INDIC_SCRIPT_ODIA,
		QOR_PP_TS__INDIC_SCRIPT_TAMIL,
		QOR_PP_TS__INDIC_SCRIPT_TELUGU,

		QOR_PP_TS__INDIC_SCRIPT_COUNT,
	};

#define QOR_PP_TS__INDIC_SCRIPT_PROPERTY_WORD(ViramaCodepoint, BlwfPostOnly, RephPosition, RephEncoding, RightSideMatraPosition, AboveBaseMatraPosition, BelowBaseMatraPosition) (((uint64_t)ViramaCodepoint) | ((uint64_t)BlwfPostOnly << 21) | ((uint64_t)RephPosition << 22) | ((uint64_t)RephEncoding << 25) | ((uint64_t)RightSideMatraPosition << 29) | ((uint64_t)AboveBaseMatraPosition << 33) | ((uint64_t)BelowBaseMatraPosition << 37))
	extern uint64_t TSIndicScriptProperties[QOR_PP_TS__INDIC_SCRIPT_COUNT];
	extern uint8_t TSCmapFormatPrecedence[14];

	void TS_FontCoverageTestBegin(TS_font_coverage_test *Test, TS_font *Font);
	TSindic_script TSIndicScriptFromScript(TS_script Script);
	uint32_t TSIndicScriptProperties_ViramaCodepoint(uint64_t Properties);
	bool TSIndicScriptProperties_BlwfPostOnly(uint64_t Properties);
	TSreph_position TSIndicScriptProperties_RephPosition(uint64_t Properties);
	TSreph_encoding TSIndicScriptProperties_RephEncoding(uint64_t Properties);
	TSsyllabic_position TSIndicScriptProperties_RightSideMatraPosition(uint64_t Properties);
	TSsyllabic_position TSIndicScriptProperties_AboveBaseMatraPosition(uint64_t Properties);
	TSsyllabic_position TSIndicScriptProperties_BelowBaseMatraPosition(uint64_t Properties);

	struct TSbucketed_glyph_block_header
	{
		struct TSbucketed_glyph_block_header *Prev;
		struct TSbucketed_glyph_block_header *Next;
	};

	struct TSbucketed_glyph_block
	{
		TSbucketed_glyph_block_header Header;
		bool StartOfAllocation;
		uint32_t Count;
		TSbucketed_glyph Glyphs[QOR_PP_TS__BUCKETED_GLYPHS_PER_BLOCK];
	};

#define QOR_PP_TS__MAX_VARIATION_AXIS_COUNT 32
#define QOR_PP_TS_MAX_SIMULTANEOUS_FEATURES 256
#define QOR_PP_TS_MAX_OUTPUT_GLYPHS_PER_INPUT_GLYPH 256

	typedef struct TSitem_variation_store TSitem_variation_store;

	struct TS_shape_scratchpad
	{
		TS_allocator_function *Allocator;
		void *AllocatorData;
		bool SelfAllocated;

		void *ScratchMemory;

		TS_shape_config *Config;

		uint32_t ApproximateInputGlyphCount;
		uint32_t ApproximateOutputGlyphCount;

		uint32_t *GlyphLookupSubtableMatrix;
		uint32_t *LookupSubtableIndexOffsets;
		uint32_t GlyphIdCount;
		uint32_t LookupSubtableCount;
		uint32_t GposLookupIndexOffset;
		uint32_t SequentialLookupCount;

		int16_t *VariationVectorNormalized;

		TSitem_variation_store *GdefItemVariationStore;

		TSbucketed_glyph_block_header *LookupGlyphBuckets;
		TSbucketed_glyph_block_header FreeBucketedBlockSentinel;

		TSfeature_set LookupFeatures;

		TSglyph_list Cluster;
		bool RealCluster;
		bool ClusterAtStartOfWord;

		TS_glyph *LookupOnePastLastGlyph;
		uint32_t LookupOnePastLastGlyphIndex;

		uint32_t NextGlyphUid;

		uint32_t Ip;
		TSop_kind OpKind;

		TS_direction RunDirection;

		uint32_t SequentialLookupIndexIndex;
		uint32_t FeatureStagesRead;

		TS_shape_error Error;
	};

#define QOR_PP_TS__INPUT_CODEPOINT_FIRST_BLOCK_MSB 6
#define QOR_PP_TS__INPUT_CODEPOINT_ONE_PAST_LAST_BLOCK_MSB 27

	typedef uint32_t TScontext_font_flags;

	enum TScontext_font_flags_enum
	{
		QOR_PP_TS__CONTEXT_FONT_FLAG_NONE = 0,
		QOR_PP_TS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY = 1,
	};

	struct TSinterned_context_font_info
	{
		TS_font *Font;
		float *VariationVector;
		int16_t *VariationVectorNormalized;
		uint32_t Hash;
	};

	struct TScontext_font_info
	{
		TS_font *Font;
		float *VariationVector;

		TSinterned_context_font_info *Interned;
		TScontext_font_flags Flags;
	};

	struct TSexisting_shape_config
	{
		TS_shape_config *Config;
		uint32_t ConfigWriteCursor;
		uint32_t CacheBinIndex;

		uint32_t FontHash;
		uint32_t LastUsedTimestamp;
	};

	typedef uint32_t TScontext_flags;

	enum TScontext_flags_enum
	{
		QOR_PP_TS__CONTEXT_FLAG_NONE,
		QOR_PP_TS__CONTEXT_FLAG_MANUAL_SEGMENTATION = 1,
		QOR_PP_TS__CONTEXT_FLAG_START_OF_MANUAL_RUN = 2,
		QOR_PP_TS__CONTEXT_FLAG_USE_MANUAL_BREAK_INFO = 4,
		QOR_PP_TS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY = 8,
		QOR_PP_TS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY = 0x10,
	};

	struct TScontext_font
	{
		TSarena_lifetime Lifetime;
		TScontext_font_info Info;
		uint16_t Generation;
	};

	struct TSexisting_glyph_config
	{
		TS_glyph_config *GlyphConfig;

		TS_feature_override *FeatureOverrides;
		int FeatureOverrideCount;

		uint32_t ConfigSize;
		uint32_t ConfigWriteCursor;
		uint32_t Hash;
	};

	struct TSexisting_shape_config_block_header
	{
		struct TSexisting_shape_config_block_header *Prev;
		struct TSexisting_shape_config_block_header *Next;
	};

#define QOR_PP_TS__EXISTING_SHAPE_CONFIGS_PER_BLOCK 32
	struct TSexisting_shape_config_block
	{
		TSexisting_shape_config_block_header Header;

		uint32_t OccupiedBits;
		TSexisting_shape_config Items[QOR_PP_TS__EXISTING_SHAPE_CONFIGS_PER_BLOCK];
	};

	struct TShuge_shape_config
	{
		TSexisting_shape_config_block *Block;
		uint32_t IndexWithinBlock;
	};

	struct TSexisting_glyph_config_block_header
	{
		struct TSexisting_glyph_config_block_header *Prev;
		struct TSexisting_glyph_config_block_header *Next;
	};

#define QOR_PP_TS__EXISTING_GLYPH_CONFIGS_PER_BLOCK 32
	struct TSexisting_glyph_config_block
	{
		TSexisting_glyph_config_block_header Header;

		uint32_t OccupiedBits;
		TSexisting_glyph_config Items[QOR_PP_TS__EXISTING_GLYPH_CONFIGS_PER_BLOCK];
	};

	struct TSshape_codepoint
	{
		TSinterned_context_font_info *FontInfo; // Only set when (BreakFlags & QOR_PP_TS_BREAK_FLAG_GRAPHEME) != 0.

		TS_feature_override *FeatureOverrides;
		int FeatureOverrideCount;

		int Codepoint;
		int UserId;

		// @Memory: Pack these into u8s.
		TS_break_flags BreakFlags;
		TS_script Script; // Only set when (BreakFlags & QOR_PP_TS_BREAK_FLAG_SCRIPT) != 0.
		TS_direction Direction; // Only set when (BreakFlags & QOR_PP_TS_BREAK_FLAG_DIRECTION) != 0.
		TS_direction ParagraphDirection; // Only set when (BreakFlags & QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION) != 0.
	};

	struct TScontext_font_block_header
	{
		struct TScontext_font_block_header *Prev;
		struct TScontext_font_block_header *Next;
		bool Visited;
	};

#ifndef QOR_PP_TS_CONTEXT_FONTS_PER_BLOCK
	#define QOR_PP_TS_CONTEXT_FONTS_PER_BLOCK 32
#endif

// Hopefully, this is enough of a safeguard against weird user #defines..?
#define QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK (QOR_PP_TS_CONTEXT_FONTS_PER_BLOCK)

	typedef struct TScontext_font_block
	{
		TScontext_font_block_header Header;

		TScontext_font Fonts[QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK];
	} TScontext_font_block;

	enum {QOR_PP_TS__SHAPE_CONFIG_CACHE_BIN_COUNT = 3};

	extern const uint32_t TSShapeConfigCacheBinSizes[QOR_PP_TS__SHAPE_CONFIG_CACHE_BIN_COUNT + 1];

	typedef struct TSfifo_bin
	{
		char *Base;
		uint32_t WriteCursor;
	} TSfifo_bin;

	enum
	{
		QOR_PP_TS__GLYPH_CONFIG_CACHE_BIN_SIZE = 4096,
		QOR_PP_TS__HUGE_SHAPE_CONFIG_CAPACITY = 6,
	};

	struct TS_shape_context
	{
		TS_arena PermanentArena;
		TS_arena FontArena;
		TS_arena ConfigArena;
		TS_arena ScratchArena;

		TS_allocator_function *SelfAllocator;
		void *SelfAllocatorData;

		TSinterned_context_font_info DummyFontInfo;

		TSshape_codepoint *LastGraphemeBreak;
		uint32_t LastGraphemeBreakIndex;
		uint32_t LastLineBreakIndex;
		uint32_t BreakStartIndex;

		uint32_t FontCount;
		TScontext_font_block_header FontBlockSentinel;

		size_t InputCodepointCount;
		int NextUserId;
		TSshape_codepoint *InputBlocks[QOR_PP_TS__INPUT_CODEPOINT_ONE_PAST_LAST_BLOCK_MSB - QOR_PP_TS__INPUT_CODEPOINT_FIRST_BLOCK_MSB];

		TS_glyph_storage GlyphStorage;

		TS_shape_context_flags PublicFlags; // Flags that can be set by the user at creation time.
		TScontext_flags Flags;
		TS_direction ManualRunDirection;
		TS_script ManualRunScript;

		TS_feature_override *CurrentFeatureOverrides;
		TS_variation *CurrentGlobalVariations;
		uint32_t CurrentFeatureOverrideCount;
		uint32_t CurrentGlobalVariationCount;

		TS_direction ParagraphDirection;
		TS_language Language;

		TSinterned_context_font_info *RunFontInfo;
		TS_script RunScript;
		// This may be different from ParagraphDirection if ParagraphDirection == QOR_PP_TS_DIRECTION_DONT_KNOW.
		TS_direction RunParagraphDirection;
		TS_direction RunDirection;
		TS_shape_codepoint_iterator RunCodepointIterator;
		bool DoneShapingRuns;

		uint32_t FindOrCreateShapeConfigTimestamp;
		uint32_t FindOrCreateGlyphConfigTimestamp;
		TSexisting_shape_config_block_header ExistingShapeConfigBlockSentinel;
		TSexisting_glyph_config_block_header ExistingGlyphConfigBlockSentinel;

		uint32_t HugeShapeConfigCount;
		TShuge_shape_config HugeShapeConfigs[QOR_PP_TS__HUGE_SHAPE_CONFIG_CAPACITY];

		TSfifo_bin ShapeConfigCacheBins[QOR_PP_TS__SHAPE_CONFIG_CACHE_BIN_COUNT];
		TSfifo_bin GlyphConfigCacheBin;

		uint32_t ScratchFeatureOverrideCount;
		TS_feature_override ScratchFeatureOverrides[QOR_PP_TS_MAX_SIMULTANEOUS_FEATURES];

		uint32_t ScratchGlobalVariationCount;
		TS_variation ScratchGlobalVariations[QOR_PP_TS__MAX_VARIATION_AXIS_COUNT];

		TS_break_state BreakState;

		TS_shape_error Error;
	};

	bool TSExistingShapeConfigBlockIsValid(TS_shape_context *Context, TSexisting_shape_config_block *Block);
	bool TSExistingGlyphConfigBlockIsValid(TS_shape_context *Context, TSexisting_glyph_config_block *Block);

	typedef struct TSindic_script_properties
	{
		uint32_t ViramaCodepoint;
		uint8_t BlwfPostOnly;
		TSreph_position RephPosition;
		TSreph_encoding RephEncoding;
		TSsyllabic_position RightSideMatraPosition;
		TSsyllabic_position AboveBaseMatraPosition;
		TSsyllabic_position BelowBaseMatraPosition;
	} TSindic_script_properties;

	typedef struct TSsequential_lookup
	{
		uint32_t GlyphFilter;
		uint32_t SkipFlags;
		uint16_t LookupIndex;
	} TSsequential_lookup;

	typedef uint32_t TS_shape_config_flags;
	enum TSshape_config_flags_enum
	{
		QOR_PP_TS__SHAPE_CONFIG_FLAG_NONE = 0,
		QOR_PP_TS__SHAPE_CONFIG_FLAG_INDIC3
	};

#define QOR_PP_TS__SHAPE_CONFIG_LOG2_WORDS_PER_MATRIX_BLOCK 3
	struct TS_shape_config
	{
		TS_allocator_function *Allocator;
		void *AllocatorData;

		TS_font *Font;
		TS_script Script;
		TSlangsys *Langsys[QOR_PP_TS_SHAPING_TABLE_COUNT];
		TSop_list OpList;

		TS_shaper Shaper;
		TS_shaper_properties *ShaperProperties;

		TS_uid Uid;
		uint32_t SizeNotCountingAlignment;

		TSfeature *Blwf;
		TSfeature *Pref;
		TSfeature *Pstf;
		TSfeature *Locl;
		TSfeature *Rphf;
		TSfeature *Half;
		TSfeature *Vatu;

		uint32_t GlyphCount;
		uint32_t LookupCount;
		uint32_t OffsetToFeatureStageFirstLookupIndices; // u16 [OpList.FeatureStageCount + 1]
		uint32_t OffsetToSequentialLookups; // sequential_lookups[LookupCount]
		uint32_t OffsetToIdSequentialLookupMatrix; // u32[]

		uint32_t BytesPerMatrixBlockIndex; // 1, 2 or 4. 0 means uncompressed.
		uint32_t MatrixBlockEquivalenceClassCount; // Maps a flat block index to a deduped block index.
		uint32_t OffsetToMatrixBlockEquivalenceClassesPacked; // u_BytesPerMatrixBlockIndex[MatrixBlockEquivalenceClassCount]

		// Indic
		TS_glyph Virama;

		TS_glyph DottedCircle;
		TS_glyph Whitespace;

		// Thai
		TS_glyph Nikhahit;
		TS_glyph SaraAa;
	};

	uint16_t *TSshape_config_FeatureStageFirstLookupIndices(TS_shape_config *Config);
	TSsequential_lookup *TSshape_config_SequentialLookups(TS_shape_config *Config);
	uint32_t *TSshape_config_IdSequentialLookupMatrix(TS_shape_config *Config);
	size_t TSReadPackedUnsigned(void *Base, size_t Index, size_t Width);
	size_t TSMatrixWordsPerRow(size_t SequentialLookupCount);
	uint32_t TSBlockMatrixWord(TS_shape_config *Config, void *BlockEquivalenceClassesPacked, uint32_t *Blocks, size_t FlatWordIndex);
	int TSShaperClearsMarkAdvancesInPostGposFixup(uint32_t Shaper);
	uint32_t TSReadU32Unaligned_(uint32_t *Data);
	uint16_t TSReadU16Unaligned_(const uint16_t *Data);
	int16_t TSReadS16Unaligned_(int16_t *Data);
	void TSWriteU32Unaligned_(uint32_t *Dest, uint32_t Value);
	void TSWriteU16Unaligned_(uint16_t *Dest, uint16_t Value);

#ifndef TSReadU16Unaligned
	#define TSReadU16Unaligned(Pointer) TSReadU16Unaligned_(Pointer)
#endif
#ifndef TSReadU32Unaligned
	#define TSReadU32Unaligned(Pointer) TSReadU32Unaligned_(Pointer)
#endif
#ifndef TSReadS16Unaligned
	#define TSReadS16Unaligned(Pointer) TSReadS16Unaligned_(Pointer)
#endif
#ifndef TSWriteU16Unaligned
	#define TSWriteU16Unaligned(Pointer, Value) TSWriteU16Unaligned_(Pointer, Value)
#endif
#ifndef TSOverwriteU16Unaligned
	#define TSOverwriteU16Unaligned(Pointer, Value) TSWriteU16Unaligned_(Pointer, Value)
#endif
#ifndef TSWriteU32Unaligned
	#define TSWriteU32Unaligned(Pointer, Value) TSWriteU32Unaligned_(Pointer, Value)
#endif
#ifndef TSMarkOkToRead
	#define TSMarkOkToRead(Pointer, Size)
#endif

	uint32_t TSReadU32UnalignedEndOfBuffer(void *Data, size_t Left);
	void TSByteSwapArray16Unchecked(uint16_t *Array, size_t Count);
	void TSByteSwapArray32Unchecked(uint32_t *Array, size_t Count);
	uint16_t TSReadU16Be(uint16_t *Pointer);
	uint16_t TSByteSwap16InPlaceUnchecked(uint16_t *X);
	uint32_t TSByteSwap32InPlaceUnchecked(uint32_t *X);
	uint64_t TSContainsFeature(TSfeature_set *Set, TSfeature_id Id);
	void TSAddFeature(TSfeature_set *Set, TSfeature_id Id);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_CORE_TYPES
