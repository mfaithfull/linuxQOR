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

// doc: docs/src/qor/essentials/text/shaping/engine/glyph_list.md

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_LIST
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_LIST

namespace qor{ namespace textshaping{

	void TSUnbucketGlyph(TS_shape_scratchpad *Scratchpad, TS_glyph *Glyph);

	size_t TSIdLookupListIndex(size_t GlyphId, size_t GlyphCount);

#define QOR_PP_TS__DLLIST_SORT(First, OnePastLast, Member) \
	do \
	{ \
		TS_glyph *DllistSort_First = (First); \
		TS_glyph *DllistSort_OnePastLast = (OnePastLast); \
		TS_glyph *DllistSort_OneBeforeFirst = DllistSort_First->Prev; \
		for(TS_glyph *DllistSort_Forward = DllistSort_First; \
				DllistSort_Forward != DllistSort_OnePastLast; \
				) \
		{ \
			TS_glyph *DllistSort_Next = DllistSort_Forward->Next; \
			size_t DllistSort_Member = DllistSort_Forward->Member; \
			for(TS_glyph *DllistSort_Backward = DllistSort_Forward; \
					DllistSort_Backward->Prev != DllistSort_OneBeforeFirst; \
					) \
			{ \
				if(DllistSort_Backward->Prev->Member > DllistSort_Member) \
				{ \
					QOR_PP_TS__DLLIST_SWAP(DllistSort_Backward, DllistSort_Backward->Prev); \
				} \
				else \
				{ \
					break; \
				} \
			} \
			DllistSort_Forward = DllistSort_Next; \
		} \
	} while(0)

#define QOR_PP_TS__FOR_GLYPH(Storage, GlyphName) \
	for(TS_glyph *GlyphName = (Storage)->GlyphSentinel.Next; \
			GlyphName != (TS_glyph *)&(Storage)->GlyphSentinel; \
			GlyphName = GlyphName->Next)

	void QOR_PP_TS__DLLIST_SWAP(TS_glyph *A, TS_glyph *B);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_LIST