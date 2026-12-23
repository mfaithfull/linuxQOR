// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/textproperties.md

#ifndef QOR_PP_H_TEXT_TEXTPROPERTIES
#define QOR_PP_H_TEXT_TEXTPROPERTIES

#include "src/configuration/configuration.h"
#include "src/qor/essentials/text/unicode/scripts_ts.h"
#include "src/qor/essentials/text/unicode/func.h"
#include <vector>

namespace qor{

    //Base-direction guess result (A8). Mirrors qor::textsegment::TS_direction's
    //three values without pulling segment/definitions.h into the public header
    //(decision A8-D2). Contract: textproperties.md.
    enum class text_direction_t
    {
        DONT_KNOW,
        LTR,
        RTL
    };

    //Whole-string script and base-direction detection: the first strong script
    //and first strong direction the break engine reports, stopping once both are
    //known. DONT_KNOW when no strong script/direction is found (empty, CJK/Hangul,
    //punctuation-only). A guess, not a resolver: mono-script/mono-direction input
    //only, first-strong-script wins. Contract: textproperties.md.
    qor_pp_module_interface(QOR_TEXT) void GuessTextProperties(
        qor::unicode::TS_script& script,
        text_direction_t& direction,
        const std::vector<uint32_t>& in);

    //Per-codepoint raw East_Asian_Width (A11): the real six-value property
    //(N/Na/W/F/H/A), not the collapsed 1/2-cell model. out[i] is the width of
    //in[i]; replacement contract, empty in yields empty out. Contract:
    //textproperties.md.
    qor_pp_module_interface(QOR_TEXT) void EastAsianWidths(
        std::vector<qor::unicode::east_asian_width_t>& out,
        const std::vector<uint32_t>& in);

}//qor

#endif//QOR_PP_H_TEXT_TEXTPROPERTIES