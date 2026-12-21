// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_context.md

#include "src/configuration/configuration.h"

#include <stdexcept>

#include "../definitions.h"
#include "../api.h"
#include "../interface/shape_context.h"

namespace qor{ namespace textshaping{

	static const uint32_t _ContextFontHandleNotIssued = 0xFFFF0000u;

	ShapeContext::ShapeContext(TS_allocator_function *Allocator, void *AllocatorData)
	{
		m_context = TS_CreateShapeContext(Allocator, AllocatorData);

		if(!m_context)
		{
			throw std::bad_alloc();
		}
	}

	ShapeContext::ShapeContext(TS_allocator_function *Allocator, void *AllocatorData, TS_shape_context_flags Flags)
	{
		m_context = TS_CreateShapeContext2(Allocator, AllocatorData, Flags);

		if(!m_context)
		{
			throw std::bad_alloc();
		}
	}

	ShapeContext::ShapeContext(TS_shape_context *Context) :
		m_context(Context)
	{
	}

	ShapeContext::ShapeContext(ShapeContext && src) noexcept :
		m_context(src.m_context)
	{
		src.m_context = 0;
	}

	ShapeContext & ShapeContext::operator =(ShapeContext && src) noexcept
	{
		if(this != &src)
		{
			TS_DestroyShapeContext(m_context);
			m_context = src.m_context;
			src.m_context = 0;
		}

		return *this;
	}

	ShapeContext::~ShapeContext()
	{
		TS_DestroyShapeContext(m_context);
	}

	TS_shape_context *ShapeContext::Context() const
	{
		return m_context;
	}

	int ShapeContext::SizeOf()
	{
		return TS_SizeOfShapeContext();
	}

	ShapeContext ShapeContext::Place(TS_allocator_function *Allocator, void *AllocatorData, void *Memory)
	{
		TS_shape_context *Context = TS_PlaceShapeContext(Allocator, AllocatorData, Memory);

		if(!Context)
		{
			throw std::bad_alloc();
		}

		return ShapeContext(Context);
	}

	ShapeContext ShapeContext::Place2(TS_allocator_function *Allocator, void *AllocatorData, void *Memory, TS_shape_context_flags Flags)
	{
		TS_shape_context *Context = TS_PlaceShapeContext2(Allocator, AllocatorData, Memory, Flags);

		if(!Context)
		{
			throw std::bad_alloc();
		}

		return ShapeContext(Context);
	}

	ShapeContext ShapeContext::PlaceFixedMemory(void *Memory, int Size)
	{
		TS_shape_context *Context = TS_PlaceShapeContextFixedMemory(Memory, Size);

		if(!Context)
		{
			throw std::bad_alloc();
		}

		return ShapeContext(Context);
	}

	ShapeContext ShapeContext::PlaceFixedMemory2(void *Memory, int Size, TS_shape_context_flags Flags)
	{
		TS_shape_context *Context = TS_PlaceShapeContextFixedMemory2(Memory, Size, Flags);

		if(!Context)
		{
			throw std::bad_alloc();
		}

		return ShapeContext(Context);
	}

	uint32_t ShapeContext::PushFont(TS_font *Font)
	{
		uint32_t ContextFontHandle = _ContextFontHandleNotIssued;
		TS_ShapePushFont2(m_context, Font, 0, 0, &ContextFontHandle);

		return ContextFontHandle == _ContextFontHandleNotIssued ? 0u : ContextFontHandle;
	}

	uint32_t ShapeContext::PushFont2(TS_font *Font, TS_variation *Variations, int VariationCount)
	{
		uint32_t ContextFontHandle = _ContextFontHandleNotIssued;
		TS_ShapePushFont2(m_context, Font, Variations, VariationCount, &ContextFontHandle);

		return ContextFontHandle == _ContextFontHandleNotIssued ? 0u : ContextFontHandle;
	}

	uint32_t ShapeContext::PushFontFromFile(const char *FileName, int FontIndex)
	{
		uint32_t ContextFontHandle = _ContextFontHandleNotIssued;
		TS_font *Font = TS_ShapePushFontFromFile2(m_context, FileName, FontIndex, 0, 0, &ContextFontHandle);

		return Font ? ContextFontHandle : 0u;
	}

	uint32_t ShapeContext::PushFontFromFile2(const char *FileName, int FontIndex, TS_variation *Variations, int VariationCount)
	{
		uint32_t ContextFontHandle = _ContextFontHandleNotIssued;
		TS_font *Font = TS_ShapePushFontFromFile2(m_context, FileName, FontIndex, Variations, VariationCount, &ContextFontHandle);

		return Font ? ContextFontHandle : 0u;
	}

	bool ShapeContext::PushFontFromMemory(void *Memory, int Size, int FontIndex)
	{
		TS_font *Font = TS_ShapePushFontFromMemory(m_context, Memory, Size, FontIndex);

		return Font != 0;
	}

	bool ShapeContext::PushFontFromMemory2(void *Memory, int Size, int FontIndex, TS_variation *Variations, int VariationCount)
	{
		TS_font *Font = TS_ShapePushFontFromMemory2(m_context, Memory, Size, FontIndex, Variations, VariationCount, 0);

		return Font != 0;
	}

