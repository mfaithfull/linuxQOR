// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "flow_property_ahead_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//Skips one property token at view offset i: a '!' or '&', its name token
//(stopping at s-white, b-non-content, or a flow indicator, like the env's
//name readers) and the inline s-white that follows it. 1 = a token was
//skipped and i now points at the code point after it (the caller inspects
//it, including any line break behind the token), 0 = no token at i (i
//unchanged), -1 = the view ran out (the caller classifies via e.AtEnd()).
//Peek-only, nothing consumed.
int FlowPropertyAheadProbeBase::SkipPropertyToken(YamlEnv& e, size_t& i)
{
    e.Ensure(i + 1);
    if(i >= e.ViewSize())
    {
        return -1;
    }
    const uint32_t c = e.At(i);
    if(!(charclass::c_tag(c) || charclass::c_anchor(c)))
    {
        return 0;
    }
    ++i;
    for(;;)
    {
        e.Ensure(i + 1);
        if(i >= e.ViewSize())
        {
            return -1;
        }
        const uint32_t n = e.At(i);
        if(charclass::s_white(n) || charclass::b_non_content(n)
            || charclass::c_flow_indicator(n))
        {
            break;
        }
        ++i;
    }
    for(;;)
    {
        e.Ensure(i + 1);
        if(i >= e.ViewSize())
        {
            return -1;
        }
        if(!charclass::s_white(e.At(i)))
        {
            break;
        }
        ++i;
    }
    return 1;
}

//Implicit-entry branch selector (lookahead only, D2): 0 = the empty-key
//entry (':' at the front), 1 = the JSON key entry (a JSON content start,
//directly or behind the properties), 2 = the YAML key entry, -1 = the
//view ran out before the decision. The properties scan skips the tag
//and anchor name tokens (white/break/flow-indicator stop set, like the
//env's name readers) then classifies the content they prefix.
int FlowPropertyAheadProbeBase::ImplicitEntryBranch(YamlEnv& e)
{
    if(charclass::c_mapping_value(e.At(0)))
    {
        return 0;
    }
    if(JsonStartAt(e) == 1)
    {
        return 1;
    }
    if(PropertiesStartAt(e) != 1)
    {
        return 2;
    }
    size_t i = 0;
    for(int props = 0; props < 2; ++props)
    {
        const int r = SkipPropertyToken(e, i);
        if(r < 0)
        {
            return e.AtEnd() ? 2 : -1;
        }
        if(r == 0)
        {
            break;
        }
    }
    e.Ensure(i + 1);
    if(i >= e.ViewSize())
    {
        return e.AtEnd() ? 2 : -1;
    }
    const uint32_t c = e.At(i);
    if(charclass::c_sequence_start(c) || charclass::c_mapping_start(c)
        || charclass::c_single_quote(c) || charclass::c_double_quote(c))
    {
        return 1;
    }
    return 2;
}

}}} //qor::protocols::yaml
