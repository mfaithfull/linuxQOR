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

// doc: docs/src/qor/essentials/text/shaping/engine/input_codepoints.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../core/allocator.h"
#include "../engine/input_codepoints.h"

namespace qor{ namespace textshaping{

	TSinput_codepoint_index TSInputCodepointIndex(size_t FlatCodepointIndex)
	{
		TSinput_codepoint_index Result = QOR_PP_TS__ZERO;

		size_t MsbPosition = TSMsbPositionOrZero32((uint32_t)FlatCodepointIndex);
		if(MsbPosition <= QOR_PP_TS__INPUT_CODEPOINT_FIRST_BLOCK_MSB)
		{
			Result.BlockIndex = 0;
			Result.CodepointIndex = (uint32_t)FlatCodepointIndex;
			Result.BlockCodepointCount = 1u << (QOR_PP_TS__INPUT_CODEPOINT_FIRST_BLOCK_MSB + 1);
		}
		else
		{
			Result.BlockIndex = (uint32_t)(MsbPosition - QOR_PP_TS__INPUT_CODEPOINT_FIRST_BLOCK_MSB);
			Result.CodepointIndex = (uint32_t)(FlatCodepointIndex & ~(1ull << MsbPosition));
			Result.BlockCodepointCount = (uint32_t)(1u << MsbPosition);
		}

		return Result;
	}

	TSshape_codepoint *TSInputCodepoint(TS_shape_context *Context, size_t Index, bool AllocateIfNeeded)
	{
		TSshape_codepoint *Result = 0;

		if(!Context->Error)
		{
			TSinput_codepoint_index InputIndex = TSInputCodepointIndex(Index);

			TSshape_codepoint *Block = Context->InputBlocks[InputIndex.BlockIndex];
			if(!Block && AllocateIfNeeded)
			{
				// D4: non-QOR allocation. New input blocks allocated via the permanent
				// arena (its allocator defaults to TSDefaultAllocator); see shaping/status.md.
				Block = TSPushArray(&Context->PermanentArena, TSshape_codepoint, InputIndex.BlockCodepointCount);
				if(!Block)
				{
					Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

					return Result;
				}

				Context->InputBlocks[InputIndex.BlockIndex] = Block;
			}

			Result = &Context->InputBlocks[InputIndex.BlockIndex][InputIndex.CodepointIndex];
		}

		return Result;
	}

	TS_shape_codepoint_iterator TSInputCodepointIterator(TS_shape_context *Context, size_t StartCodepointIndex, size_t OnePastLastCodepointIndex)
	{
		TS_shape_codepoint_iterator Result = QOR_PP_TS__ZERO;

		if(Context &&
			!Context->Error &&
			(OnePastLastCodepointIndex > StartCodepointIndex))
		{
			TSinput_codepoint_index StartInputIndex = TSInputCodepointIndex(StartCodepointIndex);
			TSinput_codepoint_index OnePastLastInputIndex = TSInputCodepointIndex(OnePastLastCodepointIndex);

			Result.Context = Context;
			Result.BlockIndex = StartInputIndex.BlockIndex;
			Result.CodepointIndex = StartInputIndex.CodepointIndex;
			Result.EndBlockIndex = OnePastLastInputIndex.BlockIndex;
			Result.OnePastLastCodepointIndex = OnePastLastInputIndex.CodepointIndex;
			Result.CurrentBlockCodepointCount = (Result.BlockIndex == Result.EndBlockIndex) ? Result.OnePastLastCodepointIndex : StartInputIndex.BlockCodepointCount;
			Result.FlatCodepointIndex = (uint32_t)StartCodepointIndex;
		}

		return Result;
	}

	TS_shape_codepoint_iterator TS_ShapeCurrentCodepointsIterator(TS_shape_context *Context)
	{
		TS_shape_codepoint_iterator Result = TSInputCodepointIterator(Context, 0, Context->InputCodepointCount);

		return Result;
	}

	int TSNextInputCodepoint(TS_shape_codepoint_iterator *It, int *CodepointIndex)
	{
		int Result = 0;

		if(It->CodepointIndex >= It->CurrentBlockCodepointCount)
		{
			It->BlockIndex += 1;
			It->CodepointIndex = 0;
			It->CurrentBlockCodepointCount = (It->BlockIndex == It->EndBlockIndex) ? It->OnePastLastCodepointIndex : (1u << (It->BlockIndex + QOR_PP_TS__INPUT_CODEPOINT_FIRST_BLOCK_MSB));
		}

		if((It->BlockIndex <= It->EndBlockIndex) &&
			(It->CodepointIndex < It->CurrentBlockCodepointCount))
		{
			if(CodepointIndex)
			{
				*CodepointIndex = (int)It->FlatCodepointIndex;
			}

			It->Codepoint = &It->Context->InputBlocks[It->BlockIndex][It->CodepointIndex++];
			It->FlatCodepointIndex += 1;

			Result = 1;
		}

		return Result;
	}

