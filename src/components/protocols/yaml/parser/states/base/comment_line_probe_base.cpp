// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "comment_line_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int CommentLineProbeBase::CommentLineUnit(YamlEnv& e, size_t& len, size_t& ws)
{
    ws = 0;
    for(;;)
    {
        e.Ensure(ws + 1);
        if(e.ViewSize() < ws + 1)
        {
            if(!e.AtEnd())
            {
                return -1;
            }
            break;
        }
        if(!charclass::s_white(e.At(ws)))
        {
            break;
        }
        ++ws;
    }
    size_t off = ws;
    e.Ensure(off + 1);
    if(e.ViewSize() < off + 1)
    {
        if(!e.AtEnd())
        {
            return -1;
        }
        len = off;      //end-of-input: b-comment empty match
        return 1;
    }
    if(e.At(off) == 0x23)
    {
        size_t k = off + 1;
        for(;;)
        {
            e.Ensure(k + 1);
            if(e.ViewSize() < k + 1)
            {
                if(!e.AtEnd())
                {
                    return -1;
                }
                break;
            }
            if(!charclass::nb_char(e.At(k)))
            {
                break;
            }
            ++k;
        }
        off = k;
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            if(!e.AtEnd())
            {
                return -1;
            }
            len = off;
            return 1;
        }
    }
    const int brk = e.BreakLenAt(off);
    if(brk < 0)
    {
        return -1;
    }
    if(brk == 0)
    {
        return 0;
    }
    len = off + static_cast<size_t>(brk);
    return 1;
}

}}} //qor::protocols::yaml