	void ShapeContext::PopFont()
	{
		TS_ShapePopFont(m_context);
	}

	void ShapeContext::Begin(TS_direction ParagraphDirection, TS_language Language)
	{
		TS_ShapeBegin(m_context, ParagraphDirection, Language);
	}

	void ShapeContext::End()
	{
		TS_ShapeEnd(m_context);
	}

	int ShapeContext::Run(TS_run *Run)
	{
		return TS_ShapeRun(m_context, Run);
	}

	int ShapeContext::Run2(TS_run2 *Run)
	{
		return TS_ShapeRun2(m_context, Run);
	}

	void ShapeContext::PushFeature(uint32_t FeatureTag, int Value)
	{
		TS_ShapePushFeature(m_context, FeatureTag, Value);
	}

	int ShapeContext::PopFeature(uint32_t FeatureTag)
	{
		return TS_ShapePopFeature(m_context, FeatureTag);
	}

	void ShapeContext::Codepoint(int Codepoint)
	{
		TS_ShapeCodepoint(m_context, Codepoint);
	}

	void ShapeContext::CodepointWithUserId(int Codepoint, int UserId)
	{
		TS_ShapeCodepointWithUserId(m_context, Codepoint, UserId);
	}

	void ShapeContext::Utf32(int *Utf32, int Length)
	{
		TS_ShapeUtf32(m_context, Utf32, Length);
	}

	void ShapeContext::Utf32WithUserId(int *Utf32, int Length, int UserId, int UserIdIncrement)
	{
		TS_ShapeUtf32WithUserId(m_context, Utf32, Length, UserId, UserIdIncrement);
	}

	void ShapeContext::Utf8(const char *Utf8, int Length, TS_user_id_generation_mode UserIdGenerationMode)
	{
		TS_ShapeUtf8(m_context, Utf8, Length, UserIdGenerationMode);
	}

	void ShapeContext::Utf8WithUserId(const char *Utf8, int Length, int UserId, TS_user_id_generation_mode UserIdGenerationMode)
	{
		TS_ShapeUtf8WithUserId(m_context, Utf8, Length, UserId, UserIdGenerationMode);
	}

	TS_shape_error ShapeContext::Error()
	{
		return TS_ShapeError(m_context);
	}

	void ShapeContext::BeginManualRuns()
	{
		TS_ShapeBeginManualRuns(m_context);
	}

	void ShapeContext::NextManualRun(TS_direction Direction, TS_script Script)
	{
		TS_ShapeNextManualRun(m_context, Direction, Script);
	}

	void ShapeContext::EndManualRuns()
	{
		TS_ShapeEndManualRuns(m_context);
	}

	void ShapeContext::ManualBreak()
	{
		TS_ShapeManualBreak(m_context);
	}

	TS_shape_codepoint_iterator ShapeContext::CurrentCodepointsIterator()
	{
		return TS_ShapeCurrentCodepointsIterator(m_context);
	}

	int ShapeContext::CodepointIteratorIsValid(TS_shape_codepoint_iterator *It)
	{
		return TS_ShapeCodepointIteratorIsValid(It);
	}

	int ShapeContext::CodepointIteratorNext(TS_shape_codepoint_iterator *It, TS_shape_codepoint *Codepoint, int *CodepointIndex)
	{
		return TS_ShapeCodepointIteratorNext(It, Codepoint, CodepointIndex);
	}

	int ShapeContext::CodepointIteratorNext2(TS_shape_codepoint_iterator *It, TS_shape_codepoint2 *Codepoint, int *CodepointIndex)
	{
		return TS_ShapeCodepointIteratorNext2(It, Codepoint, CodepointIndex);
	}

	int ShapeContext::GetShapeCodepoint(int CodepointIndex, TS_shape_codepoint *Codepoint)
	{
		return TS_ShapeGetShapeCodepoint(m_context, CodepointIndex, Codepoint);
	}

	int ShapeContext::GetShapeCodepoint2(int CodepointIndex, TS_shape_codepoint2 *Codepoint)
	{
		return TS_ShapeGetShapeCodepoint2(m_context, CodepointIndex, Codepoint);
	}

	int ShapeContext::SetFontVariationVector(uint32_t ContextFontHandle, float *VariationVector)
	{
		return TS_ShapeSetFontVariationVector(m_context, ContextFontHandle, VariationVector);
	}

	int ShapeContext::SetFontVariations(uint32_t ContextFontHandle, TS_variation *Variations, int VariationCount)
	{
		return TS_ShapeSetFontVariations(m_context, ContextFontHandle, Variations, VariationCount);
	}

	int ShapeContext::SetFontVariation(uint32_t ContextFontHandle, uint32_t Tag, float Value)
	{
		return TS_ShapeSetFontVariation(m_context, ContextFontHandle, Tag, Value);
	}

	int ShapeContext::PushGlobalVariation(uint32_t Tag, float Value)
	{
		return TS_ShapePushGlobalVariation(m_context, Tag, Value);
	}

	int ShapeContext::PopGlobalVariation(uint32_t Tag)
	{
		return TS_ShapePopGlobalVariation(m_context, Tag);
	}

}}//qor::textshaping