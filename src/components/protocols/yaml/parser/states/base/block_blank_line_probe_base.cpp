// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "block_blank_line_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//A run of at most n spaces (spaces only: a tab is not an s-indent space and
//ends the line prefix) then exactly one break; 0 for a wrong indent, a tab,
//a content character, or EOS without a break.
int BlockBlankLineProbeBase::EmptyBlockLineAt(YamlEnv& e, size_t n)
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
        break;
    }
    if(scan > n)
    {
        return 0;
    }
    const int brk = e.BreakLenAt(scan);
    if(brk < 0)
    {
        return e.AtEnd() ? 0 : -1;
    }
    return brk == 0 ? 0 : static_cast<int>(scan + static_cast<size_t>(brk));
}

int BlockBlankLineProbeBase::EmptyBlockLineOffAt(YamlEnv& e, size_t n, size_t off)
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
        break;
    }
    if(scan - off > n)
    {
        return 0;
    }
    const int brk = e.BreakLenAt(scan);
    if(brk < 0)
    {
        return e.AtEnd() ? 0 : -1;
    }
    return brk == 0 ? 0 : static_cast<int>(scan - off + static_cast<size_t>(brk));
}

int BlockBlankLineProbeBase::ScanBlankLinesAt(YamlEnv& e, size_t n, size_t off)
{
    for(;;)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return e.AtEnd() ? static_cast<int>(off) : -1;
        }
        const int len = EmptyBlockLineOffAt(e, n, off);
        if(len < 0)
        {
            return -1;
        }
        if(len == 0)
        {
            return static_cast<int>(off);
        }
        off += static_cast<size_t>(len);
    }
}

int BlockBlankLineProbeBase::ConsumeBlankBlockLine(YamlEnv& e, size_t n, bool feed, std::string* text)
{
    const int len = EmptyBlockLineAt(e, n);
    if(len < 0)
    {
        return -1;
    }
    if(len == 0)
    {
        return 0;
    }
    e.Commit(static_cast<size_t>(len));
    if(feed)
    {
        text->push_back('\n');
    }
    return 1;
}

}}} //qor::protocols::yaml
