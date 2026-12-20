// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/api.md

/*  kb_text_shape - v2.34a - text segmentation and shaping
	 by Jimmy Lefevre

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

#ifndef QOR_PP_H_TEXT_SHAPING_API
#define QOR_PP_H_TEXT_SHAPING_API

namespace qor{ namespace textshaping{

	// Context API
	// The context can do everything for you. It is pretty convenient!

	int TS_SizeOfShapeContext(void);
	TS_shape_context *TS_PlaceShapeContext2(TS_allocator_function *Allocator, void *AllocatorData, void *Memory, TS_shape_context_flags Flags);
	TS_shape_context *TS_PlaceShapeContext(TS_allocator_function *Allocator, void *AllocatorData, void *Memory);
	TS_shape_context *TS_PlaceShapeContextFixedMemory2(void *Memory, int Size, TS_shape_context_flags Flags);
	TS_shape_context *TS_PlaceShapeContextFixedMemory(void *Memory, int Size);
	TS_shape_context *TS_CreateShapeContext2(TS_allocator_function *Allocator, void *AllocatorData, TS_shape_context_flags Flags);
	TS_shape_context *TS_CreateShapeContext(TS_allocator_function *Allocator, void *AllocatorData);
	void TS_DestroyShapeContext(TS_shape_context *Context);
	TS_font *TS_ShapePushFontFromFile2(TS_shape_context *Context, const char *FileName, int FontIndex, TS_variation *Variations, int VariationCount, uint32_t *ContextFontHandle);
	TS_font *TS_ShapePushFontFromFile(TS_shape_context *Context, const char *FileName, int FontIndex);
	TS_font *TS_ShapePushFontFromMemory2(TS_shape_context *Context, void *Memory, int Size, int FontIndex, TS_variation *Variations, int VariationCount, uint32_t *ContextFontHandle);
	TS_font *TS_ShapePushFontFromMemory(TS_shape_context *Context, void *Memory, int Size, int FontIndex);
	TS_font *TS_ShapePushFont2(TS_shape_context *Context, TS_font *Font, TS_variation *Variations, int VariationCount, uint32_t *ContextFontHandle);
	TS_font *TS_ShapePushFont(TS_shape_context *Context, TS_font *Font);
	TS_font *TS_ShapePopFont(TS_shape_context *Context);
	void TS_ShapeBegin(TS_shape_context *Context, TS_direction ParagraphDirection, TS_language Language);
	void TS_ShapeEnd(TS_shape_context *Context);
	int TS_ShapeRun(TS_shape_context *Context, TS_run *Run);
	int TS_ShapeRun2(TS_shape_context *Context, TS_run2 *Run);
	void TS_ShapePushFeature(TS_shape_context *Context, uint32_t FeatureTag, int Value);
	int TS_ShapePopFeature(TS_shape_context *Context, uint32_t FeatureTag);
	void TS_ShapeCodepoint(TS_shape_context *Context, int Codepoint);
	void TS_ShapeCodepointWithUserId(TS_shape_context *Context, int Codepoint, int UserId);
	void TS_ShapeUtf32(TS_shape_context *Context, int *Utf32, int Length);
	void TS_ShapeUtf32WithUserId(TS_shape_context *Context, int *Utf32, int Length, int UserId, int UserIdIncrement);
	void TS_ShapeUtf8(TS_shape_context *Context, const char *Utf8, int Length, TS_user_id_generation_mode UserIdGenerationMode);
	void TS_ShapeUtf8WithUserId(TS_shape_context *Context, const char *Utf8, int Length, int UserId, TS_user_id_generation_mode UserIdGenerationMode);
	TS_shape_error TS_ShapeError(TS_shape_context *Context);
	void TS_ShapeBeginManualRuns(TS_shape_context *Context);
	void TS_ShapeNextManualRun(TS_shape_context *Context, TS_direction Direction, TS_script Script);
	void TS_ShapeEndManualRuns(TS_shape_context *Context);
	void TS_ShapeManualBreak(TS_shape_context *Context);
	TS_shape_codepoint_iterator TS_ShapeCurrentCodepointsIterator(TS_shape_context *Context);
	int TS_ShapeCodepointIteratorIsValid(TS_shape_codepoint_iterator *It);
	int TS_ShapeCodepointIteratorNext2(TS_shape_codepoint_iterator *It, TS_shape_codepoint2 *Codepoint, int *CodepointIndex);
	int TS_ShapeCodepointIteratorNext(TS_shape_codepoint_iterator *It, TS_shape_codepoint *Codepoint, int *CodepointIndex);
	int TS_ShapeGetShapeCodepoint2(TS_shape_context *Context, int CodepointIndex, TS_shape_codepoint2 *Codepoint);
	int TS_ShapeGetShapeCodepoint(TS_shape_context *Context, int CodepointIndex, TS_shape_codepoint *Codepoint);
	int TS_ShapeSetFontVariationVector(TS_shape_context *Context, uint32_t ContextFontHandle, float *VariationVector);
	int TS_ShapeSetFontVariations(TS_shape_context *Context, uint32_t ContextFontHandle, TS_variation *Variations, int VariationCount);
	int TS_ShapeSetFontVariation(TS_shape_context *Context, uint32_t ContextFontHandle, uint32_t Tag, float Value);
	int TS_ShapePushGlobalVariation(TS_shape_context *Context, uint32_t Tag, float Value);
	int TS_ShapePopGlobalVariation(TS_shape_context *Context, uint32_t Tag);

	// Direct API

	TS_shape_error TS_ShapeDirect2(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage, TS_direction RunDirection, int16_t *VariationVectorNormalized, TS_glyph_iterator *Output);
	TS_shape_error TS_ShapeDirect(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage, TS_direction RunDirection, TS_glyph_iterator *Output);

	// A font holds all data that corresponds to a given font file.
	TS_font TS_FontFromFile(const char *FileName, int FontIndex, TS_allocator_function *Allocator, void *AllocatorData, void **FileData, int *FileSize);
	int TS_FontCount(void *FileData, int FileSize);
	TS_font TS_FontFromMemory(void *FileData, int FileSize, int FontIndex, TS_allocator_function *Allocator, void *AllocatorData);
	void TS_FreeFont(TS_font *Font);
	int TS_FontIsValid(TS_font *Font);
	TS_load_font_error TS_LoadFont(TS_font *Font, TS_load_font_state *State, void *FontData, int FontDataSize, int FontIndex, int *ScratchSize_, int *OutputSize_);
	TS_load_font_error TS_PlaceBlob(TS_font *Font, TS_load_font_state *State, void *ScratchMemory, void *OutputMemory);

	// Fetching font information
	void TS_GetFontInfo2(TS_font *Font, TS_font_info2 *Info);
	void TS_GetFontInfo(TS_font *Font, TS_font_info *Info);
	void TS_GetVariationInfo(TS_font *Font, int *AxisCount, int *InstanceCount);
	void TS_NormalizeVariationVector(TS_font *Font, float *VariationVector, int16_t *VariationVectorNormalized);
	int TS_GetVariationAxisInfo(TS_font *Font, int AxisIndex, TS_variation_axis_info *Info);
	int TS_GetVariationInstance(TS_font *Font, int InstanceIndex, TS_variation_instance_info *Info, float *VariationVector);
	float TS_FontMetric(TS_font *Font, uint32_t Tag, float *VariationVector);
	int TS_WindowsIdsForLanguage(TS_language Language, TS_windows_language_id *Ids, int IdCapacity);
	int TS_LookupFontString(TS_font *Font, TS_font_info_string_id StringId, TS_windows_language_id LanguageId, char *String, int StringCapacity);

	// A shape_config is a bag of pre-computed data for a specific shaping setup.
	void TS_CompressShapeConfigBufferSizes(TS_shape_config *Config, int *MaximumOutputSize, int *ScratchSize);
	TS_shape_config *TS_CompressShapeConfig(TS_shape_config *Config, void *ScratchMemory, void *OutputMemory, int OutputCapacity, int *OutputSize);
	int TS_SizeOfShapeConfig2(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector);
	int TS_SizeOfShapeConfig(TS_font *Font, TS_script Script, TS_language Language);
	TS_shape_config *TS_PlaceShapeConfig2(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, void *Memory, TS_uid *Uid);
	TS_shape_config *TS_PlaceShapeConfig(TS_font *Font, TS_script Script, TS_language Language, void *Memory);
	TS_shape_config *TS_CreateShapeConfig2(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, TS_allocator_function *Allocator, void *AllocatorData, TS_uid *Uid);
	TS_shape_config *TS_CreateShapeConfig(TS_font *Font, TS_script Script, TS_language Language, TS_allocator_function *Allocator, void *AllocatorData);
	void TS_ShapeConfigUid(TS_shape_config *Config, TS_uid *Uid);
	void TS_DestroyShapeConfig(TS_shape_config *Config);

	// A glyph_storage holds and recycles glyph data.
	int TS_InitializeGlyphStorage(TS_glyph_storage *Storage, TS_allocator_function *Allocator, void *AllocatorData);
	int TS_InitializeGlyphStorageFixedMemory(TS_glyph_storage *Storage, void *Memory, int MemorySize);
	TS_glyph *TS_PushGlyph(TS_glyph_storage *Storage, TS_font *Font, int Codepoint, TS_glyph_config *Config, int UserId);
	void TS_ClearActiveGlyphs(TS_glyph_storage *Storage);
	void TS_FreeAllGlyphs(TS_glyph_storage *Storage);
	TS_glyph TS_CodepointToGlyph(TS_font *Font, int Codepoint, TS_glyph_config *Config, int UserId);
	int TS_CodepointToGlyphId(TS_font *Font, int Codepoint);
	TS_glyph_iterator TS_ActiveGlyphIterator(TS_glyph_storage *Storage);

	// A glyph_config specifies glyph-specific shaping parameters.
	// A single glyph_config can be shared by multiple glyphs.
	int TS_SizeOfGlyphConfig(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, int OverrideCount);
	TS_glyph_config *TS_PlaceGlyphConfig(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, int OverrideCount, void *Memory);
	TS_glyph_config *TS_CreateGlyphConfig(TS_shape_config *ShapeConfig, TS_feature_override *Overrides, int OverrideCount, TS_allocator_function *Allocator, void *AllocatorData);
	void TS_DestroyGlyphConfig(TS_glyph_config *Config);

	// A shape_scratchpad holds all transient runtime shaping data.
	// While the shape_config is immutable and can be trivially shared among threads, a
	// shape_scratchpad is mutable and needs to be per-thread.
	size_t TS_SizeOfShapeScratchpad(TS_shape_config *Config);
	TS_shape_scratchpad *TS_PlaceShapeScratchpad(TS_shape_config *Config, void *Memory, TS_allocator_function *Allocator, void *AllocatorData);
	TS_shape_scratchpad *TS_PlaceShapeScratchpadFixedMemory(TS_shape_config *Config, void *Memory, int Size);
	TS_shape_scratchpad *TS_CreateShapeScratchpad(TS_shape_config *Config, TS_allocator_function *Allocator, void *AllocatorData);
	void TS_DestroyShapeScratchpad(TS_shape_scratchpad *Scratchpad);

	// Glyph iterator

	int TS_GlyphIteratorNext(TS_glyph_iterator *It, TS_glyph **Glyph);
	int TS_GlyphIteratorIsValid(TS_glyph_iterator *It);

	// Segmentation

	// This is a quick guess that stops at the first glyph that has a strong script/direction associated to it.
	// It is convenient, but only works if you are sure your input text is mono-script and mono-direction.
	void TS_GuessTextProperties(void *Text, int TextSizeInBytes, TS_text_format Format, TS_direction *Direction, TS_script *Script);
	void TS_GuessTextPropertiesUtf32(const int *Utf32, int Utf32Count, TS_direction *Direction, TS_script *Script);
	void TS_GuessTextPropertiesUtf8(const char *Utf8, int Utf8Length, TS_direction *Direction, TS_script *Script);

	void TS_BreakBegin(TS_break_state *State, TS_direction ParagraphDirection, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags);
	void TS_BreakAddCodepoint(TS_break_state *State, int Codepoint, int PositionIncrement, int EndOfText);
	void TS_BreakEnd(TS_break_state *State);
	int TS_Break(TS_break_state *State, TS_break *Break);
	void TS_BreakEntireString(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const void *Input, int InputSizeInBytes, TS_text_format InputFormat, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);
	void TS_BreakEntireStringUtf32(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const int *Utf32, int Utf32Count, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);
	void TS_BreakEntireStringUtf8(TS_direction Direction, TS_japanese_line_break_style JapaneseLineBreakStyle, TS_break_config_flags ConfigFlags, const char *Utf8, int Utf8Length, TS_break *Breaks, int BreakCapacity, int *BreakCount, TS_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);

	// Other stuff

	// Quick test for font support of a sequence of codepoints.
	void TS_FontCoverageTestBegin(TS_font_coverage_test *Test, TS_font *Font);
	void TS_FontCoverageTestCodepoint(TS_font_coverage_test *Test, int Codepoint);
	int  TS_FontCoverageTestEnd(TS_font_coverage_test *Test);


	TS_decode TS_DecodeUtf8(const char *Utf8, size_t Length);
	TS_decode TS_DecodeUtf16(const uint16_t *Utf16, size_t Length, TS_decode_utf16_flags Flags);
	TS_encode_utf8 TS_EncodeUtf8(int Codepoint);


	TS_direction TS_ScriptDirection(TS_script Script);
	int TS_ScriptIsComplex(TS_script Script);
	TS_script TS_ScriptTagToScript(TS_script_tag Tag);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_API