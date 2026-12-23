// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/textproperties.md

#include "src/configuration/configuration.h"
#include <vector>
#include "src/qor/essentials/text/unicode/ucdfunctions.h"
#include "src/qor/essentials/text/segment/interface/shape_breaking.h"
#include "textproperties.h"

namespace qor{

    void GuessTextProperties(
        qor::unicode::TS_script& script,
        text_direction_t& direction,
        const std::vector<uint32_t>& in)
    {
        script = qor::unicode::QOR_PP_TS_SCRIPT_DONT_KNOW;
        direction = text_direction_t::DONT_KNOW;

        if(in.empty())
        {
            return;
        }

        //The guesser (qor_textsegment) runs the break engine and takes the first
        //script break and the first direction break, stopping once both are known
        //(segment/text_properties.cpp), so the call is O(prefix), not O(n). It is
        //a guess for mono-script/mono-direction input: a mixed-script string
        //reports only its first strong script. The UTF-32 entry idiom mirrors the
        //segmentation drivers (segmentation.cpp).
        qor::textsegment::TS_direction engineDirection = qor::textsegment::QOR_PP_TS_DIRECTION_DONT_KNOW;
        qor::textsegment::TS_script engineScript = qor::unicode::QOR_PP_TS_SCRIPT_DONT_KNOW;
        qor::textsegment::ShapeBreaking::GuessTextPropertiesUtf32(
            reinterpret_cast<const int*>(in.data()), static_cast<int>(in.size()),
            &engineDirection, &engineScript);

        script = engineScript;

        //Map the engine's TS_direction onto the local three-value enum so the
        //public header does not pull in segment/definitions.h (decision A8-D2).
        switch(engineDirection)
        {
        case qor::textsegment::QOR_PP_TS_DIRECTION_LTR:
            direction = text_direction_t::LTR;
            break;
        case qor::textsegment::QOR_PP_TS_DIRECTION_RTL:
            direction = text_direction_t::RTL;
            break;
        default:
            direction = text_direction_t::DONT_KNOW;
            break;
        }
    }

    void EastAsianWidths(
        std::vector<qor::unicode::east_asian_width_t>& out,
        const std::vector<uint32_t>& in)
    {
        out.clear();

        if(in.empty())
        {
            return;
        }

        //Raw East_Asian_Width per codepoint via the property table (the same
        //UCDFunctions idiom IsWordToken uses). The ucd_ea ordinals are 0..5
        //(A, F, H, N, Na, W - probe-pinned, qor_text_plan_9); an out-of-range
        //ordinal falls back to N, consistent with UAX #11's "not listed => N".
        qor::unicode::UCDFunctions funcs;
        out.reserve(in.size());
        for(const uint32_t codepoint : in)
        {
            const uint32_t ordinal = funcs.property(
                codepoint, qor::unicode::unicode_property_t::EAST_ASIAN_WIDTH);
            const qor::unicode::east_asian_width_t width = (ordinal <= 5u)
                ? static_cast<qor::unicode::east_asian_width_t>(ordinal)
                : qor::unicode::east_asian_width_t::NEUTRAL;
            out.push_back(width);
        }
    }

}//qor