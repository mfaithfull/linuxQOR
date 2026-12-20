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

// doc: docs/src/qor/essentials/text/shaping/core/macros.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../core/macros.h"

namespace qor{ namespace textshaping{

#ifndef TSByteSwap16
	uint16_t TSByteSwap16(uint16_t X)
	{
		uint16_t Result = (uint16_t)((X >> 8) | (X << 8));
		return Result;
	}

	uint32_t TSByteSwap32(uint32_t X)
	{
		uint32_t Result = (X >> 24) |
											((X & 0xFF0000) >> 8) |
											((X & 0xFF00) << 8) |
											((X & 0xFF) << 24);
		return Result;
	}

	size_t TSPopCount32(uint32_t X)
	{
		size_t Result = 0;
		while(X)
		{
			Result += (X & 1);
			X >>= 1;
		}
		return Result;
	}
#endif

#ifndef TSRound32
	int32_t TSRound32(float X)
	{
		int Result = (int)X;
		float ResultF = (float)Result;
		if((ResultF != X) && (X < 0))
		{
			Result -= 1;
			ResultF -= 1;
		}

		// When the fractional part == 0.5f, round towards +infinity.
		if((X - ResultF) >= 0.5f)
		{
			Result += 1;
		}

		return Result;
	}
#endif

#ifndef TSFloor32
	int32_t TSFloor32(float X)
	{
		int Result = (int)X;
		float ResultF = (float)Result;
		if((ResultF != X) && (X < 0))
		{
			Result -= 1;
		}

		return Result;
	}
#endif

#ifndef TSMsbPositionOrZero32

	uint32_t TSMsbPositionOrZero32(uint32_t X)
	{
		uint32_t Result = 0;
		while(X >>= 1)
		{
			++Result;
		}
		return Result;
	}

	uint32_t TSLsbPositionOrBitWidth32(uint32_t X)
	{
		uint32_t Result = 32;
		if(X)
		{
			Result = 0;
			while(!(X & 1))
			{
				X >>= 1;
				++Result;
			}
		}
		return Result;
	}
#endif

}}//qor::textshaping