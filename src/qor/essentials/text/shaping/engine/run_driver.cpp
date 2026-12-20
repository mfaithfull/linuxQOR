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

// doc: docs/src/qor/essentials/text/shaping/engine/run_driver.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../core/allocator.h"
#include "../engine/input_codepoints.h"
#include "../engine/shape_direct.h"
#include "../engine/shape_run.h"
#include "../engine/config_cache.h"
#include "../engine/run_driver.h"

namespace qor{ namespace textshaping{

	int TSShapeRun(TS_shape_context *Context, TS_run *Run, int Version)
	{
		int Result = 0;

		if(!Context->Error && !Context->DoneShapingRuns)
		{
			TSinterned_context_font_info *RunFontInfo = Context->RunFontInfo;
			TS_script RunScript = Context->RunScript;
			TS_direction RunParagraphDirection = Context->RunParagraphDirection;
			TS_direction RunDirection = Context->RunDirection;
			TS_language Language = Context->Language;
			TS_shape_config *ShapeConfig = 0;

			Run->Flags = 0;

			TS_ClearActiveGlyphs(&Context->GlyphStorage);

			int Initialized = 1;

			if(!Context->RunCodepointIterator.Context)
			{
				Context->RunCodepointIterator = TSInputCodepointIterator(Context, 0, Context->InputCodepointCount);
				Initialized = 0;
			}

			TS_shape_codepoint_iterator *It = &Context->RunCodepointIterator;

			if(TS_ShapeCodepointIteratorIsValid(It))
			{
				int InputCodepointIndex = 0;
				while(TSNextInputCodepoint(It, &InputCodepointIndex))
				{
					TSshape_codepoint *InputCodepoint = It->Codepoint;

					// Resolve neutral directions.
					if((InputCodepoint->BreakFlags & QOR_PP_TS_BREAK_FLAG_DIRECTION) &&
						(InputCodepoint->Direction == QOR_PP_TS_DIRECTION_DONT_KNOW))
					{
						InputCodepoint->Direction = RunParagraphDirection;
					}

					int First = !Result;
					Result = 1;

					TSinterned_context_font_info *CodepointFontInfo = InputCodepoint->FontInfo;
					TS_script CodepointScript = InputCodepoint->Script;
					TS_direction CodepointDirection = InputCodepoint->Direction;
					TS_direction CodepointParagraphDirection = InputCodepoint->ParagraphDirection;
					TS_break_flags CodepointBreakFlags = InputCodepoint->BreakFlags;

					int NewLine = !First && (CodepointBreakFlags & (QOR_PP_TS_BREAK_FLAG_LINE_HARD | QOR_PP_TS_BREAK_FLAG_MANUAL));

					if(First)
					{
						Run->Flags = CodepointBreakFlags;

						if(CodepointBreakFlags & QOR_PP_TS_BREAK_FLAG_LINE_HARD)
						{
							TSBeginParagraph(Context);
							RunFontInfo = Context->RunFontInfo;
							RunScript = 0;
							RunDirection = 0;

							// If we see a bunch of whitespace at the beginning of a paragraph,
							// we want to merge with the first actual text that shows up.
							Initialized = 0;
						}
					}

					if((CodepointFontInfo && (CodepointFontInfo != RunFontInfo)) ||
						(CodepointScript && (CodepointScript != RunScript)) ||
						(CodepointDirection && (CodepointDirection != RunDirection)) ||
						(CodepointParagraphDirection && (CodepointParagraphDirection != RunParagraphDirection)) ||
						NewLine)
					{
						if(CodepointFontInfo)
						{
							Context->RunFontInfo = CodepointFontInfo;
						}
						if(CodepointScript)
						{
							Context->RunScript = CodepointScript;
						}
						if(CodepointDirection)
						{
							Context->RunDirection = CodepointDirection;
						}
						if(CodepointParagraphDirection)
						{
							Context->RunParagraphDirection = CodepointParagraphDirection;
						}

						if(Initialized || NewLine)
						{
							// Rewind the current codepoint.
							// We could also try to peek the codepoint before advancing, but this seems fine.
							if(!It->CodepointIndex)
							{
								It->BlockIndex -= 1;
								It->CodepointIndex = (1u << (It->BlockIndex + QOR_PP_TS__INPUT_CODEPOINT_FIRST_BLOCK_MSB)) - 1;
							}
							else
							{
								It->CodepointIndex -= 1;
							}

							It->FlatCodepointIndex -= 1;

							goto FoundBreak;
						}
						else
						{
							// Initialize and keep matching.
							RunFontInfo = Context->RunFontInfo;
							RunScript = Context->RunScript;
							RunDirection = Context->RunDirection;
							RunParagraphDirection = Context->RunParagraphDirection;

							// Initialize the shape_config now, before pushing glyphs.
							ShapeConfig = TSFindOrCreateShapeConfig(Context, RunFontInfo, RunScript, Language);

							TS_glyph_config *GlyphConfig = TSFindOrCreateGlyphConfig(Context, ShapeConfig, InputCodepoint->FeatureOverrides, InputCodepoint->FeatureOverrideCount);
							TS_PushGlyph(&Context->GlyphStorage, RunFontInfo->Font, InputCodepoint->Codepoint, GlyphConfig, InputCodepointIndex);

							Initialized = 1;
						}
					}
					else
					{
						if(!ShapeConfig)
						{
							// This is an exceptional case, but it can happen when we detect no script.
							ShapeConfig = TSFindOrCreateShapeConfig(Context, RunFontInfo, RunScript, Language);

							Initialized = 1;
						}

						TS_glyph_config *GlyphConfig = TSFindOrCreateGlyphConfig(Context, ShapeConfig, InputCodepoint->FeatureOverrides, InputCodepoint->FeatureOverrideCount);
						TS_PushGlyph(&Context->GlyphStorage, RunFontInfo->Font, InputCodepoint->Codepoint, GlyphConfig, InputCodepointIndex);
					}
				}

				FoundBreak:;

				if(Result)
				{
					if(!RunDirection)
					{
						RunDirection = QOR_PP_TS_DIRECTION_LTR;

						TSscript_properties *ScriptProperties = &TSScriptProperties[RunScript];
						TS_shaper ScriptShaper = ScriptProperties->Shaper;
						if((ScriptShaper == QOR_PP_TS_SHAPER_ARABIC) ||
							(ScriptShaper == QOR_PP_TS_SHAPER_HEBREW))
						{
							RunDirection = QOR_PP_TS_DIRECTION_RTL;
						}
					}

					// @Memory: Store this alongside the shape_config!
					size_t ScratchpadSize = TS_SizeOfShapeScratchpad(ShapeConfig);
					// D4: non-QOR allocation. Scratchpad memory pushed via the scratch
					// arena (its allocator defaults to TSDefaultAllocator); see
					// shaping/status.md.
					TS_shape_scratchpad *Scratchpad = TS_PlaceShapeScratchpad(ShapeConfig, TSPushSize(&Context->ScratchArena, ScratchpadSize, 8), TSArenaAllocator, &Context->ScratchArena);

					if(!RunFontInfo->VariationVectorNormalized)
					{
						int AxisCount;
						TS_GetVariationInfo(RunFontInfo->Font, &AxisCount, 0);
						// D4: non-QOR allocation. The normalized variation vector pushed via
						// the scratch arena (its allocator defaults to TSDefaultAllocator);
						// see shaping/status.md.
						RunFontInfo->VariationVectorNormalized = TSPushArray(&Context->ScratchArena, int16_t, AxisCount);
						if(!RunFontInfo->VariationVectorNormalized)
						{
							Context->Error |= QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

							return 0;
						}

						TS_NormalizeVariationVector(RunFontInfo->Font, RunFontInfo->VariationVector, RunFontInfo->VariationVectorNormalized);
					}

					TSShapeDirect(Scratchpad, &Context->GlyphStorage, RunDirection, RunFontInfo->VariationVectorNormalized);

					if(Scratchpad->Error)
					{
						Context->Error = Scratchpad->Error;
					}
				}
			}
			else
			{
				TSshape_codepoint *OnePastLast = TSInputCodepoint(Context, Context->InputCodepointCount, 1);
				if(OnePastLast)
				{
					if(OnePastLast->BreakFlags & QOR_PP_TS_BREAK_FLAG_LINE_HARD)
					{
						// Signal the terminating line break with a 0-sized run.
						Run->Flags = OnePastLast->BreakFlags;

						Result = 1;
					}
				}

				Context->DoneShapingRuns = 1;
			}

			if(Result)
			{
				Run->Font = RunFontInfo->Font;
				Run->Script = RunScript;
				Run->ParagraphDirection = RunParagraphDirection;
				Run->Direction = RunDirection;
				Run->Glyphs = TS_ActiveGlyphIterator(&Context->GlyphStorage);

				if(Version >= 2)
				{
					TS_run2 *Run2 = (TS_run2 *)Run;

					Run2->VariationVector = RunFontInfo->VariationVector;
				}
			}
		}

		return Result;
	}

	int TS_ShapeRun(TS_shape_context *Context, TS_run *Run)
	{
		return TSShapeRun(Context, Run, 1);
	}

	int TS_ShapeRun2(TS_shape_context *Context, TS_run2 *Run)
	{
		return TSShapeRun(Context, (TS_run *)Run, 2);
	}

}}//qor::textshaping