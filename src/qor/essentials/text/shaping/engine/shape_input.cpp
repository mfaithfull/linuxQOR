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

// doc: docs/src/qor/essentials/text/shaping/engine/shape_input.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../core/allocator.h"
#include "../engine/input_codepoints.h"
#include "../engine/segmentation.h"
#include "../engine/shape_input.h"

namespace qor{ namespace textshaping{

	void TS_ShapeCodepointWithUserId(TS_shape_context *Context, int Codepoint, int UserId)
	{
		if(!Context->Error)
		{
			if(Context->Flags & QOR_PP_TS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY)
			{
				size_t NewFeatureOverrideCount = Context->ScratchFeatureOverrideCount;

				if(Context->ScratchFeatureOverrideCount)
				{
					TS_feature_override UniqueFeatureOverrides[QOR_PP_TS_MAX_SIMULTANEOUS_FEATURES];
					size_t UniqueFeatureOverrideCount = 0;

					for(size_t ScratchFeatureOverrideIndex = Context->ScratchFeatureOverrideCount;
							ScratchFeatureOverrideIndex;
							--ScratchFeatureOverrideIndex)
					{
						TS_feature_override *ScratchOverride = &Context->ScratchFeatureOverrides[ScratchFeatureOverrideIndex - 1];
						uint32_t ScratchTag = ScratchOverride->Tag;

						bool Dupe = 0;
						QOR_PP_TS__FOR(UniqueFeatureOverrideIndex, 0, UniqueFeatureOverrideCount)
						{
							TS_feature_override *UniqueOverride = &UniqueFeatureOverrides[UniqueFeatureOverrideIndex];

							if(UniqueOverride->Tag == ScratchTag)
							{
								Dupe = 1;
								break;
							}
						}

						if(!Dupe)
						{
							UniqueFeatureOverrides[UniqueFeatureOverrideCount++] = *ScratchOverride;
						}
					}

					// D4: non-QOR allocation. Hoisted feature overrides pushed via the scratch
					// arena (its allocator defaults to TSDefaultAllocator); see shaping/status.md.
					TS_feature_override *Hoisted = TSPushArray(&Context->ScratchArena, TS_feature_override, UniqueFeatureOverrideCount);
					if(!Hoisted)
					{
						Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
						return;
					}
					std::memcpy(Hoisted, Context->ScratchFeatureOverrides, sizeof(*Hoisted) * UniqueFeatureOverrideCount);

					Context->CurrentFeatureOverrides = Hoisted;
					NewFeatureOverrideCount = UniqueFeatureOverrideCount;
				}

				Context->CurrentFeatureOverrideCount = (uint32_t)NewFeatureOverrideCount;
				Context->Flags &= ~QOR_PP_TS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY;
			}

			if(Context->Flags & QOR_PP_TS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY)
			{
				size_t NewGlobalVariationCount = 0;

				if(Context->ScratchGlobalVariationCount)
				{
					TS_variation UniqueVariations[QOR_PP_TS__MAX_VARIATION_AXIS_COUNT];
					size_t UniqueVariationCount = 0;

					for(size_t ScratchGlobalVariationIndex = Context->ScratchGlobalVariationCount - 1;
							ScratchGlobalVariationIndex < Context->ScratchGlobalVariationCount;
							--ScratchGlobalVariationIndex)
					{
						TS_variation *ScratchVariation = &Context->ScratchGlobalVariations[ScratchGlobalVariationIndex];

						bool Dupe = 0;
						QOR_PP_TS__FOR(UniqueVariationIndex, 0, UniqueVariationCount)
						{
							TS_variation *UniqueVariation = &UniqueVariations[UniqueVariationIndex];

							if(UniqueVariation->Tag == ScratchVariation->Tag)
							{
								Dupe = 1;

								break;
							}
						}

						if(!Dupe)
						{
							UniqueVariations[UniqueVariationCount++] = *ScratchVariation;

							if(UniqueVariationCount >= QOR_PP_TS__ARRAY_LENGTH(UniqueVariations))
							{
								break;
							}
						}
					}

					// D4: non-QOR allocation. Hoisted global variations pushed via the scratch
					// arena (its allocator defaults to TSDefaultAllocator); see shaping/status.md.
					TS_variation *Hoisted = TSPushArray(&Context->ScratchArena, TS_variation, UniqueVariationCount);
					if(!Hoisted)
					{
						Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
						return;
					}
					std::memcpy(Hoisted, UniqueVariations, sizeof(*UniqueVariations) * UniqueVariationCount);

					Context->CurrentGlobalVariations = Hoisted;
					NewGlobalVariationCount = UniqueVariationCount;
				}

				Context->CurrentGlobalVariationCount = (uint32_t)NewGlobalVariationCount;
				Context->Flags &= ~QOR_PP_TS__CONTEXT_FLAG_GLOBAL_VARIATIONS_DIRTY;
			}

			{ // Add the codepoint.
				size_t FlatCodepointIndex = Context->InputCodepointCount;
				TSshape_codepoint InputCodepoint = QOR_PP_TS__ZERO;
				InputCodepoint.Codepoint = Codepoint;
				InputCodepoint.UserId = UserId;
				InputCodepoint.FeatureOverrides = Context->CurrentFeatureOverrides;
				InputCodepoint.FeatureOverrideCount = Context->CurrentFeatureOverrideCount;

				// @Robustness: There is probably a saner way of doing this.
				// When we do a manual break, we may have line breaks go out-of-bounds, and we
				// do not want to lose that information.
				if(FlatCodepointIndex &&
					(FlatCodepointIndex == Context->LastLineBreakIndex))
				{
					InputCodepoint.BreakFlags |= QOR_PP_TS_BREAK_FLAG_LINE;
				}

				if(Context->Flags & QOR_PP_TS__CONTEXT_FLAG_START_OF_MANUAL_RUN)
				{
					InputCodepoint.BreakFlags |= QOR_PP_TS_BREAK_FLAG_MANUAL;

					if(Context->Flags & QOR_PP_TS__CONTEXT_FLAG_USE_MANUAL_BREAK_INFO)
					{
						InputCodepoint.Direction = Context->ManualRunDirection;
						InputCodepoint.Script = Context->ManualRunScript;
					}

					Context->Flags &= ~QOR_PP_TS__CONTEXT_FLAG_START_OF_MANUAL_RUN;
				}

				TSshape_codepoint *To = TSInputCodepoint(Context, FlatCodepointIndex, 1);
				if(To)
				{
					*To = InputCodepoint;
				}

				if(!Context->LastGraphemeBreak)
				{
					Context->LastGraphemeBreak = To;
				}

				Context->InputCodepointCount += 1;
			}

			if(!(Context->Flags & QOR_PP_TS__CONTEXT_FLAG_MANUAL_SEGMENTATION))
			{
				// Check for breaks.
				TS_BreakAddCodepoint(&Context->BreakState, Codepoint, 1, 0);

				TSUpdateBreaks(Context);
			}
		}
	}

