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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_variation.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../engine/context_font.h"

namespace qor{ namespace textshaping{

	int TS_ShapeSetFontVariationVector(TS_shape_context *Context, uint32_t ContextFontHandle, float *VariationVector)
	{
		int Result = 0;
		TScontext_font *ContextFont = TSGetContextFont(Context, ContextFontHandle);

		if(ContextFont)
		{
			int AxisCount;
			TS_GetVariationInfo(ContextFont->Info.Font, &AxisCount, 0);

			if(AxisCount)
			{
				std::memcpy(ContextFont->Info.VariationVector, VariationVector, sizeof(*VariationVector) * AxisCount);

				ContextFont->Info.Flags |= QOR_PP_TS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY;
			}

			Result = 1;
		}

		return Result;
	}

	int TS_ShapeSetFontVariation(TS_shape_context *Context, uint32_t ContextFontHandle, uint32_t Tag, float Value)
	{
		TS_variation Variation;
		Variation.Tag = Tag;
		Variation.Value = Value;

		int Result = TS_ShapeSetFontVariations(Context, ContextFontHandle, &Variation, 1);

		return Result;
	}

	int TS_ShapePushGlobalVariation(TS_shape_context *Context, uint32_t Tag, float Value)
	{
		int Result = 0;

		// @Duplication with PushFeature.
		if(!Context->Error)
		{
			if(Context->ScratchGlobalVariationCount < QOR_PP_TS__ARRAY_LENGTH(Context->ScratchGlobalVariations))
			{
				TS_variation *Variation = &Context->ScratchGlobalVariations[Context->ScratchGlobalVariationCount++];
				Variation->Tag = Tag;
				Variation->Value = Value;

				Result = 1;
				Context->Flags |= QOR_PP_TS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY;
			}
		}

		return Result;
	}

	int TS_ShapePopGlobalVariation(TS_shape_context *Context, uint32_t Tag)
	{
		// @Duplication with PopFeature.
		int Result = 0;

		if(!Context->Error)
		{
			size_t ScratchGlobalVariationCount = Context->ScratchGlobalVariationCount;

			for(size_t GlobalVariationIndex = ScratchGlobalVariationCount - 1;
					GlobalVariationIndex < ScratchGlobalVariationCount;
					--GlobalVariationIndex)
			{
				TS_variation *Variation = &Context->ScratchGlobalVariations[GlobalVariationIndex];

				if(Variation->Tag == Tag)
				{
					QOR_PP_TS__FOR(MoveIndex, GlobalVariationIndex, ScratchGlobalVariationCount)
					{
						Context->ScratchGlobalVariations[MoveIndex - 1] = Context->ScratchGlobalVariations[MoveIndex];
					}

					Context->ScratchGlobalVariationCount -= 1;
					Result = 1;
					Context->Flags |= QOR_PP_TS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY;

					break;
				}
			}
		}

		return Result;
	}

}}//qor::textshaping