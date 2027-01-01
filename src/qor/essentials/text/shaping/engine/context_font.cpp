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

// doc: docs/src/qor/essentials/text/shaping/engine/context_font.md

#include "src/configuration/configuration.h"

#include <cstring>

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../core/allocator.h"
#include "../core/hash.h"
#include "../engine/context_font.h"

namespace qor{ namespace textshaping{

	TScontext_font *TSShapePushFont(TS_shape_context *Context, uint32_t *Handle)
	{
		TScontext_font *Result = 0;

		if(!Context->Error)
		{
			TSarena_lifetime Lifetime = TSBeginLifetime(&Context->FontArena);

			TScontext_font_block_header *LastBlockHeader = Context->FontBlockSentinel.Prev;

			if(!(Context->FontCount & (QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK - 1)))
			{
				// D4: non-QOR allocation. New context-font blocks allocated via the font
				// arena (its allocator defaults to TSDefaultAllocator); see shaping/status.md.
				TScontext_font_block *NewBlock = TSPushType(&Context->FontArena, TScontext_font_block);
				if(!NewBlock)
				{
					Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
					return 0;
				}
				std::memset(NewBlock, 0, sizeof(*NewBlock));

				if(NewBlock)
				{
					TScontext_font_block_header *NewBlockHeader = &NewBlock->Header;

					QOR_PP_TS__DLLIST_INSERT_BEFORE(NewBlockHeader, &Context->FontBlockSentinel);

					QOR_PP_TS__FOR(FontIndex, 0, QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK)
					{
						NewBlock->Fonts[FontIndex].Generation = 0;
					}

					LastBlockHeader = NewBlockHeader;
				}
				else
				{
					Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
				}
			}

			if(!Context->Error)
			{
				TScontext_font_block *LastBlock = (TScontext_font_block *)LastBlockHeader;
				size_t NewFontIndex = Context->FontCount++;

				Result = &LastBlock->Fonts[NewFontIndex & (QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK - 1)];
				Result->Lifetime = Lifetime;
				Result->Generation += 1;
				QOR_PP_TS__ZERO_TYPE(&Result->Info);

				*Handle = ((uint32_t)Result->Generation << 16) | (uint32_t)NewFontIndex;
			}
		}

		return Result;
	}

	TScontext_font *TSGetContextFont(TS_shape_context *Context, uint32_t ContextFontHandle)
	{
		TScontext_font *Result = 0;
		if(!Context->Error)
		{
			size_t FontIndex = ContextFontHandle & 0xFFFF;
			if(FontIndex < Context->FontCount)
			{
				size_t RunningIndex = FontIndex;
				TScontext_font_block_header *BlockHeader = Context->FontBlockSentinel.Next;
				while(RunningIndex >= QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK)
				{
					BlockHeader = BlockHeader->Next;
					RunningIndex -= QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK;
				}

				TScontext_font_block *Block = (TScontext_font_block *)BlockHeader;
				TScontext_font *Font = &Block->Fonts[RunningIndex];
				size_t FontGeneration = ContextFontHandle >> 16;

				if(Font->Generation == FontGeneration)
				{
					Result = Font;
				}
			}
		}

		return Result;
	}

	int TSShapeSetFontVariations(TS_shape_context *Context, uint32_t ContextFontHandle, TS_variation *Variations, int VariationCount, TSshape_set_font_variations_flags Flags)
	{
		int Result = 0;
		TScontext_font *ContextFont = TSGetContextFont(Context, ContextFontHandle);

		if(ContextFont)
		{
			int AxisCount;
			TS_GetVariationInfo(ContextFont->Info.Font, &AxisCount, 0);

			if(AxisCount > 0)
			{
				float *VariationVector = ContextFont->Info.VariationVector;

				for(int AxisIndex = 0;
						AxisIndex < AxisCount;
						++AxisIndex)
				{
					TS_variation_axis_info AxisInfo;
					TS_GetVariationAxisInfo(ContextFont->Info.Font, AxisIndex, &AxisInfo);

					float AxisValue = AxisInfo.DefaultValue;
					int Found = 0;

					for(int VariationIndex = 0;
							VariationIndex < VariationCount;
							++VariationIndex)
					{
						TS_variation *Variation = &Variations[VariationIndex];

						if(Variation->Tag == AxisInfo.Tag)
						{
							AxisValue = Variation->Value;
							Result += 1;
							Found = 1;

							break;
						}
					}

					if(Found ||
						(Flags & QOR_PP_TS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET))
					{
						VariationVector[AxisIndex] = AxisValue;
					}
				}

				ContextFont->Info.Flags |= QOR_PP_TS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY;
			}
		}

		return Result;
	}

