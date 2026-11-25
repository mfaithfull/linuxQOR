// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/plain/line/ns_plain_multi_line.md

#include "src/configuration/configuration.h"

#include "ns_plain_multi_line.h"
#include "../../../wire.h"
#include "../../../../charclass.h"
#include "ns_plain_one_line.h"
#include "s_ns_plain_next_line.h"

namespace qor { namespace protocols { namespace yaml {

ns_plain_multi_line::ns_plain_multi_line(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), TextAccumulatorBase(text), m_env(env), m_n(n), m_ctx(ctx), m_prevNs(prevNs)
{
    WireRun(*this, &ns_plain_multi_line::Run);
}

ns_plain_multi_line::~ns_plain_multi_line() noexcept = default;

int ns_plain_multi_line::PlainContinuesNextLine(YamlEnv& e, size_t n, EContext ctx)
{
    size_t scan = 0;
    for(;;)
    {
        e.Ensure(scan + 1);
        if(e.ViewSize() < scan + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(charclass::s_white(e.At(scan)))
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
        off += static_cast<size_t>(bl);
    }
    //c-forbidden: a line whose first three code points are a document
    //marker followed by s-white, b-char or EOS cannot be plain content
    //(section 9); the plain scalar ends before it. A short line at EOS
    //is not a complete marker and falls through.
    e.Ensure(off + 3);
    if(e.ViewSize() > off + 2)
    {
        const bool marker =
            (e.At(off) == 0x2D /*'-'*/ && e.At(off + 1) == 0x2D && e.At(off + 2) == 0x2D) ||
            (e.At(off) == 0x2E /*'.'*/ && e.At(off + 1) == 0x2E && e.At(off + 2) == 0x2E);
        if(marker)
        {
            e.Ensure(off + 4);
            if(e.ViewSize() < off + 4)
            {
                return e.AtEnd() ? 0 : -1;   //marker then EOS: forbidden
            }
            const uint32_t nx = e.At(off + 3);
            if(charclass::s_white(nx) || charclass::b_line_feed(nx) || charclass::b_carriage_return(nx))
            {
                return 0;
            }
        }
    }
    else if(!e.AtEnd())
    {
        return -1;
    }
    size_t sp = 0;
    for(; sp < n; ++sp)
    {
        e.Ensure(off + sp + 1);
        if(e.ViewSize() < off + sp + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(!charclass::s_space(e.At(off + sp)))
        {
            break;
        }
    }
    if(sp < n)
    {
        return 0;   //prefix shorter than n: not part of this scalar
    }
    off += sp;
    for(;;)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(charclass::s_white(e.At(off)))
        {
            ++off;
            continue;
        }
        break;
    }
    return StartsPlainChar(e, off, ctx, false);
}

void ns_plain_multi_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<ns_plain_one_line>(GetParser(), m_env, m_ctx, m_text, m_prevNs);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //the first line (or a prior continuation line) is complete: take another
    //s-ns-plain-next-line frame only while a fold is provably followed by a
    //continuation character; otherwise the fold belongs to the parent.
    const int c = PlainContinuesNextLine(e, m_n, m_ctx);
    if(c < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(c == 0)
    {
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    m_child = new_ref<s_ns_plain_next_line>(GetParser(), m_env, m_n, m_ctx, m_text, m_prevNs);
    m_phase = 1;   //stay: re-loop after each continuation line
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

}}} //qor::protocols::yaml
