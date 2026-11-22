// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "block_collections.h"
#include "../charclass.h"
#include "../../model/string.h"
#include "../../model/number.h"

//Block collection entry productions (grammar section 8, lines 1331-1490).
//Every handler is phase-based and idempotent (D3): it consumes something or
//pops, and PopStep re-enters the parent through the engine loop. The
//s-l+block-indented / s-l+block-node dispatchers, the l+block-sequence and
//l+block-mapping stars and the c-l+literal / c-l+folded chains are absorbed
//inline into the entry classes (see the header); the section-8 dispatcher
//classes themselves stay unlanded for the document layer. Peek probes
//consume nothing (D2); frames pin sibling entries to the first entry's
//column and close unconsumed at or below it, latching deeper lines (D7).

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //Same-line probe kinds: what the content after the entry indicator and
    //its inline s-indent run is.
    enum ESameKind
    {
        K_END = 0,      //line end / EOS / comment: no same-line content
        K_SEQ = 1,      //compact sequence start ('-' + white/EOL)
        K_MAP = 2,      //compact mapping start (a c-mapping-value follows
                        //the implicit key on the rest of the line)
        K_LITERAL = 3,  //'|'
        K_FOLDED = 4,   //'>'
        K_FLOW = 5,     //flow/properties/plain content (s-l+flow-in-block)
        K_PROPS = 6     //c-ns-properties and nothing else on the line:
                        //the node follows on a later line (block-node
                        //property chain, not the flow/plain node branch)
    };

    //Next-line probe kinds: what the content line at the front position is.
    enum ENextKind
    {
        N_EOS = 0,      //end of stream (position already at line start)
        N_SEQ = 1,      //sequence entry shape at the line's indent
        N_MAP = 2,      //map entry shape (explicit '?' or key + ':')
        N_LITERAL = 3,  //'|' at the line's indent
        N_FOLDED = 4,   //'>' at the line's indent
        N_PROP = 5,     //c-ns-properties start at the line's indent
        N_FLOW = 6      //anything else (the flow/plain node branch)
    };

    //Scan the space run at the view front: 1 = a non-space item is visible
    //at offset spaces, 0 = EOS, -1 = more data needed. Nothing consumed.
    int ScanIndent(YamlEnv& e, size_t& spaces)
    {
        spaces = 0;
        for(;;)
        {
            e.Ensure(spaces + 1);
            if(spaces >= e.ViewSize())
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(!charclass::s_space(e.At(spaces)))
            {
                return 1;
            }
            ++spaces;
        }
    }

    //1 = the line at offset off starts a c-l-block-seq-entry shape ('-'
    //followed by white/EOL/EOS); the '-' itself must not be followed by an
    //ns-char (the grammar's c-sequence-entry lookahead).
    int DashShapeAt(YamlEnv& e, size_t off)
    {
        return e.PeekDashSpace(off);
    }

    //1 = the content line at offset off starts a map entry: the '?'
    //explicit indicator followed by white/EOL/EOS, or a c-mapping-value
    //':' (followed by white/EOL/EOS) on the rest of the line with quoted
    //spans skipped (the env's line-scoped scan). 0 = no, -1 = more data.
    //Nothing consumed.
    int MapEntryAt(YamlEnv& e, size_t off)
    {
        e.Ensure(off + 2);
        if(off < e.ViewSize() && charclass::c_mapping_key(e.At(off)))
        {
            if(off + 1 >= e.ViewSize())
            {
                return e.AtEnd() ? 1 : -1;   //'?' at EOS: explicit empty key
            }
            const uint32_t nxt = e.At(off + 1);
            if(YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt))
            {
                return 1;
            }
            return 0;   //'?content': plain content, not the indicator
        }
        const int colon = e.PeekKeyColon(off);
        return colon;
    }

    //1 = the line at offset off carries only c-ns-properties tokens (the
    //node sits on a later line); 0 = not properties-only; -1 = more data.
    //Defined below with the other peek helpers. Nothing consumed.
    int PropsOnlyLineAhead(YamlEnv& e, size_t off);

    //Classify the same-line content at the current position (inline white
    //after an entry/':' indicator not yet consumed): K_END for a line end,
    //comment or EOS (the following-line branch owns them), else the kind
    //with the inline space-run length in sp. -1 = more data needed.
    //Nothing consumed.
    int SameLineProbe(YamlEnv& e, size_t& sp)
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
            //Properties at the start of the same-line content: they need
            //the block-node property chain (phase 6) when the line ends
            //after them; inline content behind them keeps the flow/plain
            //node branch.
            const int props = PropsOnlyLineAhead(e, sp);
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

    //Classify the content line at the front position (callers run
    //s-l-comments first, so the front is a content line start or EOS; a
    //document-marker line is reported as N_FLOW and must be checked by the
    //caller with AtDocMarker before trusting the probe): kind with the
    //line's indent in ind. -1 = more data needed. Nothing consumed.
    int NextLineProbe(YamlEnv& e, size_t& ind)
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

    //1 = c-ns-properties starts at the view front ('!' tag or '&' anchor).
    int PropertyStartAt(YamlEnv& e)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return 0;
        }
        return (charclass::c_tag(e.At(0)) || charclass::c_anchor(e.At(0))) ? 1 : 0;
    }

    //After c-ns-properties: 0 = the properties line carries nothing but
    //s-white/comment/line-break/EOS (the node follows on a later line);
    //1 = node content follows on the same line; ws carries the leading
    //s-white run length. -1 = more data needed. Nothing consumed.
    int PropsLineEnds(YamlEnv& e, size_t& ws)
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

    //1 = the line at offset off carries only c-ns-properties tokens: up to
    //two '!'/'&' lead tokens followed by nothing but s-white/comment/EOL/
    //EOS (the node sits on a later line). 0 = inline content follows or
    //the line does not start with a property token. -1 = more data.
    //Nothing consumed; bounded line scan (D2).
    int PropsOnlyLineAhead(YamlEnv& e, size_t off)
    {
        size_t p = off;
        for(int tok = 0; tok < 2; ++tok)
        {
            e.Ensure(p + 1);
            if(p >= e.ViewSize())
            {
                return e.AtEnd() ? 0 : -1;
            }
            const uint32_t lead = e.At(p);
            if(!charclass::c_tag(lead) && !charclass::c_anchor(lead))
            {
                return 0;
            }
            ++p;
            for(;;)
            {
                e.Ensure(p + 1);
                if(p >= e.ViewSize())
                {
                    return e.AtEnd() ? 1 : -1;
                }
                const uint32_t t = e.At(p);
                if(YamlEnv::IsSpace(t) || YamlEnv::IsEol(t) || charclass::c_comment(t))
                {
                    break;
                }
                ++p;
            }
            for(;;)
            {
                e.Ensure(p + 1);
                if(p >= e.ViewSize())
                {
                    return e.AtEnd() ? 1 : -1;
                }
                if(!charclass::s_space(e.At(p)))
                {
                    break;
                }
                ++p;
            }
            e.Ensure(p + 1);
            if(p >= e.ViewSize())
            {
                return e.AtEnd() ? 1 : -1;
            }
            const uint32_t nx = e.At(p);
            if(YamlEnv::IsEol(nx) || charclass::c_comment(nx))
            {
                return 1;
            }
        }
        return 0;
    }

    //Implicit-key branch selector (the bounded property-skipping scan of
    //the flow implicit entries, peek only, D2): 1 = a JSON content start
    //directly or behind the property tokens, 0 = the YAML key branch.
    int BlockJsonKeyAhead(YamlEnv& e)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return 0;
        }
        size_t i = 0;
        for(int props = 0; props < 2; ++props)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return 0;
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
                    return 0;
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
                    return 0;
                }
                if(!charclass::s_white(e.At(i)))
                {
                    break;
                }
                ++i;
            }
        }
        e.Ensure(i + 1);
        if(i >= e.ViewSize())
        {
            return 0;
        }
        const uint32_t c = e.At(i);
        return (charclass::c_sequence_start(c) || charclass::c_mapping_start(c)
            || charclass::c_single_quote(c) || charclass::c_double_quote(c)) ? 1 : 0;
    }

    //Scalar rendering of the captured key slot for the model Pair's string
    //key (as in the flow-mapping entries). Collections and unrepresentable
    //keys yield the empty string (the gate asserts structure, not text).
    std::string PairKeyText(model::yaml::Value& slot)
    {
        model::yaml::ValueModel& model = *slot.GetValue();
        switch(model.GetType())
        {
        case model::yaml::ValueType::string:
            if(model::yaml::String* s = dynamic_cast<model::yaml::String*>(&model))
            {
                return s->GetValue();
            }
            break;
        case model::yaml::ValueType::number:
            if(model::yaml::Number* n = dynamic_cast<model::yaml::Number*>(&model))
            {
                const double d = n->GetValue();
                if(d == static_cast<double>(static_cast<long long>(d)))
                {
                    return std::to_string(static_cast<long long>(d));
                }
            }
            break;
        case model::yaml::ValueType::_true:
            return "true";
        case model::yaml::ValueType::_false:
            return "false";
        default:
            break;
        }
        return std::string();
    }

    //1 = the content line at the front position is exactly n spaces deep
    //and starts l-block-map-explicit-value's ':' (followed by white/EOL/
    //EOS), 0 = it does not (the e-node branch), -1 = more data needed.
    int ExplicitValueAhead(YamlEnv& e, size_t n)
    {
        size_t sp = 0;
        const int scan = ScanIndent(e, sp);
        if(scan <= 0)
        {
            return scan == 0 ? 0 : -1;
        }
        if(sp != n || !charclass::c_mapping_value(e.At(n)))
        {
            return 0;
        }
        e.Ensure(n + 2);
        if(n + 1 >= e.ViewSize())
        {
            return e.AtEnd() ? 1 : -1;   //':' at EOS is a legal guard end
        }
        const uint32_t nxt = e.At(n + 1);
        return (YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt)) ? 1 : 0;
    }
}

