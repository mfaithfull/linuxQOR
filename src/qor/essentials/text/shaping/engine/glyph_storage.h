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

#ifndef QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE
#define QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE

namespace qor{ namespace textshaping{

	extern TSop_list *TSShaperOpLists[QOR_PP_TS_SHAPER_COUNT];

	struct TSgsub_frame
	{
		TS_glyph *InputGlyph;
		// This isn't really an index into anything, per se.
		// It is just an offset that allows reordering for ShapeState->LookupOnePastLastGlyph.
		uint32_t StartIndex;

		uint16_t LookupIndex;
		uint16_t SubtableIndex;

		// Defined for nested lookups.
		TSsequence_lookup_record *Records;
		uint16_t RecordCount;
		uint16_t RecordIndex;
	};

	struct TSpointer_bump_allocator
	{
		size_t At;
	};

	TSpointer_bump_allocator TSPointerBumpAllocator(void *Pointer);

	void *TSPointerPush(TSpointer_bump_allocator *Alloc, size_t Size, size_t Align);

#define TSPointerPushType(Pointer, Type) (Type *)TSPointerPush((Pointer), sizeof(Type), std::alignment_of<Type>::value)
#define TSPointerPushArray(Pointer, Type, Count) (Type *)TSPointerPush((Pointer), sizeof(Type) * (Count), std::alignment_of<Type>::value)

	size_t TSGsubSequentialLookupCount(TS_shape_config *Config);

	size_t TSSequentialLookupCount(TS_shape_config *Config);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_ENGINE_GLYPH_STORAGE