	void TSShapeCodepoint(TS_shape_context *Context, int Codepoint, int UserIdIncrement)
	{
		int UserId = Context->NextUserId;
		Context->NextUserId += UserIdIncrement;
		TS_ShapeCodepointWithUserId(Context, Codepoint, UserId);
	}

	void TS_ShapeCodepoint(TS_shape_context *Context, int Codepoint)
	{
		if(!Context->Error)
		{
			TSShapeCodepoint(Context, Codepoint, 1);
		}
	}

	void TS_ShapeUtf32WithUserId(TS_shape_context *Context, int *Utf32, int Length, int BaseUserId, int UserIdIncrement)
	{
		if(!Context->Error && (Length > 0))
		{
			int UserId = BaseUserId;

			QOR_PP_TS__FOR(Utf32Index, 0, (size_t)Length)
			{
				int Codepoint = Utf32[Utf32Index];
				TS_ShapeCodepointWithUserId(Context, Codepoint, UserId);

				UserId += UserIdIncrement;
			}
		}
	}

	void TS_ShapeUtf32(TS_shape_context *Context, int *Utf32, int Length)
	{
		if(!Context->Error && (Length > 0))
		{
			QOR_PP_TS__FOR(Utf32Index, 0, (size_t)Length)
			{
				int Codepoint = Utf32[Utf32Index];
				TS_ShapeCodepoint(Context, Codepoint);
			}
		}
	}

