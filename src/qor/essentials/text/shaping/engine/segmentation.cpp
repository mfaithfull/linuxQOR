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

// doc: docs/src/qor/essentials/text/shaping/engine/segmentation.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../engine/context_font.h"
#include "../engine/input_codepoints.h"
#include "../engine/segmentation.h"

namespace qor{ namespace textshaping{

	void TSUpdateBreaks(TS_shape_context *Context)
	{
		if(!Context->Error &&
			!(Context->Flags & QOR_PP_TS__CONTEXT_FLAG_MANUAL_SEGMENTATION))
		{
			TS_break Break;
			while(TS_Break(&Context->BreakState, &Break))
			{
				// Strictly speaking, we do not need all of the flags, but we record them all anyway so we can expose them to the user.
				size_t BreakPosition = (uint32_t)Break.Position + Context->BreakStartIndex;
				TSshape_codepoint *InputCodepoint = TSInputCodepoint(Context, BreakPosition, 1);

				if(Break.Flags & QOR_PP_TS_BREAK_FLAG_LINE_HARD)
				{
					Context->LastLineBreakIndex = (uint32_t)BreakPosition;
				}

				if(Break.Flags & QOR_PP_TS_BREAK_FLAG_GRAPHEME)
				{
					// Try fonts, potentially break run.
					TScontext_font_info *MatchFontInfo = 0;
					TS_shape_context_flags ShapeContextFlags = Context->PublicFlags;

					TScontext_font_block_header *Header;
					size_t FontIndex;
					size_t FontIndexInc;
					if(!(ShapeContextFlags & QOR_PP_TS_SHAPE_CONTEXT_FLAG_FONT_PRIORITY_BOTTOM_TO_TOP))
					{
						Header = Context->FontBlockSentinel.Prev;
						FontIndex = Context->FontCount - 1;
						FontIndexInc = ~(size_t)0;
					}
					else
					{
						Header = Context->FontBlockSentinel.Next;
						FontIndex = 0;
						FontIndexInc = 1;
					}

					QOR_PP_TS__FOR(Iter, 0, Context->FontCount)
					{
						TScontext_font_block *Block = (TScontext_font_block *)Header;
						TScontext_font_info *FontInfo = &Block->Fonts[FontIndex & (QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK - 1)].Info;

						TS_font_coverage_test CoverageTest;
						TS_FontCoverageTestBegin(&CoverageTest, FontInfo->Font);

						TS_shape_codepoint_iterator It = TSInputCodepointIterator(Context, Context->LastGraphemeBreakIndex, BreakPosition);

						while(TSNextInputCodepoint(&It, 0))
						{
							TS_FontCoverageTestCodepoint(&CoverageTest, It.Codepoint->Codepoint);
						}

						TS_FontCoverageTestEnd(&CoverageTest);

						if(!CoverageTest.Error)
						{
							MatchFontInfo = FontInfo;

							break;
						}
						else if(!MatchFontInfo)
						{
							// If we don't match any font, at least use the first one.
							MatchFontInfo = FontInfo;
						}

						FontIndex += FontIndexInc;
					}

					// There are two cases in which LastGraphemeBreak can be 0:
					// - Either we immediately run out of memory in __InputCodepoint(), in which case we never set the LastGraphemeBreak,
					//   (This case should be handled by the context error check above.)
					// - Or the user tries to shape 0 codepoints, either because ShapeUtf8() found invalid codepoints or through normal use.
					if(Context->LastGraphemeBreak)
					{
						Context->LastGraphemeBreak->FontInfo = TSInternContextFontInfo(Context, MatchFontInfo);
					}
					Context->LastGraphemeBreak = InputCodepoint;
					Context->LastGraphemeBreakIndex = (uint32_t)BreakPosition;
				}

				if(InputCodepoint)
				{
					InputCodepoint->BreakFlags |= Break.Flags;
					if(Break.Flags & QOR_PP_TS_BREAK_FLAG_SCRIPT)
					{
						InputCodepoint->Script = Break.Script;
					}
					if(Break.Flags & QOR_PP_TS_BREAK_FLAG_DIRECTION)
					{
						InputCodepoint->Direction = Break.Direction;
					}
					if(Break.Flags & QOR_PP_TS_BREAK_FLAG_PARAGRAPH_DIRECTION)
					{
						InputCodepoint->ParagraphDirection = Break.ParagraphDirection;
					}
				}
			}
		}
	}

	void TS_ShapeBeginManualRuns(TS_shape_context *Context)
	{
		if(!Context->Error)
		{
			if(Context->InputCodepointCount > 0)
			{
				TS_BreakEnd(&Context->BreakState);
				TSUpdateBreaks(Context);
			}

			Context->Flags |= QOR_PP_TS__CONTEXT_FLAG_MANUAL_SEGMENTATION;
		}
	}

	void TS_ShapeNextManualRun(TS_shape_context *Context, TS_direction Direction, TS_script Script)
	{
		if(!Context->Error &&
			(Context->Flags & QOR_PP_TS__CONTEXT_FLAG_MANUAL_SEGMENTATION))
		{
			Context->Flags |= QOR_PP_TS__CONTEXT_FLAG_START_OF_MANUAL_RUN | QOR_PP_TS__CONTEXT_FLAG_USE_MANUAL_BREAK_INFO;

			Context->ManualRunDirection = Direction;
			Context->ManualRunScript = Script;
		}
	}

	void TS_ShapeEndManualRuns(TS_shape_context *Context)
	{
		if(!Context->Error &&
			(Context->Flags & QOR_PP_TS__CONTEXT_FLAG_MANUAL_SEGMENTATION))
		{
			Context->Flags &= ~QOR_PP_TS__CONTEXT_FLAG_MANUAL_SEGMENTATION;

			if(Context->InputCodepointCount > 0)
			{
				TS_BreakBegin(&Context->BreakState, Context->ParagraphDirection, QOR_PP_TS_JAPANESE_LINE_BREAK_STYLE_NORMAL, 0);
				Context->BreakStartIndex = (uint32_t)Context->InputCodepointCount;
			}
		}
	}

	void TS_ShapeManualBreak(TS_shape_context *Context)
	{
		TS_ShapeBeginManualRuns(Context);
		Context->Flags |= QOR_PP_TS__CONTEXT_FLAG_START_OF_MANUAL_RUN;
		TS_ShapeEndManualRuns(Context);
	}

}}//qor::textshaping