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

//
// Context API
// The context can do everything for you. It is pretty convenient!
//

int kbts_SizeOfShapeContext(void);
kbts_shape_context *kbts_PlaceShapeContext2(kbts_allocator_function *Allocator, void *AllocatorData, void *Memory, kbts_shape_context_flags Flags);
kbts_shape_context *kbts_PlaceShapeContext(kbts_allocator_function *Allocator, void *AllocatorData, void *Memory);
kbts_shape_context *kbts_PlaceShapeContextFixedMemory2(void *Memory, int Size, kbts_shape_context_flags Flags);
kbts_shape_context *kbts_PlaceShapeContextFixedMemory(void *Memory, int Size);
kbts_shape_context *kbts_CreateShapeContext2(kbts_allocator_function *Allocator, void *AllocatorData, kbts_shape_context_flags Flags);
kbts_shape_context *kbts_CreateShapeContext(kbts_allocator_function *Allocator, void *AllocatorData);
void kbts_DestroyShapeContext(kbts_shape_context *Context);
kbts_font *kbts_ShapePushFontFromFile2(kbts_shape_context *Context, const char *FileName, int FontIndex, kbts_variation *Variations, int VariationCount, kbts_u32 *ContextFontHandle);
kbts_font *kbts_ShapePushFontFromFile(kbts_shape_context *Context, const char *FileName, int FontIndex);
kbts_font *kbts_ShapePushFontFromMemory2(kbts_shape_context *Context, void *Memory, int Size, int FontIndex, kbts_variation *Variations, int VariationCount, kbts_u32 *ContextFontHandle);
kbts_font *kbts_ShapePushFontFromMemory(kbts_shape_context *Context, void *Memory, int Size, int FontIndex);
kbts_font *kbts_ShapePushFont2(kbts_shape_context *Context, kbts_font *Font, kbts_variation *Variations, int VariationCount, kbts_u32 *ContextFontHandle);
kbts_font *kbts_ShapePushFont(kbts_shape_context *Context, kbts_font *Font);
kbts_font *kbts_ShapePopFont(kbts_shape_context *Context);
void kbts_ShapeBegin(kbts_shape_context *Context, kbts_direction ParagraphDirection, kbts_language Language);
void kbts_ShapeEnd(kbts_shape_context *Context);
int kbts_ShapeRun(kbts_shape_context *Context, kbts_run *Run);
int kbts_ShapeRun2(kbts_shape_context *Context, kbts_run2 *Run);
void kbts_ShapePushFeature(kbts_shape_context *Context, kbts_u32 FeatureTag, int Value);
int kbts_ShapePopFeature(kbts_shape_context *Context, kbts_u32 FeatureTag);
void kbts_ShapeCodepoint(kbts_shape_context *Context, int Codepoint);
void kbts_ShapeCodepointWithUserId(kbts_shape_context *Context, int Codepoint, int UserId);
void kbts_ShapeUtf32(kbts_shape_context *Context, int *Utf32, int Length);
void kbts_ShapeUtf32WithUserId(kbts_shape_context *Context, int *Utf32, int Length, int UserId, int UserIdIncrement);
void kbts_ShapeUtf8(kbts_shape_context *Context, const char *Utf8, int Length, kbts_user_id_generation_mode UserIdGenerationMode);
void kbts_ShapeUtf8WithUserId(kbts_shape_context *Context, const char *Utf8, int Length, int UserId, kbts_user_id_generation_mode UserIdGenerationMode);
kbts_shape_error kbts_ShapeError(kbts_shape_context *Context);
void kbts_ShapeBeginManualRuns(kbts_shape_context *Context);
void kbts_ShapeNextManualRun(kbts_shape_context *Context, kbts_direction Direction, kbts_script Script);
void kbts_ShapeEndManualRuns(kbts_shape_context *Context);
void kbts_ShapeManualBreak(kbts_shape_context *Context);
kbts_shape_codepoint_iterator kbts_ShapeCurrentCodepointsIterator(kbts_shape_context *Context);
int kbts_ShapeCodepointIteratorIsValid(kbts_shape_codepoint_iterator *It);
int kbts_ShapeCodepointIteratorNext2(kbts_shape_codepoint_iterator *It, kbts_shape_codepoint2 *Codepoint, int *CodepointIndex);
int kbts_ShapeCodepointIteratorNext(kbts_shape_codepoint_iterator *It, kbts_shape_codepoint *Codepoint, int *CodepointIndex);
int kbts_ShapeGetShapeCodepoint2(kbts_shape_context *Context, int CodepointIndex, kbts_shape_codepoint2 *Codepoint);
int kbts_ShapeGetShapeCodepoint(kbts_shape_context *Context, int CodepointIndex, kbts_shape_codepoint *Codepoint);
int kbts_ShapeSetFontVariationVector(kbts_shape_context *Context, kbts_u32 ContextFontHandle, float *VariationVector);
int kbts_ShapeSetFontVariations(kbts_shape_context *Context, kbts_u32 ContextFontHandle, kbts_variation *Variations, int VariationCount);
int kbts_ShapeSetFontVariation(kbts_shape_context *Context, kbts_u32 ContextFontHandle, kbts_u32 Tag, float Value);
int kbts_ShapePushGlobalVariation(kbts_shape_context *Context, kbts_u32 Tag, float Value);
int kbts_ShapePopGlobalVariation(kbts_shape_context *Context, kbts_u32 Tag);


