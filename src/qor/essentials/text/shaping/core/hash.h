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

typedef struct kbts__murmur_state
{
  kbts_u32 State;
  kbts_u32 BytesHashed;
} kbts__murmur_state;

void kbts__MurmurBegin(kbts__murmur_state *State, kbts_u32 Seed);

void kbts__MurmurAbsorb(kbts__murmur_state *State, kbts_u32 Value);

kbts_u32 kbts__MurmurFinalize(kbts__murmur_state *State);

kbts_u32 kbts__HashBytes(kbts_u8 *Data, kbts_un Size);

kbts_b32 kbts__BytesEqual(kbts_u8 *A, kbts_u8 *B, kbts_un Size);

}}//qor::textshaping

#endif//QOR_PP_H_TEXT_SHAPING_CORE_HASH
