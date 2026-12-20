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

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../core/macros.h"
#include "../core/hash.h"

namespace qor{ namespace textshaping{

	void TSMurmurBegin(TSmurmur_state *State, uint32_t Seed)
	{
		State->State = Seed;
		State->BytesHashed = 0;
	}

	void TSMurmurAbsorb(TSmurmur_state *State, uint32_t Value)
	{
		size_t H = State->State;

		size_t K = Value * 0xCC9E2D51;
		K = (((K << 15) | (K >> 17)) * 0x1B873593) & 0xFFFFFFFF;

		size_t HxK = H ^ K;
		H = (((HxK << 13) | (HxK >> 19)) * 5 + 0xE6546B64) & 0xFFFFFFFF;

		State->State = (uint32_t)H;
		State->BytesHashed += 4;
	}

	uint32_t TSMurmurFinalize(TSmurmur_state *State)
	{
		size_t H = State->State;
		size_t L = State->BytesHashed;
		size_t HxL = H ^ L;

		size_t Result = (HxL ^ (HxL >> 16)) * 0x85EBCA6B;
		Result = (Result ^ ((Result & 0xFFFFFFFF) >> 13)) * 0xC2B2AE35;
		Result ^= (Result & 0xFFFFFFFF) >> 16;

		return (uint32_t)Result;
	}

	uint32_t TSHashBytes(uint8_t *Data, size_t Size)
	{
		uint32_t Result = 0x811C9DC5;
		QOR_PP_TS__FOR(ByteIndex, 0, Size)
		{
			Result = (Result ^ Data[ByteIndex]) * 0x01000193;
		}
		Result ^= Result >> 15;
		return Result;
	}

	bool TSBytesEqual(uint8_t *A, uint8_t *B, size_t Size)
	{
		bool Result = 1;
		QOR_PP_TS__FOR(ByteIndex, 0, Size)
		{
			if(A[ByteIndex] != B[ByteIndex])
			{
				Result = 0;
				break;
			}
		}
		return Result;
	}

}}//qor::textshaping