//
// Direct API
//

kbts_shape_error kbts_ShapeDirect2(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage, kbts_direction RunDirection, kbts_s16 *VariationVectorNormalized, kbts_glyph_iterator *Output);
kbts_shape_error kbts_ShapeDirect(kbts_shape_scratchpad *Scratchpad, kbts_glyph_storage *Storage, kbts_direction RunDirection, kbts_glyph_iterator *Output);

// A font holds all data that corresponds to a given font file.
kbts_font kbts_FontFromFile(const char *FileName, int FontIndex, kbts_allocator_function *Allocator, void *AllocatorData, void **FileData, int *FileSize);
int kbts_FontCount(void *FileData, int FileSize);
kbts_font kbts_FontFromMemory(void *FileData, int FileSize, int FontIndex, kbts_allocator_function *Allocator, void *AllocatorData);
void kbts_FreeFont(kbts_font *Font);
int kbts_FontIsValid(kbts_font *Font);
kbts_load_font_error kbts_LoadFont(kbts_font *Font, kbts_load_font_state *State, void *FontData, int FontDataSize, int FontIndex, int *ScratchSize_, int *OutputSize_);
kbts_load_font_error kbts_PlaceBlob(kbts_font *Font, kbts_load_font_state *State, void *ScratchMemory, void *OutputMemory);

// Fetching font information
void kbts_GetFontInfo2(kbts_font *Font, kbts_font_info2 *Info);
void kbts_GetFontInfo(kbts_font *Font, kbts_font_info *Info);
void kbts_GetVariationInfo(kbts_font *Font, int *AxisCount, int *InstanceCount);
void kbts_NormalizeVariationVector(kbts_font *Font, float *VariationVector, kbts_s16 *VariationVectorNormalized);
int kbts_GetVariationAxisInfo(kbts_font *Font, int AxisIndex, kbts_variation_axis_info *Info);
int kbts_GetVariationInstance(kbts_font *Font, int InstanceIndex, kbts_variation_instance_info *Info, float *VariationVector);
float kbts_FontMetric(kbts_font *Font, kbts_u32 Tag, float *VariationVector);
int kbts_WindowsIdsForLanguage(kbts_language Language, kbts_windows_language_id *Ids, int IdCapacity);
int kbts_LookupFontString(kbts_font *Font, kbts_font_info_string_id StringId, kbts_windows_language_id LanguageId, char *String, int StringCapacity);

// A shape_config is a bag of pre-computed data for a specific shaping setup.
void kbts_CompressShapeConfigBufferSizes(kbts_shape_config *Config, int *MaximumOutputSize, int *ScratchSize);
kbts_shape_config *kbts_CompressShapeConfig(kbts_shape_config *Config, void *ScratchMemory, void *OutputMemory, int OutputCapacity, int *OutputSize);
int kbts_SizeOfShapeConfig2(kbts_font *Font, kbts_script Script, kbts_language Language, float *VariationVector);
int kbts_SizeOfShapeConfig(kbts_font *Font, kbts_script Script, kbts_language Language);
kbts_shape_config *kbts_PlaceShapeConfig2(kbts_font *Font, kbts_script Script, kbts_language Language, float *VariationVector, void *Memory, kbts_uid *Uid);
kbts_shape_config *kbts_PlaceShapeConfig(kbts_font *Font, kbts_script Script, kbts_language Language, void *Memory);
kbts_shape_config *kbts_CreateShapeConfig2(kbts_font *Font, kbts_script Script, kbts_language Language, float *VariationVector, kbts_allocator_function *Allocator, void *AllocatorData, kbts_uid *Uid);
kbts_shape_config *kbts_CreateShapeConfig(kbts_font *Font, kbts_script Script, kbts_language Language, kbts_allocator_function *Allocator, void *AllocatorData);
void kbts_ShapeConfigUid(kbts_shape_config *Config, kbts_uid *Uid);
void kbts_DestroyShapeConfig(kbts_shape_config *Config);

// A glyph_storage holds and recycles glyph data.
int kbts_InitializeGlyphStorage(kbts_glyph_storage *Storage, kbts_allocator_function *Allocator, void *AllocatorData);
int kbts_InitializeGlyphStorageFixedMemory(kbts_glyph_storage *Storage, void *Memory, int MemorySize);
kbts_glyph *kbts_PushGlyph(kbts_glyph_storage *Storage, kbts_font *Font, int Codepoint, kbts_glyph_config *Config, int UserId);
void kbts_ClearActiveGlyphs(kbts_glyph_storage *Storage);
void kbts_FreeAllGlyphs(kbts_glyph_storage *Storage);
kbts_glyph kbts_CodepointToGlyph(kbts_font *Font, int Codepoint, kbts_glyph_config *Config, int UserId);
int kbts_CodepointToGlyphId(kbts_font *Font, int Codepoint);
kbts_glyph_iterator kbts_ActiveGlyphIterator(kbts_glyph_storage *Storage);