	int TS_ShapeSetFontVariations(TS_shape_context *Context, uint32_t ContextFontHandle, TS_variation *Variations, int VariationCount)
	{
		return TSShapeSetFontVariations(Context, ContextFontHandle, Variations, VariationCount, 0);
	}

	void TSInitializeContextFont(TS_shape_context *Context, TScontext_font *ContextFont, TS_font *Font)
	{
		QOR_PP_TS_ASSERT(Font->Blob);
		ContextFont->Info.Font = Font;

		int AxisCount;
		TS_GetVariationInfo(Font, &AxisCount, 0);
		// D4: non-QOR allocation. The variation vector allocated via the font arena
		// (its allocator defaults to TSDefaultAllocator); see shaping/status.md.
		ContextFont->Info.VariationVector = TSPushArray(&Context->FontArena, float, AxisCount);
	}

	TS_font *TS_ShapePushFont2(TS_shape_context *Context, TS_font *Font, TS_variation *Variations, int VariationCount, uint32_t *ContextFontHandle_)
	{
		uint32_t ContextFontHandle = 0xFFFF0000u;

		if(!Context->Error && Font && Font->Blob)
		{
			TScontext_font *ContextFont = TSShapePushFont(Context, &ContextFontHandle);

			if(ContextFont)
			{
				TSInitializeContextFont(Context, ContextFont, Font);

				TSShapeSetFontVariations(Context, ContextFontHandle, Variations, VariationCount, QOR_PP_TS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET);
			}
		}

		if(ContextFontHandle_)
		{
			*ContextFontHandle_ = ContextFontHandle;
		}

		return Font;
	}

	TS_font *TS_ShapePushFont(TS_shape_context *Context, TS_font *Font)
	{
		TS_font *Result = TS_ShapePushFont2(Context, Font, 0, 0, 0);
		return Result;
	}

	TS_font *TS_ShapePopFont(TS_shape_context *Context)
	{
		TS_font *Result = 0;

		if(!Context->Error && Context->FontCount)
		{
			TScontext_font_block *Block = (TScontext_font_block *)Context->FontBlockSentinel.Prev;
			size_t BlockFontIndex = (Context->FontCount - 1) & (QOR_PP_TS__CONTEXT_FONTS_PER_BLOCK - 1);
			TScontext_font *Font = &Block->Fonts[BlockFontIndex];
			Result = Font->Info.Font;

			if(!BlockFontIndex)
			{
				// The EndLifetime() call below will also free this font block.
				QOR_PP_TS__DLLIST_REMOVE(&Block->Header);
			}

			TSEndLifetime(&Font->Lifetime);
			Context->FontCount -= 1;
		}

		return Result;
	}

	TS_font *TS_ShapePushFontFromFile2(TS_shape_context *Context, const char *FileName, int FontIndex, TS_variation *Variations, int VariationCount, uint32_t *ContextFontHandle_)
	{
		TS_font *Result = 0;
		uint32_t ContextFontHandle = 0xFFFF0000u;
		TScontext_font *ContextFont = TSShapePushFont(Context, &ContextFontHandle);

		if(ContextFont)
		{
			// D4: non-QOR allocation. The TS_font allocated via the font arena (its
			// allocator defaults to TSDefaultAllocator); see shaping/status.md.
			Result = TSPushType(&Context->FontArena, TS_font);
			if(Result)
			{
				*Result = TS_FontFromFile(FileName, FontIndex, TSArenaAllocator, &Context->FontArena, 0, 0);

				if(!Result->Error)
				{
					TSInitializeContextFont(Context, ContextFont, Result);

					TSShapeSetFontVariations(Context, ContextFontHandle, Variations, VariationCount, QOR_PP_TS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET);
				}
				else
				{
					TS_ShapePopFont(Context);
					Result = 0;
				}
			}
			else
			{
				Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
			}
		}

		if(ContextFontHandle_)
		{
			*ContextFontHandle_ = ContextFontHandle;
		}

		return Result;
	}

	TS_font *TS_ShapePushFontFromFile(TS_shape_context *Context, const char *FileName, int FontIndex)
	{
		TS_font *Result = TS_ShapePushFontFromFile2(Context, FileName, FontIndex, 0, 0, 0);
		return Result;
	}