	int TS_ShapeCodepointIteratorIsValid(TS_shape_codepoint_iterator *It)
	{
		int Result = It->Context && (It->BlockIndex <= It->EndBlockIndex);
		return Result;
	}

	void TSPublicShapeCodepointFromInternal(TS_shape_codepoint *Public, TSshape_codepoint *Internal)
	{
		TSinterned_context_font_info *FontInfo = Internal->FontInfo;

		Public->Font = FontInfo ? FontInfo->Font : 0;
		Public->FeatureOverrides = Internal->FeatureOverrides;
		Public->FeatureOverrideCount = Internal->FeatureOverrideCount;
		Public->Codepoint = Internal->Codepoint;
		Public->UserId = Internal->UserId;
		Public->BreakFlags = Internal->BreakFlags;
		Public->Script = Internal->Script;
		Public->Direction = Internal->Direction;
		Public->ParagraphDirection = Internal->Direction;
	}

	int TSPublicShapeCodepointFromInternal2(TS_shape_codepoint2 *Public, TSshape_codepoint *Internal)
	{
		int Result = 1;

		switch(Public->Size)
		{
		case sizeof(TS_shape_codepoint2):
		{
			TSinterned_context_font_info *FontInfo = Internal->FontInfo;

			Public->Font = FontInfo ? FontInfo->Font : 0;
			Public->VariationVector = FontInfo ? FontInfo->VariationVector : 0;
			Public->FeatureOverrides = Internal->FeatureOverrides;
			Public->FeatureOverrideCount = Internal->FeatureOverrideCount;
			Public->Codepoint = Internal->Codepoint;
			Public->UserId = Internal->UserId;
			Public->BreakFlags = Internal->BreakFlags;
			Public->Script = Internal->Script;
			Public->Direction = Internal->Direction;
			Public->ParagraphDirection = Internal->ParagraphDirection;
		} break;

		default: Result = 0; break;
		}

		return Result;
	}

	int TS_ShapeCodepointIteratorNext(TS_shape_codepoint_iterator *It, TS_shape_codepoint *Codepoint, int *CodepointIndex)
	{
		int Result = TSNextInputCodepoint(It, CodepointIndex);

		if(Result)
		{
			TSPublicShapeCodepointFromInternal(Codepoint, It->Codepoint);
		}

		return Result;
	}

	int TS_ShapeCodepointIteratorNext2(TS_shape_codepoint_iterator *It, TS_shape_codepoint2 *Codepoint, int *CodepointIndex)
	{
		int Result = TSNextInputCodepoint(It, CodepointIndex);

		if(Result)
		{
			Result = TSPublicShapeCodepointFromInternal2(Codepoint, It->Codepoint);
		}

		return Result;
	}

	int TS_ShapeGetShapeCodepoint(TS_shape_context *Context, int CodepointIndex, TS_shape_codepoint *Codepoint)
	{
		int Result = 0;

		if((CodepointIndex >= 0) &&
			((size_t)CodepointIndex < Context->InputCodepointCount))
		{
			TSshape_codepoint *Source = TSInputCodepoint(Context, (size_t)CodepointIndex, 0);

			if(Source)
			{
				TSPublicShapeCodepointFromInternal(Codepoint, Source);
			}
			else
			{
				std::memset(Codepoint, 0, sizeof(*Codepoint));
			}

			Result = 1;
		}

		return Result;
	}

	int TS_ShapeGetShapeCodepoint2(TS_shape_context *Context, int CodepointIndex, TS_shape_codepoint2 *Codepoint)
	{
		int Result = 0;

		if((CodepointIndex >= 0) &&
			((size_t)CodepointIndex < Context->InputCodepointCount))
		{
			TSshape_codepoint *Source = TSInputCodepoint(Context, (size_t)CodepointIndex, 0);

			if(Source)
			{
				Result = TSPublicShapeCodepointFromInternal2(Codepoint, Source);
			}
			else
			{
				std::memset(Codepoint, 0, sizeof(*Codepoint));
			}
		}

		return Result;
	}

}}//qor::textshaping