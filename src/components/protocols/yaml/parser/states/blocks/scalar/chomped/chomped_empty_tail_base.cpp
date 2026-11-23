// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "chomped_empty_tail_base.h"
#include "../../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//No AtEnd() guard before the star: view lookahead may still hold a break at
//EOS, and EmptyBlockLineAt resolves the starved/EOS case itself.
int ChompedEmptyTailBase::EmptyTailPhase(YamlEnv& e, size_t n, bool feed)
{
    for(;;)
    {
        const int len = EmptyBlockLineAt(e, n);
        if(len < 0)
        {
            return -1;
        }
        if(len == 0)
        {
            break;
        }
        //s-indent-less-or-equal(n) b-non-content as one unit; the line feed
        //is contributed only by the KEEP-mode shape.
        e.Commit(static_cast<size_t>(len));
        if(feed)
        {
            m_text->push_back('\n');
        }
    }
    if(e.AtEnd())
    {
        return 0;
    }
    return TrailCommentStartAt(e, n);
}

int ChompedEmptyTailBase::TrailCommentStartAt(YamlEnv& e, size_t n)
{
    size_t scan = 0;
    for(;;)
    {
        e.Ensure(scan + 1);
        if(e.ViewSize() < scan + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(scan);
        if(charclass::s_space(c))
        {
            ++scan;
            continue;
        }
        return (c == 0x23 && scan < n) ? 1 : 0;
    }
}

int ChompedEmptyTailBase::CommentLineAt(YamlEnv& e)
{
    size_t scan = 0;
    for(;;)
    {
        e.Ensure(scan + 1);
        if(e.ViewSize() < scan + 1)
        {
            return e.AtEnd() ? 1 : -1;
        }
        const uint32_t c = e.At(scan);
        if(charclass::s_white(c))
        {
            ++scan;
            continue;
        }
        if(c == 0x23)   //'#'
        {
            return 1;
        }
        const int brk = e.BreakLenAt(scan);
        if(brk < 0)
        {
            return e.AtEnd() ? 1 : -1;
        }
        return brk > 0 ? 1 : 0;
    }
}

}}} //qor::protocols::yaml