	TS_font *TS_ShapePushFontFromMemory2(TS_shape_context *Context, void *Memory, int Length, int FontIndex, TS_variation *Variations, int VariationCount, uint32_t */*ContextFontHandle*/_)
	{
		TS_font *Result = 0;
		uint32_t ContextFontHandle = 0xFFFF0000u;

		if(Length > 0)
		{
			TScontext_font *ContextFont = TSShapePushFont(Context, &ContextFontHandle);

			if(ContextFont)
			{
				// D4: non-QOR allocation. The TS_font allocated via the font arena (its
				// allocator defaults to TSDefaultAllocator); see shaping/status.md.
				Result = TSPushType(&Context->FontArena, TS_font);

				if(Result)
				{
					std::memset(Result, 0, sizeof(*Result));

					int ScratchSize, OutputSize;
					TS_load_font_state State = QOR_PP_TS__ZERO;
					TS_load_font_error Error = TS_LoadFont(Result, &State, Memory, Length, FontIndex, &ScratchSize, &OutputSize);
					if(Error == QOR_PP_TS_LOAD_FONT_ERROR_NEED_TO_CREATE_BLOB)
					{
						// D4: non-QOR allocation. The scratch and output blob buffers
						// allocated via the scratch and font arenas (their allocators default
						// to TSDefaultAllocator); see shaping/status.md.
						void *Scratch = TSPushSize(&Context->ScratchArena, (size_t)ScratchSize, 8);
						void *Output = TSPushSize(&Context->FontArena, (size_t)OutputSize, 8);

						Error = TS_PlaceBlob(Result, &State, Scratch, Output);
					}

					if(!Error)
					{
						TSInitializeContextFont(Context, ContextFont, Result);

						TSShapeSetFontVariations(Context, ContextFontHandle, Variations, VariationCount, QOR_PP_TS__SHAPE_SET_FONT_VARIATIONS_FLAG_SET_TO_DEFAULT_IF_NOT_EXPLICITLY_SET);
					}
					else
					{
						TS_ShapePopFont(Context);
						Result = 0;
					}
				}
				else
				{
					Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;
				}
			}
		}

		return Result;
	}

	TS_font *TS_ShapePushFontFromMemory(TS_shape_context *Context, void *Memory, int Length, int FontIndex)
	{
		TS_font *Result = TS_ShapePushFontFromMemory2(Context, Memory, Length, FontIndex, 0, 0, 0);
		return Result;
	}

	TSinterned_context_font_info *TSInternContextFontInfo(TS_shape_context *Context, TScontext_font_info *FontInfo)
	{
		TSinterned_context_font_info *Result = &Context->DummyFontInfo;

		if(FontInfo)
		{
			Result = FontInfo->Interned;

			if(!Result ||
				(FontInfo->Flags & QOR_PP_TS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY))
			{
				int AxisCount;
				TS_GetVariationInfo(FontInfo->Font, &AxisCount, 0);

				// D4: non-QOR allocation. The interned record allocated via the scratch
				// arena (its allocator defaults to TSDefaultAllocator); see shaping/status.md.
				TSinterned_context_font_info *New = TSPushType(&Context->ScratchArena, TSinterned_context_font_info);

				if(New)
				{
					float *VariationVector;

					if(Result &&
						!(FontInfo->Flags & QOR_PP_TS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY))
					{
						VariationVector = Result->VariationVector;
					}
					else
					{
						// D4: non-QOR allocation. The variation vector allocated via the
						// scratch arena (its allocator defaults to TSDefaultAllocator);
						// see shaping/status.md.
						VariationVector = TSPushArray(&Context->ScratchArena, float, AxisCount);

						if(VariationVector)
						{
							std::memcpy(VariationVector, FontInfo->VariationVector, sizeof(*VariationVector) * AxisCount);
						}
						else
						{
							Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

							return 0;
						}
					}

					New->Font = FontInfo->Font;
					New->VariationVector = VariationVector;
					New->VariationVectorNormalized = 0;

					TSmurmur_state Murmur;
					TSMurmurBegin(&Murmur, 0x97978573);
					TSMurmurAbsorb(&Murmur, (uint32_t)(size_t)FontInfo->Font);
					TSMurmurAbsorb(&Murmur, (uint32_t)((size_t)FontInfo->Font >> 32));
					if(VariationVector)
					{
						for(int AxisIndex = 0;
								AxisIndex < AxisCount;
								++AxisIndex)
						{
							typedef union {uint32_t U; float F;} uf;
							uf *Axis = (uf *)&VariationVector[AxisIndex];

							TSMurmurAbsorb(&Murmur, Axis->U);
						}
					}
					New->Hash = TSMurmurFinalize(&Murmur);

					FontInfo->Interned = New;
					FontInfo->Flags &= ~QOR_PP_TS__CONTEXT_FONT_FLAG_VARIATIONS_DIRTY;

					Result = New;
				}
				else
				{
					Context->Error = QOR_PP_TS_SHAPE_ERROR_OUT_OF_MEMORY;

					return 0;
				}
			}
		}

		return Result;
	}

}}//qor::textshaping