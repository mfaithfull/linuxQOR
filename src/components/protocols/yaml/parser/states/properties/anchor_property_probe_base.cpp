// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "anchor_property_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

bool AnchorPropertyProbeBase::AnchorChar(uint32_t cp)
{
    return charclass::ns_char(cp) && !charclass::c_flow_indicator(cp);
}

size_t AnchorPropertyProbeBase::PeekAnchorAt(YamlEnv& e, size_t off, std::string& out)
{
    e.Ensure(off + 1);
    if(e.ViewSize() < off + 1)
    {
        return e.AtEnd() ? 0 : SIZE_MAX;
    }
    if(e.At(off) != 0x26)       //'&'
    {
        return 0;
    }
    const size_t w = RunLenAt(e, off + 1, AnchorChar);
    if(w == SIZE_MAX)
    {
        return SIZE_MAX;
    }
    if(w == 0)
    {
        return 0;       //c-ns-anchor-property requires a nonempty name
    }
    for(size_t i = 0; i < w; ++i)
    {
        YamlEnv::AppendUTF8(out, e.At(off + 1 + i));
    }
    return 1 + w;
}

}}} //qor::protocols::yaml
