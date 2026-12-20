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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_storage_ops.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../font/ttf_tables.h"
#include "../font/ttf_unpack.h"
#include "../font/ttf_byteswap.h"
#include "../font/ttf_byteswap_tables.h"
#include "../engine/glyph_list.h"
#include "../core/allocator.h"
#include "../engine/glyph_storage_ops.h"

namespace qor{ namespace textshaping{

	TS_glyph *TSInsertGlyph(TS_glyph_storage *Storage, TS_glyph *Anchor, int InsertBeforeAnchor, TS_glyph *BaseGlyph)
	{
		TS_glyph *Result = Storage->FreeGlyphSentinel.Next;

		if(Result != &Storage->FreeGlyphSentinel)
		{
			QOR_PP_TS__DLLIST_REMOVE(Result);
		}
		else
		{
			// D4: non-QOR allocation. Glyphs pushed from the storage arena (its
			// allocator defaults to TSDefaultAllocator); see shaping/status.md.
			Result = TSPushType(&Storage->Arena, TS_glyph);
		}

		if(Result)
		{
			if(BaseGlyph)
			{
				*Result = *BaseGlyph;

				// No matter what, clear bucketing information on new glyphs.
				Result->Bucketed = 0;
			}

			if(InsertBeforeAnchor)
			{
				Result->Next = Anchor;
				Result->Prev = Anchor->Prev;
			}
			else
			{
				Result->Prev = Anchor;
				Result->Next = Anchor->Next;
			}

			Result->Prev->Next = Result->Next->Prev = Result;
		}
		else
		{
			Storage->Error = 1;
		}

		return Result;
	}
	TS_glyph *TSInsertGlyphBefore(TS_glyph_storage *Storage, TS_glyph *Anchor, TS_glyph *BaseGlyph)
	{
		TS_glyph *Result = TSInsertGlyph(Storage, Anchor, 1, BaseGlyph);
		return Result;
	}
	TS_glyph *TSInsertGlyphAfter(TS_glyph_storage *Storage, TS_glyph *Anchor, TS_glyph *BaseGlyph)
	{
		TS_glyph *Result = TSInsertGlyph(Storage, Anchor, 0, BaseGlyph);
		return Result;
	}

	TS_glyph *TSFreeGlyph(TS_shape_scratchpad *Scratchpad, TS_glyph_storage *Storage, TS_glyph *Glyph)
	{
		if(Glyph == Scratchpad->LookupOnePastLastGlyph)
		{
			Scratchpad->LookupOnePastLastGlyph = Glyph->Next;
		}
		if(Glyph == Scratchpad->Cluster.SentinelPrev)
		{
			Scratchpad->Cluster.SentinelPrev = Glyph->Prev;
		}
		if(Glyph == Scratchpad->Cluster.SentinelNext)
		{
			Scratchpad->Cluster.SentinelNext = Glyph->Next;
		}

		TSUnbucketGlyph(Scratchpad, Glyph);

		QOR_PP_TS__DLLIST_REMOVE(Glyph);
		QOR_PP_TS__DLLIST_INSERT_BEFORE(Glyph, (TS_glyph *)&Storage->FreeGlyphSentinel);

		return Glyph;
	}

	TS_glyph *TSSetGlyphPreserveLinksAndUserId(TS_glyph *Dest, TS_glyph *Source)
	{
		TS_glyph *Prev = Dest->Prev;
		TS_glyph *Next = Dest->Next;
		int UserId = Dest->UserIdOrCodepointIndex;

		*Dest = *Source;

		Dest->Prev = Prev;
		Dest->Next = Next;
		Dest->UserIdOrCodepointIndex = UserId;

		return Dest;
	}

}}//qor::textshaping