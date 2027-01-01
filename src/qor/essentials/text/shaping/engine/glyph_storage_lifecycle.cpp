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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_storage_lifecycle.md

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
#include "../engine/lookup_filter.h"
#include "../core/allocator.h"
#include "../engine/glyph_storage_ops.h"
#include "../engine/glyph_storage_lifecycle.h"

namespace qor{ namespace textshaping{

	void TSEnsureGlyphStorageInitialized(TS_glyph_storage *Storage)
	{
		if(!Storage->GlyphSentinel.Next)
		{
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Storage->GlyphSentinel);
			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Storage->FreeGlyphSentinel);
		}
	}

	int TS_InitializeGlyphStorage(TS_glyph_storage *Storage, TS_allocator_function *Allocator, void *AllocatorData)
	{
		int Result = 0;

		if(Storage)
		{
			Result = 1;
			std::memset(Storage, 0, sizeof(*Storage));

			Storage->Arena.Allocator = Allocator;
			Storage->Arena.AllocatorData = AllocatorData;
		}

		return Result;
	}

	int TS_InitializeGlyphStorageFixedMemory(TS_glyph_storage *Storage, void *Memory, int MemorySize)
	{
		int Result = 0;

		if(Storage &&
			(MemorySize > 0))
		{
			std::memset(Storage, 0, sizeof(*Storage));

			Result = TSInitializeFixedMemoryArena(&Storage->Arena, Memory, (size_t)MemorySize);
		}

		return Result;
	}

	TS_glyph_iterator TS_ActiveGlyphIterator(TS_glyph_storage *Storage)
	{
		TS_glyph_iterator Result = QOR_PP_TS__ZERO;

		if(Storage && !Storage->Error)
		{
			TSEnsureGlyphStorageInitialized(Storage);

			Result.GlyphStorage = Storage;
			Result.CurrentGlyph = Storage->GlyphSentinel.Next;
		}

		return Result;
	}

	void TS_ClearActiveGlyphs(TS_glyph_storage *Storage)
	{
		if(!Storage->Error)
		{
			TSEnsureGlyphStorageInitialized(Storage);

			TS_glyph *First = Storage->GlyphSentinel.Next;
			TS_glyph *Last = Storage->GlyphSentinel.Prev;

			if(TSGlyphIsValid(Storage, First))
			{
				// Free all previous glyphs.
				First->Prev = Storage->FreeGlyphSentinel.Prev;
				Last->Next = &Storage->FreeGlyphSentinel;
				First->Prev->Next = First;
				Last->Next->Prev = Last;
			}

			QOR_PP_TS__DLLIST_SENTINEL_INIT(&Storage->GlyphSentinel);
		}
	}

	void TS_FreeAllGlyphs(TS_glyph_storage *Storage)
	{
		TSFreeArena(&Storage->Arena);

		QOR_PP_TS__DLLIST_SENTINEL_INIT(&Storage->GlyphSentinel);
		QOR_PP_TS__DLLIST_SENTINEL_INIT(&Storage->FreeGlyphSentinel);
	}

	TS_glyph *TS_PushGlyph(TS_glyph_storage *Storage, TS_font *Font, int Codepoint, TS_glyph_config *Config, int UserId)
	{
		TS_glyph *Result = 0;

		if(!Storage->Error)
		{
			TSEnsureGlyphStorageInitialized(Storage);

			TS_glyph Template = QOR_PP_TS__ZERO;
			if(Font)
			{
				Template = TS_CodepointToGlyph(Font, Codepoint, Config, UserId);
			}
			else
			{
				Template.Codepoint = (uint32_t)Codepoint;
				Template.Config = Config;
				// We do not want to use the template's UserId here, because it is just a bag of properties!
				// We want to keep the original UserId.
			}

			Result = TSInsertGlyphBefore(Storage, &Storage->GlyphSentinel, &Template);
		}

		return Result;
	}

	int TS_GlyphIteratorIsValid(TS_glyph_iterator *It)
	{
		int Result = It->CurrentGlyph && TSGlyphIsValid(It->GlyphStorage, It->CurrentGlyph);
		return Result;
	}

	int TS_GlyphIteratorNext(TS_glyph_iterator *It, TS_glyph **Glyph)
	{
		int Result = 0;
		TS_glyph *CurrentGlyph = It->CurrentGlyph;

		if(TS_GlyphIteratorIsValid(It))
		{
			*Glyph = CurrentGlyph;

			Result = 1;
			It->CurrentGlyph = CurrentGlyph->Next;
		}

		return Result;
	}

}}//qor::textshaping