// A glyph_config specifies glyph-specific shaping parameters.
// A single glyph_config can be shared by multiple glyphs.
int kbts_SizeOfGlyphConfig(kbts_shape_config *ShapeConfig, kbts_feature_override *Overrides, int OverrideCount);
kbts_glyph_config *kbts_PlaceGlyphConfig(kbts_shape_config *ShapeConfig, kbts_feature_override *Overrides, int OverrideCount, void *Memory);
kbts_glyph_config *kbts_CreateGlyphConfig(kbts_shape_config *ShapeConfig, kbts_feature_override *Overrides, int OverrideCount, kbts_allocator_function *Allocator, void *AllocatorData);
void kbts_DestroyGlyphConfig(kbts_glyph_config *Config);

// A shape_scratchpad holds all transient runtime shaping data.
// While the shape_config is immutable and can be trivially shared among threads, a
// shape_scratchpad is mutable and needs to be per-thread.
kbts_un kbts_SizeOfShapeScratchpad(kbts_shape_config *Config);
kbts_shape_scratchpad *kbts_PlaceShapeScratchpad(kbts_shape_config *Config, void *Memory, kbts_allocator_function *Allocator, void *AllocatorData);
kbts_shape_scratchpad *kbts_PlaceShapeScratchpadFixedMemory(kbts_shape_config *Config, void *Memory, int Size);
kbts_shape_scratchpad *kbts_CreateShapeScratchpad(kbts_shape_config *Config, kbts_allocator_function *Allocator, void *AllocatorData);
void kbts_DestroyShapeScratchpad(kbts_shape_scratchpad *Scratchpad);

//
// Glyph iterator
//

int kbts_GlyphIteratorNext(kbts_glyph_iterator *It, kbts_glyph **Glyph);
int kbts_GlyphIteratorIsValid(kbts_glyph_iterator *It);

//
// Segmentation
//

// This is a quick guess that stops at the first glyph that has a strong script/direction associated to it.
// It is convenient, but only works if you are sure your input text is mono-script and mono-direction.
void kbts_GuessTextProperties(void *Text, int TextSizeInBytes, kbts_text_format Format, kbts_direction *Direction, kbts_script *Script);
void kbts_GuessTextPropertiesUtf32(const int *Utf32, int Utf32Count, kbts_direction *Direction, kbts_script *Script);
void kbts_GuessTextPropertiesUtf8(const char *Utf8, int Utf8Length, kbts_direction *Direction, kbts_script *Script);

void kbts_BreakBegin(kbts_break_state *State, kbts_direction ParagraphDirection, kbts_japanese_line_break_style JapaneseLineBreakStyle, kbts_break_config_flags ConfigFlags);
void kbts_BreakAddCodepoint(kbts_break_state *State, int Codepoint, int PositionIncrement, int EndOfText);
void kbts_BreakEnd(kbts_break_state *State);
int kbts_Break(kbts_break_state *State, kbts_break *Break);
void kbts_BreakEntireString(kbts_direction Direction, kbts_japanese_line_break_style JapaneseLineBreakStyle, kbts_break_config_flags ConfigFlags, const void *Input, int InputSizeInBytes, kbts_text_format InputFormat, kbts_break *Breaks, int BreakCapacity, int *BreakCount, kbts_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);
void kbts_BreakEntireStringUtf32(kbts_direction Direction, kbts_japanese_line_break_style JapaneseLineBreakStyle, kbts_break_config_flags ConfigFlags, const int *Utf32, int Utf32Count, kbts_break *Breaks, int BreakCapacity, int *BreakCount, kbts_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);
void kbts_BreakEntireStringUtf8(kbts_direction Direction, kbts_japanese_line_break_style JapaneseLineBreakStyle, kbts_break_config_flags ConfigFlags, const char *Utf8, int Utf8Length, kbts_break *Breaks, int BreakCapacity, int *BreakCount, kbts_break_flags *BreakFlags, int BreakFlagCapacity, int *BreakFlagCount);

//
// Other stuff
//

// Quick test for font support of a sequence of codepoints.
void kbts_FontCoverageTestBegin(kbts_font_coverage_test *Test, kbts_font *Font);
void kbts_FontCoverageTestCodepoint(kbts_font_coverage_test *Test, int Codepoint);
int  kbts_FontCoverageTestEnd(kbts_font_coverage_test *Test);


kbts_decode kbts_DecodeUtf8(const char *Utf8, kbts_un Length);
kbts_decode kbts_DecodeUtf16(const kbts_u16 *Utf16, kbts_un Length, kbts_decode_utf16_flags Flags);
kbts_encode_utf8 kbts_EncodeUtf8(int Codepoint);


kbts_direction kbts_ScriptDirection(kbts_script Script);
int kbts_ScriptIsComplex(kbts_script Script);
kbts_script kbts_ScriptTagToScript(kbts_script_tag Tag);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_API