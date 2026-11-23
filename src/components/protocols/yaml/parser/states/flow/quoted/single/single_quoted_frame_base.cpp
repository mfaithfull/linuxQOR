// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "single_quoted_frame_base.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int SingleQuotedFrameBase::StartsSingleChar(YamlEnv& e, size_t off, bool allowWhite)
{
    e.Ensure(off + 1);
    if(e.ViewSize() < off + 1)
    {
        return e.AtEnd() ? 0 : -1;
    }
    const uint32_t c = e.At(off);
    if(c == 0x27)   //'\''
    {
        e.Ensure(off + 2);
        if(e.ViewSize() < off + 2)
        {
            return e.AtEnd() ? 0 : -1;
        }
        return e.At(off + 1) == 0x27 ? 1 : 0;
    }
    if(!charclass::nb_json(c))
    {
        return 0;
    }
    if(!allowWhite && charclass::s_white(c))
    {
        return 0;
    }
    return 1;
}

int SingleQuotedFrameBase::TrySingleChar(YamlEnv& e, std::string& out, bool allowWhite)
{
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        return e.AtEnd() ? 0 : -1;
    }
    const uint32_t c = e.At(0);
    if(c == 0x27)   //'\''
    {
        e.Ensure(2);
        if(e.ViewSize() < 2)
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(e.At(1) != 0x27)
        {
            return 0;
        }
        e.Commit(2);
        out.push_back('\'');
        return 1;
    }
    if(!charclass::nb_json(c))
    {
        return 0;
    }
    if(!allowWhite && charclass::s_white(c))
    {
        return 0;
    }
    e.Commit(1);
    YamlEnv::AppendUTF8(out, c);
    return 1;
}

}}} //qor::protocols::yaml
