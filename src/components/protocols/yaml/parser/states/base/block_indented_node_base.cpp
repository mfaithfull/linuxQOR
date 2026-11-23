// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "block_indented_node_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int BlockIndentedNodeBase::SameLineProbe(YamlEnv& e, size_t& sp)
{
    sp = 0;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        return K_END;
    }
    if(YamlEnv::IsEol(e.At(0)))
    {
        return K_END;
    }
    if(e.AtCommentStart())
    {
        return K_END;
    }
    for(;;)
    {
        e.Ensure(sp + 1);
        if(sp >= e.ViewSize())
        {
            return e.AtEnd() ? K_END : -1;
        }
        if(!charclass::s_space(e.At(sp)))
        {
            break;
        }
        ++sp;
    }
    if(DashShapeAt(e, sp) == -1)
    {
        return -1;
    }
    if(e.At(sp) == '|' /*c-literal*/)
    {
        return K_LITERAL;
    }
    if(e.At(sp) == '>' /*c-folded*/)
    {
        return K_FOLDED;
    }
    if(charclass::c_tag(e.At(sp)) || charclass::c_anchor(e.At(sp)))
    {
        //Properties at the same-line content start need the block-node
        //property chain when the line ends after them (K_PROPS).
        const int props = PropsOnlyLineAt(e, sp);
        if(props < 0)
        {
            return -1;
        }
        if(props == 1)
        {
            return K_PROPS;
        }
    }
    const int map = MapEntryAt(e, sp);
    if(map < 0)
    {
        return -1;
    }
    if(map == 1)
    {
        return K_MAP;
    }
    if(DashShapeAt(e, sp) == 1)
    {
        return K_SEQ;
    }
    return K_FLOW;
}

int BlockIndentedNodeBase::NextLineProbe(YamlEnv& e, size_t& ind)
{
    const int scan = ScanIndent(e, ind);
    if(scan <= 0)
    {
        return scan == 0 ? N_EOS : -1;
    }
    const size_t off = ind;
    if(e.At(off) == '|' /*c-literal*/)
    {
        return N_LITERAL;
    }
    if(e.At(off) == '>' /*c-folded*/)
    {
        return N_FOLDED;
    }
    if(charclass::c_tag(e.At(off)) || charclass::c_anchor(e.At(off)))
    {
        return N_PROP;
    }
    const int dash = DashShapeAt(e, off);
    if(dash < 0)
    {
        return -1;
    }
    if(dash == 1)
    {
        return N_SEQ;
    }
    const int map = MapEntryAt(e, off);
    if(map < 0)
    {
        return -1;
    }
    if(map == 1)
    {
        return N_MAP;
    }
    return N_FLOW;
}

int BlockIndentedNodeBase::PropertyStartAt(YamlEnv& e)
{
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        return 0;
    }
    return (charclass::c_tag(e.At(0)) || charclass::c_anchor(e.At(0))) ? 1 : 0;
}

int BlockIndentedNodeBase::PropsLineEnds(YamlEnv& e, size_t& ws)
{
    ws = 0;
    for(;;)
    {
        e.Ensure(ws + 1);
        if(ws >= e.ViewSize())
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(!charclass::s_space(e.At(ws)))
        {
            break;
        }
        ++ws;
    }
    const uint32_t c = e.At(ws);
    return (YamlEnv::IsEol(c) || charclass::c_comment(c)) ? 0 : 1;
}

}}} //qor::protocols::yaml
