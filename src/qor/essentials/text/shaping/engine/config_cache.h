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

// doc: docs/src/qor/essentials/text/shaping/engine/config_cache.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_CONFIG_CACHE
#define QOR_PP_H_TEXT_SHAPING_ENGINE_CONFIG_CACHE

namespace qor{ namespace textshaping{

	bool TSUidEquals(TS_uid A, TS_uid B);

	struct TSfifo_bin_allocation
	{
		void *Pointer;
		uint32_t WriteCursor;
	};

	TSfifo_bin_allocation TSFifoBinPush(TSfifo_bin *Bin, size_t BinSize, size_t Size, size_t Alignment);
	bool TSU32WrappingNewer(uint32_t A, uint32_t B);
	TS_shape_config *TSFindOrCreateShapeConfig(TS_shape_context *Context, TSinterned_context_font_info *FontInfo, TS_script Script, TS_language Language);
	TS_glyph_config *TSFindOrCreateGlyphConfig(TS_shape_context *Context, TS_shape_config *ShapeConfig, TS_feature_override *FeatureOverrides, int FeatureOverrideCount);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_CONFIG_CACHE