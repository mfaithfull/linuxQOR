// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_context.md

#ifndef QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_CONTEXT
#define QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_CONTEXT

#include "src/configuration/configuration.h"

#include "../definitions.h"

namespace qor{ namespace textshaping{

	class qor_pp_module_interface(QOR_TEXTSHAPING) ShapeContext
	{
	public:

		ShapeContext(TS_allocator_function *Allocator, void *AllocatorData);
		ShapeContext(TS_allocator_function *Allocator, void *AllocatorData, TS_shape_context_flags Flags);

		ShapeContext(const ShapeContext & src) = delete;
		ShapeContext & operator =(const ShapeContext & src) = delete;

		ShapeContext(ShapeContext && src) noexcept;
		ShapeContext & operator =(ShapeContext && src) noexcept;

		~ShapeContext();

		static int SizeOf();

		static ShapeContext Place(TS_allocator_function *Allocator, void *AllocatorData, void *Memory);
		static ShapeContext Place2(TS_allocator_function *Allocator, void *AllocatorData, void *Memory, TS_shape_context_flags Flags);
		static ShapeContext PlaceFixedMemory(void *Memory, int Size);
		static ShapeContext PlaceFixedMemory2(void *Memory, int Size, TS_shape_context_flags Flags);

		uint32_t PushFont(TS_font *Font);
		uint32_t PushFont2(TS_font *Font, TS_variation *Variations, int VariationCount);
		uint32_t PushFontFromFile(const char *FileName, int FontIndex);
		uint32_t PushFontFromFile2(const char *FileName, int FontIndex, TS_variation *Variations, int VariationCount);
		bool PushFontFromMemory(void *Memory, int Size, int FontIndex);
		bool PushFontFromMemory2(void *Memory, int Size, int FontIndex, TS_variation *Variations, int VariationCount);
		void PopFont();

		void Begin(TS_direction ParagraphDirection, TS_language Language);
		void End();
		int Run(TS_run *Run);
		int Run2(TS_run2 *Run);

		void PushFeature(uint32_t FeatureTag, int Value);
		int PopFeature(uint32_t FeatureTag);

		void Codepoint(int Codepoint);
		void CodepointWithUserId(int Codepoint, int UserId);
		void Utf32(int *Utf32, int Length);
		void Utf32WithUserId(int *Utf32, int Length, int UserId, int UserIdIncrement);
		void Utf8(const char *Utf8, int Length, TS_user_id_generation_mode UserIdGenerationMode);
		void Utf8WithUserId(const char *Utf8, int Length, int UserId, TS_user_id_generation_mode UserIdGenerationMode);

		TS_shape_error Error();

		void BeginManualRuns();
		void NextManualRun(TS_direction Direction, TS_script Script);
		void EndManualRuns();
		void ManualBreak();

		TS_shape_codepoint_iterator CurrentCodepointsIterator();

		static int CodepointIteratorIsValid(TS_shape_codepoint_iterator *It);
		static int CodepointIteratorNext(TS_shape_codepoint_iterator *It, TS_shape_codepoint *Codepoint, int *CodepointIndex);
		static int CodepointIteratorNext2(TS_shape_codepoint_iterator *It, TS_shape_codepoint2 *Codepoint, int *CodepointIndex);

		int GetShapeCodepoint(int CodepointIndex, TS_shape_codepoint *Codepoint);
		int GetShapeCodepoint2(int CodepointIndex, TS_shape_codepoint2 *Codepoint);

		int SetFontVariationVector(uint32_t ContextFontHandle, float *VariationVector);
		int SetFontVariations(uint32_t ContextFontHandle, TS_variation *Variations, int VariationCount);
		int SetFontVariation(uint32_t ContextFontHandle, uint32_t Tag, float Value);
		int PushGlobalVariation(uint32_t Tag, float Value);
		int PopGlobalVariation(uint32_t Tag);

		TS_shape_context *Context() const;

	private:

		explicit ShapeContext(TS_shape_context *Context);

		TS_shape_context *m_context;
	};

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_CONTEXT