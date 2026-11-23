// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "indent_shape_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int IndentShapeProbeBase::ScanIndent(YamlEnv& e, size_t& spaces)
{
    spaces = 0;
    for(;;)
    {
        e.Ensure(spaces + 1);
        if(spaces >= e.ViewSize())
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(!charclass::s_space(e.At(spaces)))
        {
            return 1;
        }
        ++spaces;
    }
}

int IndentShapeProbeBase::MapEntryAt(YamlEnv& e, size_t off)
{
    return e.PeekKeyColon(off);
}

int IndentShapeProbeBase::PropsOnlyLineAt(YamlEnv& e, size_t off)
{
    size_t p = off;
    for(int tok = 0; tok < 2; ++tok)
    {
        e.Ensure(p + 1);
        if(p >= e.ViewSize())
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t lead = e.At(p);
        if(!charclass::c_tag(lead) && !charclass::c_anchor(lead))
        {
            return 0;
        }
        ++p;
        for(;;)
        {
            e.Ensure(p + 1);
            if(p >= e.ViewSize())
            {
                return e.AtEnd() ? 1 : -1;
            }
            const uint32_t t = e.At(p);
            if(YamlEnv::IsSpace(t) || YamlEnv::IsEol(t) || charclass::c_comment(t))
            {
                break;
            }
            ++p;
        }
        for(;;)
        {
            e.Ensure(p + 1);
            if(p >= e.ViewSize())
            {
                return e.AtEnd() ? 1 : -1;
            }
            if(!charclass::s_space(e.At(p)))
            {
                break;
            }
            ++p;
        }
        e.Ensure(p + 1);
        if(p >= e.ViewSize())
        {
            return e.AtEnd() ? 1 : -1;
        }
        const uint32_t nx = e.At(p);
        if(YamlEnv::IsEol(nx) || charclass::c_comment(nx))
        {
            return 1;
        }
    }
    return 0;
}

}}} //qor::protocols::yaml
