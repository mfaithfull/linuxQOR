// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/properties/tag/c_ns_properties.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "c_ns_properties.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //s-separate(n,c) probe, single-user in this TU. Derived from
    //CharRunProbeBase for the run scanner; c_ns_properties itself takes
    //the two property probe bases and must not lean on that name.
    struct PropertySeparateProbe : CharRunProbeBase
    {
        static size_t ProbeSeparateToProperty(YamlEnv& e, size_t off, size_t n, EContext ctx);
    };
}//anonymous namespace

//s-separate(n,c) peeked from view offset off, matched only far enough to
//find a property start ('!' or '&'): the inline branch needs a nonempty
//s-white run (except in the cross-line branch's line prefixes); the
//cross-line branch takes an optional comment and every following
//comment/blank line, then exactly n leading spaces plus optional flow
//white. Returns the absolute offset of the property start, 0 = no
//separator-to-property match, SIZE_MAX = more data needed.
size_t PropertySeparateProbe::ProbeSeparateToProperty(YamlEnv& e, size_t off, size_t n, EContext ctx)
{
    const bool keyCtx = ctx == EContext::BLOCK_KEY || ctx == EContext::FLOW_KEY;
    const size_t ws = RunLenAt(e, off, charclass::s_white);
    if(ws == SIZE_MAX)
    {
        return SIZE_MAX;
    }
    size_t k = off + ws;
    e.Ensure(k + 1);
    if(e.ViewSize() < k + 1)
    {
        return e.AtEnd() ? 0 : SIZE_MAX;
    }
    if(!keyCtx && (e.At(k) == 0x23 || e.BreakLenAt(k) > 0))   //'#' or a break
    {
        for(;;)
        {
            int bl = e.BreakLenAt(k);
            if(bl < 0)
            {
                return SIZE_MAX;
            }
            if(bl == 0)
            {
                if(e.At(k) != 0x23)
                {
                    return 0;
                }
                const size_t nb = RunLenAt(e, k, charclass::nb_char);
                if(nb == SIZE_MAX)
                {
                    return SIZE_MAX;
                }
                k += nb;
                bl = e.BreakLenAt(k);
                if(bl < 0)
                {
                    return e.AtEnd() ? 0 : SIZE_MAX;   //comment ran into EOS: no property
                }
                if(bl == 0)
                {
                    return 0;       //non-break stop (BOM/control): no property
                }
            }
            k += bl;
            //s-flow-line-prefix(n): measure the leading space run before
            //consuming the line's white, else the indent check sees 0.
            const size_t sp = RunLenAt(e, k, charclass::s_space);
            if(sp == SIZE_MAX)
            {
                return SIZE_MAX;
            }
            const size_t w2 = RunLenAt(e, k, charclass::s_white);
            if(w2 == SIZE_MAX)
            {
                return SIZE_MAX;
            }
            const size_t p = k + w2;
            e.Ensure(p + 1);
            if(e.ViewSize() < p + 1)
            {
                return e.AtEnd() ? 0 : SIZE_MAX;
            }
            const uint32_t c = e.At(p);
            if(charclass::b_break(c) || c == 0x23)
            {
                continue;   //blank or comment line
            }
            if(sp < n)
            {
                return 0;   //s-flow-line-prefix(n) needs n leading spaces
            }
            k += n;         //content line: skip the indent, keep the rest
            break;
        }
        const size_t w3 = RunLenAt(e, k, charclass::s_white);
        if(w3 == SIZE_MAX)
        {
            return SIZE_MAX;
        }
        k += w3;
    }
    else if(ws == 0)
    {
        return 0;       //s-separate-in-line needs s-white+
    }
    e.Ensure(k + 1);
    if(e.ViewSize() < k + 1)
    {
        return e.AtEnd() ? 0 : SIZE_MAX;
    }
    const uint32_t c = e.At(k);
    if(c == 0x21 || c == 0x26)     //'!' or '&'
    {
        return k;
    }
    return 0;
}

//---- c-ns-properties ----

c_ns_properties::c_ns_properties(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

c_ns_properties::~c_ns_properties() noexcept = default;

void c_ns_properties::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-ns-properties ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t c = e.At(0);
    std::string tag, anchor;
    size_t total = 0;
    if(c == 0x26)       //'&'
    {
        const size_t a = PeekAnchorAt(e, 0, anchor);
        if(a == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(a == 0)
        {
            throw Serious("yaml grammar: c-ns-properties expected an anchor property");
        }
        total = a;
        const size_t sep = PropertySeparateProbe::ProbeSeparateToProperty(e, total, m_n, m_ctx);
        if(sep == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(sep > 0)
        {
            const size_t t = PeekTagAt(e, sep, tag);
            if(t == SIZE_MAX)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(t == 0)
            {
                throw Serious("yaml grammar: c-ns-properties expected a tag after the separator");
            }
            total = sep + t;
        }
    }
    else if(c == 0x21)      //'!'
    {
        const size_t t = PeekTagAt(e, 0, tag);
        if(t == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(t == 0)
        {
            throw Serious("yaml grammar: c-ns-properties expected a tag property");
        }
        total = t;
        const size_t sep = PropertySeparateProbe::ProbeSeparateToProperty(e, total, m_n, m_ctx);
        if(sep == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(sep > 0)
        {
            const size_t a = PeekAnchorAt(e, sep, anchor);
            if(a == SIZE_MAX)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(a == 0)
            {
                throw Serious("yaml grammar: c-ns-properties expected an anchor after the separator");
            }
            total = sep + a;
        }
    }
    else
    {
        throw Serious("yaml grammar: c-ns-properties expected '!' or '&'");
    }
    e.Commit(total);
    if(!tag.empty())
    {
        m_env->m_props.m_tag = tag;
    }
    if(!anchor.empty())
    {
        m_env->m_props.m_anchor = anchor;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
