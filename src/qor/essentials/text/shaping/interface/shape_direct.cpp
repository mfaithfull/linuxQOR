// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_direct.md

#include "src/configuration/configuration.h"

#include <stdexcept>

#include "../definitions.h"
#include "../api.h"
#include "../interface/shape_direct.h"

namespace qor{ namespace textshaping{

	ShapeDirect::ShapeDirect(ShapeConfig &Config)
	{
		m_scratchpad = TS_CreateShapeScratchpad(Config.Config(), 0, 0);

		if(!m_scratchpad)
		{
			throw std::bad_alloc();
		}
	}

	ShapeDirect::ShapeDirect(ShapeDirect && src) noexcept :
		m_scratchpad(src.m_scratchpad)
	{
		src.m_scratchpad = 0;
	}

	ShapeDirect & ShapeDirect::operator =(ShapeDirect && src) noexcept
	{
		if(this != &src)
		{
			TS_DestroyShapeScratchpad(m_scratchpad);
			m_scratchpad = src.m_scratchpad;
			src.m_scratchpad = 0;
		}

		return *this;
	}

	ShapeDirect::~ShapeDirect()
	{
		TS_DestroyShapeScratchpad(m_scratchpad);
	}

	TS_shape_error ShapeDirect::Shape(ShapeGlyphs &Glyphs, TS_direction Direction)
	{
		TS_glyph_iterator Output = {};

		return TS_ShapeDirect(m_scratchpad, Glyphs.Storage(), Direction, &Output);
	}

	TS_shape_error ShapeDirect::Shape2(ShapeGlyphs &Glyphs, TS_direction Direction, int16_t *VariationVectorNormalized)
	{
		TS_glyph_iterator Output = {};

		return TS_ShapeDirect2(m_scratchpad, Glyphs.Storage(), Direction, VariationVectorNormalized, &Output);
	}

	size_t ShapeDirect::SizeOfShapeScratchpad(ShapeConfig &Config)
	{
		return TS_SizeOfShapeScratchpad(Config.Config());
	}

}}//qor::textshaping