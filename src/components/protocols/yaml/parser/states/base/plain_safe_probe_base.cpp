// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "plain_safe_probe_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//1 = the item at view offset off is an ns-plain-safe code point for ctx
//(ns-char, and not a flow indicator in the FLOW-IN / FLOW-KEY contexts);
//0 = it is not; -1 = more data needed. Peek-only.
int PlainSafeProbeBase::PlainSafeAt(YamlEnv& e, size_t off, EContext ctx)
{
    e.Ensure(off + 1);
    if(e.ViewSize() < off + 1)
    {
        return e.AtEnd() ? 0 : -1;
    }
    const uint32_t c = e.At(off);
    if(!charclass::ns_char(c))
    {
        return 0;
    }
    if((ctx == EContext::FLOW_IN || ctx == EContext::FLOW_KEY) && charclass::c_flow_indicator(c))
    {
        return 0;
    }
    return 1;
}

//1 = the code point at view offset off starts an ns-plain-char for ctx
//given the lookbehind prevNs (the immediately preceding committed code
//point was an ns-char); 0 = it starts none; -1 = more data needed.
//Mirrors TryPlainChar without consuming.
int PlainSafeProbeBase::StartsPlainChar(YamlEnv& e, size_t off, EContext ctx, bool prevNs)
{
    e.Ensure(off + 1);
    if(e.ViewSize() < off + 1)
    {
        return e.AtEnd() ? 0 : -1;
    }
    const uint32_t c = e.At(off);
    if(charclass::c_comment(c))
    {
        return prevNs ? 1 : 0;   //'#' only folds after an ns-char
    }
    if(charclass::c_mapping_value(c))   //':'
    {
        return PlainSafeAt(e, off + 1, ctx);
    }
    return PlainSafeAt(e, off, ctx);    //':' and '#' handled above
}

//Consumes one ns-plain-char at the view front, appending its code point
//and updating prevNs to whether the consumed code point is an ns-char.
//1 = consumed, 0 = none (nothing consumed), -1 = more data needed.
int PlainSafeProbeBase::TryPlainChar(YamlEnv& e, std::string& out, EContext ctx, bool& prevNs)
{
    const int s = StartsPlainChar(e, 0, ctx, prevNs);
    if(s != 1)
    {
        return s;
    }
    const uint32_t c = e.At(0);
    e.Commit(1);
    YamlEnv::AppendUTF8(out, c);
    prevNs = charclass::ns_char(c);
    return 1;
}

//Greedy in-line plain run ((s-white* ns-plain-char)*). Returns 0 when the
//run is complete, -1 when more data is needed. An inline s-white run is
//appended verbatim only when another ns-plain-char follows on the same
//line; the lookbehind for that following char is then false (a space
//precedes it), so a ' #' run that ends the line is left for the parent's
//separator. A white run that ends the run is never consumed.
int PlainSafeProbeBase::PlainInLineRun(YamlEnv& e, std::string& out, EContext ctx, bool& prevNs)
{
    for(;;)
    {
        const int r = TryPlainChar(e, out, ctx, prevNs);
        if(r == 1)
        {
            continue;
        }
        if(r < 0)
        {
            return -1;
        }
        size_t scan = 0;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(!charclass::s_white(e.At(scan)))
            {
                break;
            }
            ++scan;
        }
        if(scan == 0)
        {
            return 0;
        }
        const int s = StartsPlainChar(e, scan, ctx, false);
        if(s < 0)
        {
            return -1;
        }
        if(s == 0)
        {
            return 0;   //white that ends the run: leave it for the parent
        }
        for(size_t i = 0; i < scan; ++i)
        {
            YamlEnv::AppendUTF8(out, e.At(i));
        }
        e.Commit(scan);
        prevNs = false;   //the last committed code point is now a space
    }
}

}}} //qor::protocols::yaml
