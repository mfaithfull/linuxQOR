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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_storage.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../engine/glyph_storage.h"

namespace qor{ namespace textshaping{

	TSop_list *TSShaperOpLists[QOR_PP_TS_SHAPER_COUNT] = {
		/* DEFAULT, */ &TSOpList_Default,
		/* ARABIC,  */ &TSOpList_ArabicRclt,
		/* HANGUL,  */ &TSOpList_Hangul,
		/* HEBREW,  */ &TSOpList_Default,
		/* INDIC,   */ &TSOpList_Indic,
		/* KHMER,   */ &TSOpList_Khmer,
		/* MYANMAR, */ &TSOpList_Myanmar,
		/* TIBETAN, */ &TSOpList_Tibetan,
		/* USE,     */ &TSOpList_Use,
	};

	TSpointer_bump_allocator TSPointerBumpAllocator(void *Pointer)
	{
		TSpointer_bump_allocator Result;
		Result.At = (size_t)Pointer;
		return Result;
	}

	void *TSPointerPush(TSpointer_bump_allocator *Alloc, size_t Size, size_t Align)
	{
		size_t Aligned = (Alloc->At + (Align - 1)) & ~(Align - 1);
		Alloc->At = Aligned + Size;

		void *Result = (void *)Aligned;
		return Result;
	}

	size_t TSGsubSequentialLookupCount(TS_shape_config *Config)
	{
		size_t Result = Config ? TSshape_config_FeatureStageFirstLookupIndices(Config)[Config->OpList.FeatureStageCount - 1] : 0;
		return Result;
	}

	size_t TSSequentialLookupCount(TS_shape_config *Config)
	{
		size_t Result = Config ? TSshape_config_FeatureStageFirstLookupIndices(Config)[Config->OpList.FeatureStageCount] : 0;
		return Result;
	}

}}//qor::textshaping