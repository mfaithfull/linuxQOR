// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_config.md

#include "src/configuration/configuration.h"

#include <stdexcept>

#include "../definitions.h"
#include "../api.h"
#include "../interface/shape_config.h"

namespace qor{ namespace textshaping{

	ShapeConfig::ShapeConfig(TS_font *Font, TS_script Script, TS_language Language, TS_allocator_function *Allocator, void *AllocatorData)
	{
		m_config = TS_CreateShapeConfig(Font, Script, Language, Allocator, AllocatorData);

		if(!m_config)
		{
			throw std::bad_alloc();
		}
	}

	ShapeConfig::ShapeConfig(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, TS_allocator_function *Allocator, void *AllocatorData, TS_uid *Uid)
	{
		m_config = TS_CreateShapeConfig2(Font, Script, Language, VariationVector, Allocator, AllocatorData, Uid);

		if(!m_config)
		{
			throw std::bad_alloc();
		}
	}

	ShapeConfig::ShapeConfig(TS_font *Font, TS_script Script, TS_language Language, void *Memory)
	{
		m_config = TS_PlaceShapeConfig(Font, Script, Language, Memory);

		if(!m_config)
		{
			throw std::bad_alloc();
		}
	}

	ShapeConfig::ShapeConfig(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector, void *Memory, TS_uid *Uid)
	{
		m_config = TS_PlaceShapeConfig2(Font, Script, Language, VariationVector, Memory, Uid);

		if(!m_config)
		{
			throw std::bad_alloc();
		}
	}

	ShapeConfig::ShapeConfig(ShapeConfig && src) noexcept :
		m_config(src.m_config)
	{
		src.m_config = 0;
	}

	ShapeConfig & ShapeConfig::operator =(ShapeConfig && src) noexcept
	{
		if(this != &src)
		{
			TS_DestroyShapeConfig(m_config);
			m_config = src.m_config;
			src.m_config = 0;
		}

		return *this;
	}

	ShapeConfig::~ShapeConfig()
	{
		TS_DestroyShapeConfig(m_config);
	}

	TS_shape_config *ShapeConfig::Config() const
	{
		return m_config;
	}

	int ShapeConfig::SizeOf(TS_font *Font, TS_script Script, TS_language Language)
	{
		return TS_SizeOfShapeConfig(Font, Script, Language);
	}

	int ShapeConfig::SizeOf2(TS_font *Font, TS_script Script, TS_language Language, float *VariationVector)
	{
		return TS_SizeOfShapeConfig2(Font, Script, Language, VariationVector);
	}

	void ShapeConfig::Uid(TS_uid *Uid)
	{
		TS_ShapeConfigUid(m_config, Uid);
	}

	void ShapeConfig::CompressBufferSizes(int *MaximumOutputSize, int *ScratchSize)
	{
		TS_CompressShapeConfigBufferSizes(m_config, MaximumOutputSize, ScratchSize);
	}

	TS_shape_config *ShapeConfig::Compress(void *ScratchMemory, void *OutputMemory, int OutputCapacity, int *OutputSize)
	{
		return TS_CompressShapeConfig(m_config, ScratchMemory, OutputMemory, OutputCapacity, OutputSize);
	}

}}//qor::textshaping