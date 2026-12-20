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

// doc: docs/src/qor/essentials/text/shaping/engine/script_shaper.md

#include "src/configuration/configuration.h"

#include "../definitions.h"
#include "../api.h"
#include "../engine/pipeline.h"
#include "../engine/script_shaper.h"

namespace qor{ namespace textshaping{

int kbts__ScriptIsWeak(kbts_script Script)
{
  int Result = (Script == KBTS_SCRIPT_DONT_KNOW) || (Script == KBTS_SCRIPT_DEFAULT) || (Script == KBTS_SCRIPT_DEFAULT2);
  return Result;
}

int kbts__ShaperRtl(kbts_shaper Shaper)
{
  int Result = (Shaper == KBTS_SHAPER_ARABIC) || (Shaper == KBTS_SHAPER_HEBREW);
  return Result;
}

int kbts__ShaperIsComplex(kbts_shaper Shaper)
{
  int Result = Shaper != KBTS_SHAPER_DEFAULT; // @Incomplete?

  return Result;
}

int kbts_ScriptIsComplex(kbts_script Script)
{
  if(Script >= KBTS_SCRIPT_COUNT)
  {
    Script = KBTS_SCRIPT_DONT_KNOW;
  }

  kbts__script_properties *Properties = &kbts__ScriptProperties[Script];
  int Result = kbts__ShaperIsComplex(Properties->Shaper);
  return Result;
}

kbts_direction kbts_ScriptDirection(kbts_script Script)
{
  kbts_direction Result = ((Script == KBTS_SCRIPT_ARABIC) || (Script == KBTS_SCRIPT_HEBREW)) ? KBTS_DIRECTION_RTL : KBTS_DIRECTION_LTR;
  return Result;
}

}}//qor::textshaping