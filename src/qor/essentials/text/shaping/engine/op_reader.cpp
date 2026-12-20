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

// doc: docs/src/qor/essentials/text/shaping/engine/op_reader.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../core/macros.h"
#include "../engine/pipeline.h"
#include "../core/types.h"
#include "../engine/op_reader.h"

namespace qor{ namespace textshaping{

kbts_b32 kbts__ReadOp(kbts_shape_scratchpad *Scratchpad, kbts__op_kind End)
{
  KBTS_INSTRUMENT_FUNCTION_BEGIN;
  kbts_b32 Result = 0;
  kbts_shape_config *Config = Scratchpad->Config;

  if(Config)
  {
    kbts__op_list *OpList = &Config->OpList;

    if(Scratchpad->Ip < OpList->OpCount)
    {
      kbts__op_kind Kind = OpList->Ops[Scratchpad->Ip++];

      // @Cleanup
      if((Kind == KBTS__OP_KIND_GSUB_FEATURES_WITH_USER) ||
         (Kind == KBTS__OP_KIND_GSUB_FEATURES) ||
         (Kind == KBTS__OP_KIND_GPOS_FEATURES))
      {
        Scratchpad->FeatureStagesRead += 1;

        if(Kind == KBTS__OP_KIND_GSUB_FEATURES_WITH_USER)
        {
          Kind = KBTS__OP_KIND_GSUB_FEATURES;
        }
      }

      Scratchpad->OpKind = Kind;
      Result = (Kind != End);
    }
  }

  KBTS_INSTRUMENT_FUNCTION_END;
  return Result;
}

}}//qor::textshaping