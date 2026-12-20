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

// doc: docs/src/qor/essentials/text/shaping/core/hash.md

#ifndef QOR_PP_H_TEXT_SHAPING_CORE_HASH
#define QOR_PP_H_TEXT_SHAPING_CORE_HASH

namespace qor{ namespace textshaping{

	typedef struct TSmurmur_state
	{
		uint32_t State;
		uint32_t BytesHashed;
	} TSmurmur_state;

	void TSMurmurBegin(TSmurmur_state *State, uint32_t Seed);

	void TSMurmurAbsorb(TSmurmur_state *State, uint32_t Value);

	uint32_t TSMurmurFinalize(TSmurmur_state *State);

	uint32_t TSHashBytes(uint8_t *Data, size_t Size);

	bool TSBytesEqual(uint8_t *A, uint8_t *B, size_t Size);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_CORE_HASH
