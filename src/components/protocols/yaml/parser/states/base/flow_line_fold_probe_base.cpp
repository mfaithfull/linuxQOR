// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "flow_line_fold_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int FlowLineFoldProbeBase::BlankLineAt(YamlEnv& e, size_t n, size_t off)
{
    size_t scan = off;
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
        if(charclass::s_tab(c) && (scan - off) >= n)
        {
            ++scan;
            continue;
        }
        break;
    }
    const int brk = e.BreakLenAt(scan);
    if(brk < 0)
    {
        return e.AtEnd() ? 0 : -1;
    }
    if(brk == 0)
    {
        return 0;
    }
    return static_cast<int>(scan - off + static_cast<size_t>(brk));
}

int FlowLineFoldProbeBase::CommitBlankLines(YamlEnv& e, size_t n)
{
    const int len = BlankLineAt(e, n, 0);
    if(len < 0)
    {
        return -1;
    }
    if(len == 0)
    {
        return 0;
    }
    e.Commit(static_cast<size_t>(len));
    return 1;
}

//Commits a greedy inline s-white run verbatim into out.
void FlowLineFoldProbeBase::CommitWhiteRunVerbatim(YamlEnv& e, std::string& out)
{
    for(;;)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return;
        }
        if(!charclass::s_white(e.At(0)))
        {
            return;
        }
        YamlEnv::AppendUTF8(out, e.At(0));
        e.Commit(1);
    }
}

int FlowLineFoldProbeBase::PeekFlowBreak(YamlEnv& e, size_t n, size_t& blanks, bool allowEscape)
{
    blanks = 0;
    size_t scan = 0;
    for(;;)
    {
        e.Ensure(scan + 1);
        if(e.ViewSize() < scan + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(scan);
        if(charclass::s_white(c))
        {
            ++scan;
            continue;
        }
        if(allowEscape && c == 0x5C)   //'\'
        {
            e.Ensure(scan + 2);
            if(e.ViewSize() < scan + 2)
            {
                return e.AtEnd() ? 0 : -1;
            }
            const uint32_t nx = e.At(scan + 1);
            return (charclass::b_line_feed(nx) || charclass::b_carriage_return(nx)) ? 1 : 0;
        }
        break;
    }
    const int brk = e.BreakLenAt(scan);
    if(brk < 0)
    {
        return e.AtEnd() ? 0 : -1;
    }
    if(brk == 0)
    {
        return 0;
    }
    size_t off = scan + static_cast<size_t>(brk);
    for(;;)
    {
        const int bl = BlankLineAt(e, n, off);
        if(bl < 0)
        {
            return -1;
        }
        if(bl == 0)
        {
            break;
        }
        ++blanks;
        off += static_cast<size_t>(bl);
    }
    return 2;
}

}}} //qor::protocols::yaml
