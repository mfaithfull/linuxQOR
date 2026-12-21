// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_glyphs.md

#ifndef QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_GLYPHS
#define QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_GLYPHS

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../interface/shape_config.h"

namespace qor{ namespace textshaping{

	class qor_pp_module_interface(QOR_TEXTSHAPING) ShapeGlyphs
	{
	public:

		ShapeGlyphs(ShapeConfig &Config, TS_feature_override *Overrides, int OverrideCount);

		ShapeGlyphs(const ShapeGlyphs & src) = delete;
		ShapeGlyphs & operator =(const ShapeGlyphs & src) = delete;

		ShapeGlyphs(ShapeGlyphs && src) = delete;
		ShapeGlyphs & operator =(ShapeGlyphs && src) = delete;

		~ShapeGlyphs();

		TS_glyph *PushGlyph(TS_font *Font, int Codepoint, int UserId);
		void ClearActiveGlyphs();
		void FreeAllGlyphs();
		TS_glyph_iterator ActiveGlyphs();

		static int CodepointToGlyphId(TS_font *Font, int Codepoint);
		static int GlyphIteratorIsValid(TS_glyph_iterator *It);
		static int GlyphIteratorNext(TS_glyph_iterator *It, TS_glyph **Glyph);

		TS_glyph_storage *Storage();

	private:

		TS_glyph_storage m_storage;
		TS_glyph_config *m_glyphConfig;
	};

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_GLYPHS