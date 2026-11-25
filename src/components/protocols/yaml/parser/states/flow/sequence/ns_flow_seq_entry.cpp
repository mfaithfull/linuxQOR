// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/sequence/ns_flow_seq_entry.md

#include "src/configuration/configuration.h"

#include "ns_flow_seq_entry.h"
#include "../../wire.h"
#include "../../../charclass.h"
#include "../pair/ns_flow_pair.h"
#include "../node/ns_flow_node.h"

namespace qor { namespace protocols { namespace yaml {

ns_flow_seq_entry::ns_flow_seq_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &ns_flow_seq_entry::Run);
}

ns_flow_seq_entry::~ns_flow_seq_entry() noexcept = default;

//1 = the flow sequence entry ahead matches ns-flow-pair (the grammar
//960 branch, productions 1064-1104): the '?' + indicator-guard
//explicit form, or a c-mapping-value ':' following the implicit key
//the pair entry productions require. The pair key is key-context: an
//n = 0 node plus s-separate-in-line, so the ':' cannot sit behind a
//line break the key did not fold into. 0 = a plain ns-flow-node entry
//including scans that end on an unterminated node, which latch in the
//node branch (D7); -1 = the view ran out before the decision. Peek
//only, nothing consumed (D2).
int ns_flow_seq_entry::PairAhead(YamlEnv& e)
{
    e.Ensure(2);
    if(e.ViewSize() == 0)
    {
        return e.AtEnd() ? 0 : -1;
    }
    if(charclass::c_mapping_key(e.At(0)))
    {
        if(e.ViewSize() < 2)
        {
            return e.AtEnd() ? 1 : -1;
        }
        if(charclass::s_white(e.At(1)) || charclass::b_non_content(e.At(1)))
        {
            return 1;   //the explicit c-mapping-key branch
        }
        //A non-white follower: '?' starts plain content; the node scan
        //below takes it with the '?' in the text.
    }
    size_t i = 0;
    //c-ns-properties: skip the tag/anchor name tokens (the name stop
    //set, like the implicit-entry selector) and their trailing inline
    //white; a line break behind the properties ends the single-line
    //key possibility (the pair key production cannot cross a line
    //there).
    for(int props = 0; props < 2; ++props)
    {
        e.Ensure(i + 1);
        if(i >= e.ViewSize())
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(i);
        if(!(charclass::c_tag(c) || charclass::c_anchor(c)))
        {
            break;
        }
        ++i;
        for(;;)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return e.AtEnd() ? 0 : -1;
            }
            const uint32_t n = e.At(i);
            if(charclass::s_white(n) || charclass::b_non_content(n)
                || charclass::c_flow_indicator(n))
            {
                break;
            }
            ++i;
        }
        for(;;)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(!charclass::s_white(e.At(i)))
            {
                break;
            }
            ++i;
        }
        e.Ensure(i + 1);
        if(i >= e.ViewSize())
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(charclass::b_non_content(e.At(i)))
        {
            return 0;
        }
    }
    e.Ensure(i + 1);
    if(i >= e.ViewSize())
    {
        return e.AtEnd() ? 0 : -1;
    }
    const uint32_t start = e.At(i);
    if(charclass::c_mapping_value(start))
    {
        return 1;   //the empty-key entry form (':' at the key position)
    }
    if(charclass::c_alias(start))
    {
        ++i;
        for(;;)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return e.AtEnd() ? 0 : -1;
            }
            const uint32_t n = e.At(i);
            if(charclass::s_white(n) || charclass::b_non_content(n)
                || charclass::c_flow_indicator(n))
            {
                break;
            }
            ++i;
        }
    }
    else if(charclass::c_single_quote(start) || charclass::c_double_quote(start))
    {
        ++i;
        for(;;)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return e.AtEnd() ? 0 : -1;   //unclosed quote: latch (D7)
            }
            const uint32_t n = e.At(i);
            if(charclass::c_double_quote(start) && n == '\\')
            {
                e.Ensure(i + 2);
                i += 2;
                continue;
            }
            if(n == start)
            {
                if(charclass::c_single_quote(start))
                {
                    e.Ensure(i + 2);
                    if(i + 1 < e.ViewSize() && e.At(i + 1) == start)
                    {
                        i += 2;   //'' doubling
                        continue;
                    }
                }
                ++i;
                break;
            }
            ++i;
        }
    }
    else if(charclass::c_sequence_start(start) || charclass::c_mapping_start(start))
    {
        size_t depth = 0;
        while(true)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return e.AtEnd() ? 0 : -1;   //unclosed collection
            }
            const uint32_t n = e.At(i);
            if(charclass::c_single_quote(n) || charclass::c_double_quote(n))
            {
                const uint32_t q = n;
                const bool dq = charclass::c_double_quote(q);
                ++i;
                for(;;)
                {
                    e.Ensure(i + 1);
                    if(i >= e.ViewSize())
                    {
                        return e.AtEnd() ? 0 : -1;
                    }
                    const uint32_t m = e.At(i);
                    if(dq && m == '\\')
                    {
                        e.Ensure(i + 2);
                        i += 2;
                        continue;
                    }
                    if(m == q)
                    {
                        if(!dq)
                        {
                            e.Ensure(i + 2);
                            if(i + 1 < e.ViewSize() && e.At(i + 1) == q)
                            {
                                i += 2;   //'' doubling
                                continue;
                            }
                        }
                        ++i;
                        break;
                    }
                    ++i;
                }
                continue;
            }
            if(n == '[' || n == '{')
            {
                ++depth;
                ++i;
                continue;
            }
            if(n == ']' || n == '}')
            {
                ++i;
                if(--depth == 0)
                {
                    break;
                }
                continue;
            }
            ++i;
        }
    }
    else
    {
        //plain: scan the ns-plain-chars with folding over line breaks
        //and comment lines. The scalar ends at the mapping-value ':'
        //(a pair) or at a flow close, comma or line that does not
        //resume it (no pair).
        bool prevWhite = false;
        for(;;)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return e.AtEnd() ? 0 : -1;
            }
            const uint32_t n = e.At(i);
            if(charclass::c_mapping_value(n))
            {
                e.Ensure(i + 2);
                if(i + 1 >= e.ViewSize() && !e.AtEnd())
                {
                    return -1;
                }
                bool indicator = true;
                if(i + 1 < e.ViewSize())
                {
                    const uint32_t nx = e.At(i + 1);
                    indicator = charclass::s_white(nx)
                        || charclass::b_non_content(nx)
                        || charclass::c_flow_indicator(nx);
                }
                if(indicator)
                {
                    return 1;   //the plain scalar ends at the ':'
                }
                ++i;   //':' glued into the plain text: keep scanning
                continue;
            }
            if(charclass::c_flow_indicator(n))
            {
                return 0;   //close, comma or nested start ends the entry
            }
            if(n == '#' && !prevWhite)
            {
                prevWhite = false;
                ++i;   //'#' glued into the plain text
                continue;
            }
            if(n == '#' || charclass::b_non_content(n))
            {
                //comment or line end: run the comment out, then cross
                //breaks and prefix white; the fold continues only if a
                //plain line resumes (a flow indicator, including the
                //':', ends the key before the break instead).
                if(n == '#')
                {
                    ++i;
                    for(;;)
                    {
                        e.Ensure(i + 1);
                        if(i >= e.ViewSize())
                        {
                            return e.AtEnd() ? 0 : -1;
                        }
                        if(charclass::b_non_content(e.At(i)))
                        {
                            break;
                        }
                        ++i;
                    }
                }
                for(;;)
                {
                    e.Ensure(i + 1);
                    if(i >= e.ViewSize())
                    {
                        return e.AtEnd() ? 0 : -1;
                    }
                    const uint32_t m = e.At(i);
                    if(charclass::b_non_content(m) || charclass::s_white(m))
                    {
                        ++i;
                        continue;
                    }
                    if(m == '#')
                    {
                        ++i;
                        for(;;)
                        {
                            e.Ensure(i + 1);
                            if(i >= e.ViewSize())
                            {
                                return e.AtEnd() ? 0 : -1;
                            }
                            if(charclass::b_non_content(e.At(i)))
                            {
                                break;
                            }
                            ++i;
                        }
                        continue;
                    }
                    if(charclass::c_flow_indicator(m))
                    {
                        return 0;   //the fold ends at the indicator
                    }
                    break;   //plain resumes here
                }
                prevWhite = true;
                continue;
            }
            prevWhite = charclass::s_white(n);
            ++i;
        }
    }
    //After a quoted/alias/collection node: inline white then the
    //':' (a glued ':' is the adjacent JSON form; the reused value
    //chains latch consistently when the shape is wrong, D7).
    for(;;)
    {
        e.Ensure(i + 1);
        if(i >= e.ViewSize())
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(!charclass::s_white(e.At(i)))
        {
            break;
        }
        ++i;
    }
    e.Ensure(i + 1);
    if(i >= e.ViewSize())
    {
        return e.AtEnd() ? 0 : -1;
    }
    return charclass::c_mapping_value(e.At(i)) ? 1 : 0;
}

void ns_flow_seq_entry::Run()
{
    if(m_phase == 0)
    {
        //ns-flow-pair(n,c) | ns-flow-node(n,c): the bounded, non-consuming
        //PairAhead scan decides whether the entry is a pair - a ':'
        //mapping-value following the implicit key (grammar 1064-1104) -
        //or a plain node (D2). The pair entry attaches its single-pair
        //mapping through the sequence's reused SeqItem slot (D4).
        const int pair = PairAhead(*m_env);
        if(pair < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(pair == 1)
        {
            m_child = new_ref<ns_flow_pair>(GetParser(), m_env, m_n, m_ctx);
        }
        else
        {
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n, m_ctx);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
