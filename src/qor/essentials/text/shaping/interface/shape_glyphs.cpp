// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_glyphs.md

#include "src/configuration/configuration.h"

#include <stdexcept>

#include "../definitions.h"
#include "../api.h"
#include "../interface/shape_glyphs.h"

namespace qor{ namespace textshaping{

	ShapeGlyphs::ShapeGlyphs(ShapeConfig &Config, TS_feature_override *Overrides, int OverrideCount)
	{
		TS_InitializeGlyphStorage(&m_storage, 0, 0);

		m_glyphConfig = TS_CreateGlyphConfig(Config.Config(), Overrides, OverrideCount, 0, 0);

		if(!m_glyphConfig)
		{
			throw std::bad_alloc();
		}
	}

	ShapeGlyphs::~ShapeGlyphs()
	{
		TS_DestroyGlyphConfig(m_glyphConfig);
		TS_FreeAllGlyphs(&m_storage);
	}

	TS_glyph *ShapeGlyphs::PushGlyph(TS_font *Font, int Codepoint, int UserId)
	{
		return TS_PushGlyph(&m_storage, Font, Codepoint, m_glyphConfig, UserId);
	}

	void ShapeGlyphs::ClearActiveGlyphs()
	{
		TS_ClearActiveGlyphs(&m_storage);
	}

	void ShapeGlyphs::FreeAllGlyphs()
	{
		TS_FreeAllGlyphs(&m_storage);
		TS_InitializeGlyphStorage(&m_storage, m_storage.Arena.Allocator, m_storage.Arena.AllocatorData);
	}

	TS_glyph_iterator ShapeGlyphs::ActiveGlyphs()
	{
		return TS_ActiveGlyphIterator(&m_storage);
	}

	int ShapeGlyphs::CodepointToGlyphId(TS_font *Font, int Codepoint)
	{
		return TS_CodepointToGlyphId(Font, Codepoint);
	}

	int ShapeGlyphs::GlyphIteratorIsValid(TS_glyph_iterator *It)
	{
		return TS_GlyphIteratorIsValid(It);
	}

	int ShapeGlyphs::GlyphIteratorNext(TS_glyph_iterator *It, TS_glyph **Glyph)
	{
		return TS_GlyphIteratorNext(It, Glyph);
	}

	TS_glyph_storage *ShapeGlyphs::Storage()
	{
		return &m_storage;
	}

}}//qor::textshaping