//---- c-l-block-seq-entry(n) ----

c_l_block_seq_entry::c_l_block_seq_entry(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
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

c_l_block_seq_entry::~c_l_block_seq_entry() noexcept = default;

void c_l_block_seq_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-sequence-entry: the parent frame consumed the line's s-indent,
        //so the view front is the '-'; the env's dash probe enforces its
        //white/EOL/EOS lookahead (never an ns-char).
        const int dash = DashShapeAt(e, 0);
        if(dash < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(dash != 1)
        {
            throw Serious("yaml grammar: c-l-block-seq-entry expected a sequence entry '-'");
        }
        e.Commit(1);
        m_phase = 1;
        //The same-line probe consumes nothing: fall through (D3).
    }
    if(m_phase == 1)
    {
        //s-l+block-indented(n,BLOCK-IN): the same-line content decides the
        //node branch; K_END hands the node to the following-line probe.
        const int kind = SameLineProbe(e, m_sp);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case K_END:
            m_child = new_ref<s_l_comments>(GetParser(), m_env);
            m_phase = 2;
            break;
        case K_SEQ:
            e.Commit(m_sp);
            m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, m_n + 1 + m_sp);
            m_phase = 9;
            break;
        case K_MAP:
            e.Commit(m_sp);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, m_n + 1 + m_sp);
            m_phase = 9;
            break;
        case K_LITERAL:
        case K_FOLDED:
            e.Commit(m_sp + 1);
            m_folded = (kind == K_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case K_PROPS:
            e.Commit(m_sp);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_IN);
            m_phase = 6;
            break;
        default:
            //s-l+flow-in-block: in-line separator, then the flow node.
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 4;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //s-l-comments done: the front is the following content line or
        //EOS; a document marker empties the node and leaves the marker for
        //the parent frame (the probe would read it as plain content).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS || ind <= m_n)
        {
            //No following content, or it sits at or above the frame's
            //entry column: the item node is empty and the line belongs to
            //the parent frame (a sibling entry or its successor).
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case N_SEQ:
            //seq-space(n,BLOCK-IN): the following sequence starts deeper
            //than n and pins itself to its own column.
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_IN);
            m_phase = 9;
            break;
        case N_MAP:
            //A mapping-shaped line after a line break opens a block
            //mapping at its own column (the n+1 indentation variable
            //resolves to the real content column; a value cannot be
            //continued onto the first following line, it starts fresh).
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case N_PROP:
            e.Commit(ind);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_IN);
            m_phase = 6;
            break;
        default:
            //The plain/flow node branch: the line's own indent is committed
            //so the node starts at its first content column.
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 3)
    {
        //Header done (indent digit and chomp recorded on the env): the
        //content frame runs at the effective content indent and attaches
        //the finished string node (block scalars never resolve).
        const size_t content = m_n + m_env->m_blockScalarExplicitDigit;
        if(m_folded)
        {
            m_child = new_ref<l_folded_content>(GetParser(), m_env, content);
        }
        else
        {
            m_child = new_ref<l_literal_content>(GetParser(), m_env, content);
        }
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 4)
    {
        m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
        m_phase = 5;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 5)
    {
        //s-l-comments after the flow node: the entry ends at the start of
        //the next content line or EOS (frame-loop invariant).
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 6)
    {
        //Properties landed in the env: a block scalar header may follow
        //directly (s-l+block-scalar), the node may continue on the same
        //line (s-l+flow-in-block), or the properties line ends and
        //s-l-comments hands over to the following content line.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: block sequence entry properties ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '|' /*c-literal*/ || e.At(0) == '>' /*c-folded*/)
        {
            m_folded = (e.At(0) == '>');
            e.Commit(1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ws = 0;
        const int ends = PropsLineEnds(e, ws);
        if(ends < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ends == 1)
        {
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        e.Commit(ws);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 7;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 7)
    {
        //Properties in front of a following node line (s-l+block-collection):
        //s-l-comments left the front at a content line start or EOS; the
        //line's shape decides seq-space(n,BLOCK-IN) / l+block-mapping(n) /
        //block scalar / flow node. The properties are still in the env; the
        //frame or chain attaches them to the collection node itself
        //(captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            throw Serious("yaml grammar: block sequence entry properties expect a node");
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS)
        {
            throw Serious("yaml grammar: block sequence entry properties ran out of input");
        }
        if(kind == N_PROP || ind <= m_n)
        {
            throw Serious("yaml grammar: block sequence entry properties expect a node");
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_IN);
            m_phase = 9;
            break;
        case N_MAP:
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the item node completed (attached through the frame's reused
    //SeqItem slot, D4); this entry owns no slot and never pops one. The
    //view front is a content line start or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-l-compact-sequence(n) ----

ns_l_compact_sequence::ns_l_compact_sequence(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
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

ns_l_compact_sequence::~ns_l_compact_sequence() noexcept = default;

void ns_l_compact_sequence::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //The container and its one reused SeqItem slot exist from open
        //(D4): an empty frame still finishes as an empty sequence.
        //Any properties landed in front of the frame are captured so the
        //entry nodes cannot consume them (D8).
        m_pendingTag = e.m_tag;
        m_pendingAnchor = e.m_anchor;
        e.m_tag.clear();
        e.m_anchor.clear();
        m_seq = new_ref<model::yaml::Sequence>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::SeqItem;
        slot.m_seq = m_seq;
        m_env->PushSlot(slot);
        m_child = new_ref<c_l_block_seq_entry>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //Entry sibling loop (l+block-sequence star, D1-collapse): peek-only
    //until the next entry's shape and column are proved. PeekColumn maps
    //the space run to the line's real column, which also covers the first
    //same-line entry where the front already sits at column n.
    for(;;)
    {
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            break;
        }
        size_t spaces = 0;
        const int scan = ScanIndent(e, spaces);
        if(scan < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(scan == 0)
        {
            break;   //EOS closes the frame
        }
        const size_t col = e.PeekColumn(spaces);
        if(col == m_n)
        {
            const int dash = DashShapeAt(e, spaces);
            if(dash < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(dash == 1)
            {
                e.Commit(spaces);
                m_child = new_ref<c_l_block_seq_entry>(GetParser(), m_env, m_n);
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;   //not an entry shape: close unconsumed, parent decides
        }
        if(col < m_n)
        {
            break;   //shallower: close unconsumed for the parent (D1)
        }
        throw Serious("yaml grammar: block sequence content latches deeper than the entry column");
    }
    //Finish: pop the frame's own reused slot, then attach the wrap through
    //the slot the parent pushed (never popping it, D4). The captured
    //properties are restored first so the attach applies them to the
    //collection node (D8).
    m_env->PopSlot();
    e.m_tag = m_pendingTag;
    e.m_anchor = m_pendingAnchor;
    m_env->AttachCompleted(m_env->Wrap(m_seq));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- seq-space(n,c) ----

seq_space::seq_space(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

seq_space::~seq_space() noexcept = default;

void seq_space::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //Verifier over the frame: the caller's dispatch promised a block
        //sequence whose first entry sits at a column at or above n
        //(BLOCK-OUT) or n+1 (BLOCK-IN); the frame then pins to that column.
        size_t spaces = 0;
        const int scan = ScanIndent(e, spaces);
        if(scan < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        const size_t col = e.PeekColumn(spaces);
        const size_t min = (m_ctx == EContext::BLOCK_OUT) ? m_n : m_n + 1;
        const int dash = scan == 0 ? -1 : DashShapeAt(e, spaces);
        if(scan == 0 || dash < 0)
        {
            if(scan == 0)
            {
                throw Serious("yaml grammar: seq-space ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(col < min || dash != 1)
        {
            throw Serious("yaml grammar: seq-space found no block sequence at the expected column");
        }
        e.Commit(spaces);
        m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, col);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-l-block-map-entry(n) ----

ns_l_block_map_entry::ns_l_block_map_entry(Parser* parser, YamlEnv* env, size_t n,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_map(map)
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

ns_l_block_map_entry::~ns_l_block_map_entry() noexcept = default;

void ns_l_block_map_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(2);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-l-block-map-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        //The '?' explicit form needs its white/EOL/EOS lookahead (the same
        //shape the frame loop proved); '?'content is a plain implicit key.
        bool explicitKey = false;
        if(charclass::c_mapping_key(e.At(0)))
        {
            if(e.ViewSize() < 2)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                explicitKey = true;   //'?' at EOS: explicit empty key
            }
            else
            {
                const uint32_t nxt = e.At(1);
                explicitKey = (YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt));
            }
        }
        if(explicitKey)
        {
            m_child = new_ref<c_l_block_map_explicit_entry>(GetParser(), m_env, m_n, m_map);
        }
        else
        {
            m_child = new_ref<ns_l_block_map_implicit_entry>(GetParser(), m_env, m_n, m_map);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-l-block-map-explicit-entry(n) ----

c_l_block_map_explicit_entry::c_l_block_map_explicit_entry(Parser* parser, YamlEnv* env, size_t n,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_map(map)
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

c_l_block_map_explicit_entry::~c_l_block_map_explicit_entry() noexcept = default;

void c_l_block_map_explicit_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //Pair created and appended at entry; the key node attaches through
        //the throwaway capture slot so its pending properties apply (D8).
        m_pair = new_ref<model::yaml::Pair>();
        m_map->m_pairs.push_back(m_pair);
        m_capture = new_ref<model::yaml::Pair>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_capture;
        m_env->PushSlot(slot);
        m_child = new_ref<c_l_block_map_explicit_key>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //The value decision is a peek-only probe (no commit on MORE_DATA),
        //so the phase stays idempotent (D3): the capture slot pop and the
        //own slot push happen only once the probe has proved.
        const int has = ExplicitValueAhead(e, m_n);
        if(has < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_env->PopSlot();
        m_pair->SetKey(PairKeyText(m_capture->GetValue()));
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_pair;
        m_env->PushSlot(slot);
        if(has == 1)
        {
            //l-block-map-explicit-value: the probe proved the following
            //line is n spaces deep and starts the ':'; the entry consumes
            //that s-indent(n) here.
            e.Commit(m_n);
            m_child = new_ref<l_block_map_explicit_value>(GetParser(), m_env, m_n);
        }
        else
        {
            m_child = new_ref<e_node>(GetParser(), m_env);
        }
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the value alternative completed; pop the entry's own slot.
    m_env->PopSlot();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-l-block-map-explicit-key(n) ----

c_l_block_map_explicit_key::c_l_block_map_explicit_key(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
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

c_l_block_map_explicit_key::~c_l_block_map_explicit_key() noexcept = default;

void c_l_block_map_explicit_key::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-mapping-key: the entry dispatcher proved the '?' and its white/
        //EOL/EOS lookahead; the commit is defensive.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-l-block-map-explicit-key ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::c_mapping_key(e.At(0)))
        {
            throw Serious("yaml grammar: c-l-block-map-explicit-key expected the mapping key '?'");
        }
        e.Commit(1);
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //s-l+block-indented(n,BLOCK-OUT), key side: the node attaches
        //through the capture slot the entry pushed (no slot owned here).
        const int kind = SameLineProbe(e, m_sp);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case K_END:
            m_child = new_ref<s_l_comments>(GetParser(), m_env);
            m_phase = 2;
            break;
        case K_SEQ:
            e.Commit(m_sp);
            m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, m_n + 1 + m_sp);
            m_phase = 9;
            break;
        case K_MAP:
            e.Commit(m_sp);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, m_n + 1 + m_sp);
            m_phase = 9;
            break;
        case K_LITERAL:
        case K_FOLDED:
            e.Commit(m_sp + 1);
            m_folded = (kind == K_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case K_PROPS:
            e.Commit(m_sp);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_OUT);
            m_phase = 6;
            break;
        default:
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 4;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //BLOCK-OUT following-line dispatch: the following sequence may
        //start at the key's own column n; everything else indented must
        //clear n. Content at column n that is not a sequence entry closes
        //the node (the frame loop owns the line).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS || ind < m_n)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ind == m_n)
        {
            if(kind == N_SEQ)
            {
                m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
                m_phase = 9;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
            m_phase = 9;
            break;
        case N_MAP:
            //A mapping-shaped line after a line break opens a block
            //mapping at its own column (the n+1 indentation variable
            //resolves to the real content column; a value cannot be
            //continued onto the first following line, it starts fresh).
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case N_PROP:
            e.Commit(ind);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_OUT);
            m_phase = 6;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 3)
    {
        //Header done: content frame at the effective content indent.
        const size_t content = m_n + m_env->m_blockScalarExplicitDigit;
        if(m_folded)
        {
            m_child = new_ref<l_folded_content>(GetParser(), m_env, content);
        }
        else
        {
            m_child = new_ref<l_literal_content>(GetParser(), m_env, content);
        }
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 4)
    {
        m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
        m_phase = 5;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 5)
    {
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 6)
    {
        //Properties landed in the env: header indicator directly, node
        //content continuing on the same line, or the properties line ends
        //and s-l-comments hands over to the following content line.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: explicit mapping key properties ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '|' /*c-literal*/ || e.At(0) == '>' /*c-folded*/)
        {
            m_folded = (e.At(0) == '>');
            e.Commit(1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ws = 0;
        const int ends = PropsLineEnds(e, ws);
        if(ends < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ends == 1)
        {
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        e.Commit(ws);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 7;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 7)
    {
        //Properties in front of a following node line (s-l+block-collection,
        //BLOCK-OUT: the sequence may start at the entry's own column): the
        //frame or chain attaches the env properties to the collection node
        //itself (captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            throw Serious("yaml grammar: explicit mapping key properties expect a node");
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS)
        {
            throw Serious("yaml grammar: explicit mapping key properties ran out of input");
        }
        if(kind == N_PROP || ind < m_n || (ind == m_n && kind != N_SEQ))
        {
            throw Serious("yaml grammar: explicit mapping key properties expect a node");
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
            m_phase = 9;
            break;
        case N_MAP:
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the key node completed (attached through the entry's capture
    //slot); the view front is a content line start or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-block-map-explicit-value(n) ----

l_block_map_explicit_value::l_block_map_explicit_value(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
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

l_block_map_explicit_value::~l_block_map_explicit_value() noexcept = default;

void l_block_map_explicit_value::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-mapping-value: the entry proved the shape and consumed this
        //line's s-indent(n); the front is the ':' (defensive check).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-block-map-explicit-value ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::c_mapping_value(e.At(0)))
        {
            throw Serious("yaml grammar: l-block-map-explicit-value expected the mapping value ':'");
        }
        e.Commit(1);
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //s-l+block-indented(n,BLOCK-OUT), value side: the node attaches
        //through the entry's own MapPair slot.
        const int kind = SameLineProbe(e, m_sp);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case K_END:
            m_child = new_ref<s_l_comments>(GetParser(), m_env);
            m_phase = 2;
            break;
        case K_SEQ:
            e.Commit(m_sp);
            m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, m_n + 1 + m_sp);
            m_phase = 9;
            break;
        case K_MAP:
            e.Commit(m_sp);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, m_n + 1 + m_sp);
            m_phase = 9;
            break;
        case K_LITERAL:
        case K_FOLDED:
            e.Commit(m_sp + 1);
            m_folded = (kind == K_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case K_PROPS:
            e.Commit(m_sp);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_OUT);
            m_phase = 6;
            break;
        default:
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 4;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //BLOCK-OUT following-line dispatch (as in c-l-block-map-explicit-
        //key): a following sequence may start at the mapping's own column.
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS || ind < m_n)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ind == m_n)
        {
            if(kind == N_SEQ)
            {
                m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
                m_phase = 9;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
            m_phase = 9;
            break;
        case N_MAP:
            //A mapping-shaped line after a line break opens a block
            //mapping at its own column (the n+1 indentation variable
            //resolves to the real content column; a value cannot be
            //continued onto the first following line, it starts fresh).
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case N_PROP:
            e.Commit(ind);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_OUT);
            m_phase = 6;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 3)
    {
        //Header done: content frame at the effective content indent.
        const size_t content = m_n + m_env->m_blockScalarExplicitDigit;
        if(m_folded)
        {
            m_child = new_ref<l_folded_content>(GetParser(), m_env, content);
        }
        else
        {
            m_child = new_ref<l_literal_content>(GetParser(), m_env, content);
        }
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 4)
    {
        m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
        m_phase = 5;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 5)
    {
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 6)
    {
        //Properties landed in the env: header indicator directly, node
        //content continuing on the same line, or the properties line ends
        //and s-l-comments hands over to the following content line.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: explicit mapping value properties ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '|' /*c-literal*/ || e.At(0) == '>' /*c-folded*/)
        {
            m_folded = (e.At(0) == '>');
            e.Commit(1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ws = 0;
        const int ends = PropsLineEnds(e, ws);
        if(ends < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ends == 1)
        {
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        e.Commit(ws);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 7;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 7)
    {
        //Properties in front of a following node line (s-l+block-collection,
        //BLOCK-OUT: the sequence may start at the mapping's own column):
        //the frame or chain attaches the env properties to the collection
        //node itself (captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            throw Serious("yaml grammar: explicit mapping value properties expect a node");
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS)
        {
            throw Serious("yaml grammar: explicit mapping value properties ran out of input");
        }
        if(kind == N_PROP || ind < m_n || (ind == m_n && kind != N_SEQ))
        {
            throw Serious("yaml grammar: explicit mapping value properties expect a node");
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
            m_phase = 9;
            break;
        case N_MAP:
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the value node completed (attached through the entry's
    //MapPair slot); the view front is a content line start or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-l-block-map-implicit-entry(n) ----

ns_l_block_map_implicit_entry::ns_l_block_map_implicit_entry(Parser* parser, YamlEnv* env, size_t n,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_map(map)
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

ns_l_block_map_implicit_entry::~ns_l_block_map_implicit_entry() noexcept = default;

void ns_l_block_map_implicit_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //Key form dispatch is a peek-only probe (D2/D3): the line's first
        //':' being the mapping-value indicator at offset 0 selects the
        //empty-key alternative; otherwise the implicit key production.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-l-block-map-implicit-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int colon = e.PeekKeyColon(0);
        if(colon < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_pair = new_ref<model::yaml::Pair>();
        m_map->m_pairs.push_back(m_pair);
        m_capture = new_ref<model::yaml::Pair>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_capture;
        m_env->PushSlot(slot);
        if(colon == 1 && charclass::c_mapping_value(e.At(0)))
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
        }
        else
        {
            m_child = new_ref<ns_s_block_map_implicit_key>(GetParser(), m_env);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_env->PopSlot();
        m_pair->SetKey(PairKeyText(m_capture->GetValue()));
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_pair;
        m_env->PushSlot(slot);
        m_child = new_ref<c_l_block_map_implicit_value>(GetParser(), m_env, m_n);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the value production completed; pop the entry's own slot.
    m_env->PopSlot();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-s-block-map-implicit-key ----

ns_s_block_map_implicit_key::ns_s_block_map_implicit_key(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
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

ns_s_block_map_implicit_key::~ns_s_block_map_implicit_key() noexcept = default;

void ns_s_block_map_implicit_key::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //The bounded property-skipping JSON/YAML selector (as in the flow
        //implicit entries, D2); the key attaches through the capture slot.
        if(BlockJsonKeyAhead(e) == 1)
        {
            m_child = new_ref<c_s_implicit_json_key>(GetParser(), m_env, EContext::BLOCK_KEY);
        }
        else
        {
            m_child = new_ref<ns_s_implicit_yaml_key>(GetParser(), m_env, EContext::BLOCK_KEY);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-l-block-map-implicit-value(n) ----

c_l_block_map_implicit_value::c_l_block_map_implicit_value(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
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

c_l_block_map_implicit_value::~c_l_block_map_implicit_value() noexcept = default;

void c_l_block_map_implicit_value::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-mapping-value: the implicit key production stopped at the ':'
        //with its inline separator consumed (defensive check).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-l-block-map-implicit-value ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::c_mapping_value(e.At(0)))
        {
            throw Serious("yaml grammar: c-l-block-map-implicit-value expected the mapping value ':'");
        }
        e.Commit(1);
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //s-l+block-node(n,BLOCK-OUT): no same-line compact branch (the
        //compact forms belong to the sequence entry's s-l+block-indented);
        //sequence- and map-shaped content flows to the node branch.
        const int kind = SameLineProbe(e, m_sp);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case K_END:
            m_child = new_ref<s_l_comments>(GetParser(), m_env);
            m_phase = 2;
            break;
        case K_LITERAL:
        case K_FOLDED:
            e.Commit(m_sp + 1);
            m_folded = (kind == K_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case K_PROPS:
            e.Commit(m_sp);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_OUT);
            m_phase = 6;
            break;
        default:
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 4;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //BLOCK-OUT following-line dispatch: a following block sequence is
        //legal at the mapping's own column (seq-space(n,BLOCK-OUT)); a
        //mapping collection only at the one deeper column n+1.
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS || ind < m_n)
        {
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ind == m_n)
        {
            if(kind == N_SEQ)
            {
                m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
                m_phase = 9;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_child = new_ref<e_scalar>(GetParser(), m_env);
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
            m_phase = 9;
            break;
        case N_MAP:
            //A mapping-shaped line after a line break opens a block
            //mapping at its own column (the n+1 indentation variable
            //resolves to the real content column; a value cannot be
            //continued onto the first following line, it starts fresh).
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        case N_PROP:
            e.Commit(ind);
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n + 1, EContext::BLOCK_OUT);
            m_phase = 6;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 3)
    {
        //Header done: content frame at the effective content indent.
        const size_t content = m_n + m_env->m_blockScalarExplicitDigit;
        if(m_folded)
        {
            m_child = new_ref<l_folded_content>(GetParser(), m_env, content);
        }
        else
        {
            m_child = new_ref<l_literal_content>(GetParser(), m_env, content);
        }
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 4)
    {
        m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
        m_phase = 5;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 5)
    {
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 6)
    {
        //Properties landed in the env: header indicator directly, node
        //content continuing on the same line, or the properties line ends
        //and s-l-comments hands over to the following content line.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: implicit mapping value properties ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '|' /*c-literal*/ || e.At(0) == '>' /*c-folded*/)
        {
            m_folded = (e.At(0) == '>');
            e.Commit(1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ws = 0;
        const int ends = PropsLineEnds(e, ws);
        if(ends < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ends == 1)
        {
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        e.Commit(ws);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 7;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 7)
    {
        //Properties in front of a following node line (s-l+block-collection,
        //BLOCK-OUT: the sequence may start at the mapping's own column):
        //the frame or chain attaches the env properties to the collection
        //node itself (captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            throw Serious("yaml grammar: implicit mapping value properties expect a node");
        }
        size_t ind = 0;
        const int kind = NextLineProbe(e, ind);
        if(kind < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(kind == N_EOS)
        {
            throw Serious("yaml grammar: implicit mapping value properties ran out of input");
        }
        if(kind == N_PROP || ind < m_n || (ind == m_n && kind != N_SEQ))
        {
            throw Serious("yaml grammar: implicit mapping value properties expect a node");
        }
        switch(kind)
        {
        case N_SEQ:
            m_child = new_ref<seq_space>(GetParser(), m_env, m_n, EContext::BLOCK_OUT);
            m_phase = 9;
            break;
        case N_MAP:
            e.Commit(ind);
            m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
            m_phase = 9;
            break;
        case N_LITERAL:
        case N_FOLDED:
            e.Commit(ind + 1);
            m_folded = (kind == N_FOLDED);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 3;
            break;
        default:
            e.Commit(ind);
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n + 1, EContext::FLOW_OUT);
            m_phase = 5;
            break;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the value node completed (attached through the entry's
    //MapPair slot); the view front is a content line start or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-l-compact-mapping(n) ----

ns_l_compact_mapping::ns_l_compact_mapping(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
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

ns_l_compact_mapping::~ns_l_compact_mapping() noexcept = default;

void ns_l_compact_mapping::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //The mapping exists from open and is passed to the entry chain
        //directly: pairs are appended at entry time, so the frame pushes no
        //slot of its own (D4). Any properties landed in front of the frame
        //are captured so the entry nodes cannot consume them (D8).
        m_pendingTag = e.m_tag;
        m_pendingAnchor = e.m_anchor;
        e.m_tag.clear();
        e.m_anchor.clear();
        m_map = new_ref<model::yaml::Mapping>();
        m_child = new_ref<ns_l_block_map_entry>(GetParser(), m_env, m_n, m_map);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //Entry sibling loop (l+block-mapping star, D1-collapse): peek-only
    //until the next entry's shape and column are proved (PeekColumn also
    //covers the first same-line entry, already at column n).
    for(;;)
    {
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            break;
        }
        size_t spaces = 0;
        const int scan = ScanIndent(e, spaces);
        if(scan < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(scan == 0)
        {
            break;   //EOS closes the frame
        }
        const size_t col = e.PeekColumn(spaces);
        if(col == m_n)
        {
            const int shape = MapEntryAt(e, spaces);
            if(shape < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(shape == 1)
            {
                e.Commit(spaces);
                m_child = new_ref<ns_l_block_map_entry>(GetParser(), m_env, m_n, m_map);
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;   //not an entry shape: close unconsumed, parent decides
        }
        if(col < m_n)
        {
            break;   //shallower: close unconsumed for the parent (D1)
        }
        throw Serious("yaml grammar: block mapping content latches deeper than the entry column");
    }
    //Finish: attach the wrap through the slot the parent pushed (the frame
    //owns no slot to pop, D4). The captured properties are restored first
    //so the attach applies them to the collection node (D8).
    e.m_tag = m_pendingTag;
    e.m_anchor = m_pendingAnchor;
    m_env->AttachCompleted(m_env->Wrap(m_map));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