	void TS_ShapeUtf8WithUserId(TS_shape_context *Context, const char *Utf8, int Length, int BaseUserId, TS_user_id_generation_mode UserIdGenerationMode)
	{
		if(!Context->Error && (Length > 0))
		{
			const char *At = Utf8;
			const char *End = Utf8 + Length;
			int UserId = BaseUserId;

			int CodepointIncrement = (UserIdGenerationMode == QOR_PP_TS_USER_ID_GENERATION_MODE_CODEPOINT_INDEX) ? 1 : 0;
			int SourceCharacterMask = (UserIdGenerationMode == QOR_PP_TS_USER_ID_GENERATION_MODE_SOURCE_INDEX) ? ~0 : 0;

			while(At < End)
			{
				TS_decode Decode = TS_DecodeUtf8(At, (size_t)(End - At));

				if(Decode.Valid)
				{
					TS_ShapeCodepointWithUserId(Context, Decode.Codepoint, UserId);

					UserId += CodepointIncrement;
				}

				At += Decode.SourceCharactersConsumed;
				UserId += Decode.SourceCharactersConsumed & SourceCharacterMask;
			}
		}
	}

	void TS_ShapeUtf8(TS_shape_context *Context, const char *Utf8, int Length, TS_user_id_generation_mode UserIdGenerationMode)
	{
		if(!Context->Error && (Length > 0))
		{
			const char *At = Utf8;
			const char *End = Utf8 + Length;
			while(At < End)
			{
				TS_decode Decode = TS_DecodeUtf8(At, (size_t)(End - At));

				if(Decode.Valid)
				{
					int Increment = 0;
					if(UserIdGenerationMode == QOR_PP_TS_USER_ID_GENERATION_MODE_CODEPOINT_INDEX)
					{
						Increment = 1;
					}
					else if(UserIdGenerationMode == QOR_PP_TS_USER_ID_GENERATION_MODE_SOURCE_INDEX)
					{
						Increment = Decode.SourceCharactersConsumed;
					}

					TSShapeCodepoint(Context, Decode.Codepoint, Increment);
				}

				At += Decode.SourceCharactersConsumed;
			}
		}
	}

	void TS_ShapePushFeature(TS_shape_context *Context, uint32_t Tag, int Value)
	{
		if(!Context->Error)
		{
			if(Context->ScratchFeatureOverrideCount < QOR_PP_TS__ARRAY_LENGTH(Context->ScratchFeatureOverrides))
			{
				TS_feature_override *Override = &Context->ScratchFeatureOverrides[Context->ScratchFeatureOverrideCount++];
				Override->Tag = Tag;
				Override->Value = Value;

				Context->Flags |= QOR_PP_TS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY;
			}
		}
	}

	int TS_ShapePopFeature(TS_shape_context *Context, uint32_t Tag)
	{
		int Result = 0;

		if(!Context->Error)
		{
			for(size_t ScratchFeatureOverrideIndex = Context->ScratchFeatureOverrideCount;
					ScratchFeatureOverrideIndex;
					--ScratchFeatureOverrideIndex)
			{
				TS_feature_override *Override = &Context->ScratchFeatureOverrides[ScratchFeatureOverrideIndex - 1];

				if(Override->Tag == Tag)
				{
					QOR_PP_TS__FOR(MoveIndex, ScratchFeatureOverrideIndex, Context->ScratchFeatureOverrideCount)
					{
						Context->ScratchFeatureOverrides[MoveIndex - 1] = Context->ScratchFeatureOverrides[MoveIndex];
					}

					Context->ScratchFeatureOverrideCount -= 1;
					Result = 1;
					Context->Flags |= QOR_PP_TS__CONTEXT_FLAG_FEATURE_OVERRIDES_DIRTY;

					break;
				}
			}
		}

		return Result;
	}

}}//qor::textshaping