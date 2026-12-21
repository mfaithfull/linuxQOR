// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/interface/shape_direct.md

#ifndef QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_DIRECT
#define QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_DIRECT

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../interface/shape_glyphs.h"

namespace qor{ namespace textshaping{

	class qor_pp_module_interface(QOR_TEXTSHAPING) ShapeDirect
	{
	public:

		explicit ShapeDirect(ShapeConfig &Config);

		ShapeDirect(const ShapeDirect & src) = delete;
		ShapeDirect & operator =(const ShapeDirect & src) = delete;

		ShapeDirect(ShapeDirect && src) noexcept;
		ShapeDirect & operator =(ShapeDirect && src) noexcept;

		~ShapeDirect();

		TS_shape_error Shape(ShapeGlyphs &Glyphs, TS_direction Direction);
		TS_shape_error Shape2(ShapeGlyphs &Glyphs, TS_direction Direction, int16_t *VariationVectorNormalized);

		static size_t SizeOfShapeScratchpad(ShapeConfig &Config);

	private:

		TS_shape_scratchpad *m_scratchpad;
	};

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_INTERFACE_SHAPE_DIRECT