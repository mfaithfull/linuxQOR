// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "flow_collections.h"
#include "../charclass.h"
#include "../../model/string.h"
#include "../../model/number.h"

//Flow alias, flow sequence and content/node dispatcher productions
//(grammar section 7). Part 1 of the pair: c-flow-mapping and the flow-pair
//productions land in parts 2-3; their dispatcher branches in this file
//latch strictly (D7) until then. Every handler is phase-based and
//idempotent (D3): it consumes something or pops, and PopStep re-enters the
//parent through the engine loop.

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //1 = an s-separate(n,ctx) starts at the view front (inline white, or a
    //line-crossing start: break / valid comment), 0 = none does. Peek-only;
    //EOS is not a separator start (the caller's close check decides).
    int StartsSeparate(YamlEnv& e, EContext ctx)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return 0;
        }
        const uint32_t c = e.At(0);
        if(charclass::s_white(c))
        {
            return 1;
        }
        if(ctx == EContext::BLOCK_KEY || ctx == EContext::FLOW_KEY)
        {
            return 0;   //s-separate(key,c) is s-separate-in-line: white only
        }
        if(charclass::b_non_content(c))
        {
            return 1;
        }
        if(e.AtCommentStart())
        {
            return 1;
        }
        return 0;
    }

    //1 = the view front starts a c-flow-json-content production (a flow
    //collection open or a quote), 0 = it does not (including EOS and the
    //'{' open before the flow-mapping part lands its branch here).
    int JsonStartAt(YamlEnv& e)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return 0;
        }
        const uint32_t c = e.At(0);
        if(charclass::c_sequence_start(c) || charclass::c_single_quote(c)
            || charclass::c_double_quote(c))
        {
            return 1;
        }
        //The flow-mapping open routes through c-flow-json-content to
        //c-flow-mapping, landed in part 2 of this file.
        return charclass::c_mapping_start(c) ? 1 : 0;
    }

    //1 = the view front starts the c-ns-properties production ('!' tag or
    //'&' anchor), 0 = it does not.
    int PropertiesStartAt(YamlEnv& e)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return 0;
        }
        const uint32_t c = e.At(0);
        return (charclass::c_tag(c) || charclass::c_anchor(c)) ? 1 : 0;
    }

    //in-flow(c) from the grammar: the entries productions take FLOW-IN for
    //the line-crossing outer contexts and FLOW-KEY for the key contexts.
    EContext InFlowCtx(EContext ctx)
    {
        return (ctx == EContext::BLOCK_KEY || ctx == EContext::FLOW_KEY)
            ? EContext::FLOW_KEY : EContext::FLOW_IN;
    }

    //1 = c is ns-plain-safe for the context: FLOW-IN/FLOW-KEY take
    //ns-plain-safe-in (ns-char minus the flow indicators), the rest take
    //ns-plain-safe-out (ns-char).
    int NsPlainSafe(uint32_t c, EContext ctx)
    {
        if(!charclass::ns_char(c))
        {
            return 0;
        }
        if(ctx == EContext::FLOW_IN || ctx == EContext::FLOW_KEY)
        {
            return charclass::c_flow_indicator(c) ? 0 : 1;
        }
        return 1;
    }

    //Implicit-entry branch selector (lookahead only, D2): 0 = the empty-key
    //entry (':' at the front), 1 = the JSON key entry (a JSON content start,
    //directly or behind the properties), 2 = the YAML key entry, -1 = the
    //view ran out before the decision. The properties scan skips the tag
    //and anchor name tokens (white/break/flow-indicator stop set, like the
    //env's name readers) then classifies the content they prefix.
    int ImplicitEntryBranch(YamlEnv& e)
    {
        if(charclass::c_mapping_value(e.At(0)))
        {
            return 0;
        }
        if(JsonStartAt(e) == 1)
        {
            return 1;
        }
        if(PropertiesStartAt(e) != 1)
        {
            return 2;
        }
        size_t i = 0;
        for(int props = 0; props < 2; ++props)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return e.AtEnd() ? 2 : -1;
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
                    return e.AtEnd() ? 2 : -1;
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
                    return e.AtEnd() ? 2 : -1;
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
            return e.AtEnd() ? 2 : -1;
        }
        const uint32_t c = e.At(i);
        if(charclass::c_sequence_start(c) || charclass::c_mapping_start(c)
            || charclass::c_single_quote(c) || charclass::c_double_quote(c))
        {
            return 1;
        }
        return 2;
    }

    //Scalar rendering of the captured key slot for the model Pair's string
    //key. Collections and unrepresentable keys yield the empty string (the
    //model Pair keys are strings, the gate asserts structure, not text).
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

    //1 = the flow sequence entry ahead matches ns-flow-pair (the grammar
    //960 branch, productions 1064-1104): the '?' + indicator-guard
    //explicit form, or a c-mapping-value ':' following the implicit key
    //the pair entry productions require. The pair key is key-context: an
    //n = 0 node plus s-separate-in-line, so the ':' cannot sit behind a
    //line break the key did not fold into. 0 = a plain ns-flow-node entry
    //including scans that end on an unterminated node, which latch in the
    //node branch (D7); -1 = the view ran out before the decision. Peek
    //only, nothing consumed (D2).
    int PairAhead(YamlEnv& e)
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
}//anonymous namespace

//---- c-ns-alias-node ----

c_ns_alias_node::c_ns_alias_node(Parser* parser, YamlEnv* env) :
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

c_ns_alias_node::~c_ns_alias_node() noexcept = default;

void c_ns_alias_node::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-ns-alias-node ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_alias(e.At(0)))
    {
        throw Serious("yaml grammar: c-ns-alias-node expected an alias indicator '*'");
    }
    ref_of<model::yaml::Value>::type node;
    if(!e.ReadAlias(node))
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(node.IsNull())
    {
        throw Serious("yaml grammar: c-ns-alias-node resolved an unknown anchor");
    }
    //Spec aliasing: the SAME model node object attaches through the slot
    //the parent pushed, which is not popped (D4/D8).
    m_env->AttachCompleted(node);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- in-flow(n,c) ----

in_flow::in_flow(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

in_flow::~in_flow() noexcept = default;

void in_flow::Run()
{
    if(m_phase == 0)
    {
        //The grammar's inner context: FLOW-IN for the line-crossing outer
        //contexts, FLOW-KEY for the key contexts.
        const EContext inner = (m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
            ? EContext::FLOW_KEY : EContext::FLOW_IN;
        m_child = new_ref<ns_s_flow_seq_entries>(GetParser(), m_env, m_n, inner);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-flow-sequence(n,c) ----

c_flow_sequence::c_flow_sequence(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

c_flow_sequence::~c_flow_sequence() noexcept = default;

void c_flow_sequence::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_phase == 0)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: c-flow-sequence ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::c_sequence_start(e.At(0)))
            {
                throw Serious("yaml grammar: c-flow-sequence expected a sequence start '['");
            }
            e.Commit(1);
            //The collection node owns the properties c-ns-properties landed
            //in front of the '[': capture them so the entry nodes cannot
            //consume them through their own attaches (D8).
            m_pendingTag = e.m_props.m_tag;
            m_pendingAnchor = e.m_props.m_anchor;
            e.m_props.m_tag.clear();
            e.m_props.m_anchor.clear();
            //One SeqItem slot for the whole sequence, reused across sibling
            //entries (D4); the container exists from open, so the finish's
            //wrap also covers the empty collection.
            m_seq = new_ref<model::yaml::Sequence>();
            YamlEnv::Pending slot;
            slot.m_kind = YamlEnv::Pending::SeqItem;
            slot.m_seq = m_seq;
            m_env->PushSlot(slot);
            m_phase = 1;
            continue;
        }
        if(m_phase == 1)
        {
            if(StartsSeparate(e, m_ctx))
            {
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 2;
        }
        if(m_phase == 2)
        {
            //in-flow? is taken unless the close or EOS follows; at EOS the
            //close check below reports the unclosed flow (D7).
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    m_phase = 3;
                    continue;
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::c_sequence_end(e.At(0)))
            {
                m_child = new_ref<in_flow>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 3;
        }
        //phase 3: c-sequence-end, then the finish.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: unclosed flow sequence at end of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::c_sequence_end(e.At(0)))
        {
            throw Serious("yaml grammar: c-flow-sequence expected a sequence end ']'");
        }
        e.Commit(1);
        if(m_seq.IsNull())
        {
            //Null-container guard: wrap an empty container when none was
            //ever opened.
            m_seq = new_ref<model::yaml::Sequence>();
        }
        //The pusher pops its own slot, then the wrap attaches through the
        //slot the parent pushed, which is not popped (D4). The captured
        //properties are restored to the env first so the attach applies
        //them to the collection node and registers its anchor (D8).
        m_env->PopSlot();
        e.m_props.m_tag = m_pendingTag;
        e.m_props.m_anchor = m_pendingAnchor;
        m_env->AttachCompleted(m_env->Wrap(m_seq));
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

//---- ns-s-flow-seq-entries(n,c) ----

ns_s_flow_seq_entries::ns_s_flow_seq_entries(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

ns_s_flow_seq_entries::~ns_s_flow_seq_entries() noexcept = default;

void ns_s_flow_seq_entries::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<ns_flow_seq_entry>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    for(;;)
    {
        if(m_phase == 1)
        {
            if(StartsSeparate(e, m_ctx))
            {
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 2;
        }
        if(m_phase == 2)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: unclosed flow sequence at end of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t c = e.At(0);
            if(charclass::c_sequence_end(c))
            {
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            if(charclass::c_collect_entry(c))
            {
                e.Commit(1);
                m_phase = 3;
            }
            else
            {
                throw Serious("yaml grammar: ns-s-flow-seq-entries expected a collect entry ',' or a sequence end");
            }
        }
        if(m_phase == 3)
        {
            if(StartsSeparate(e, m_ctx))
            {
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 4;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 4;
        }
        //phase 4: the right-recursive ns-s-flow-seq-entries? branch: another
        //entry unless the close follows (trailing comma).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: unclosed flow sequence at end of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::c_sequence_end(e.At(0)))
        {
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<ns_flow_seq_entry>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 1;   //stay: re-loop after each sibling entry
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
}

//---- ns-flow-seq-entry(n,c) ----

ns_flow_seq_entry::ns_flow_seq_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

ns_flow_seq_entry::~ns_flow_seq_entry() noexcept = default;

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

//---- ns-flow-yaml-content(n,c) ----

ns_flow_yaml_content::ns_flow_yaml_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

ns_flow_yaml_content::~ns_flow_yaml_content() noexcept = default;

void ns_flow_yaml_content::Run()
{
    if(m_phase == 0)
    {
        m_child = new_ref<ns_plain>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-flow-json-content(n,c) ----

c_flow_json_content::c_flow_json_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

c_flow_json_content::~c_flow_json_content() noexcept = default;

void c_flow_json_content::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-flow-json-content ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const uint32_t c = e.At(0);
        if(charclass::c_sequence_start(c))
        {
            m_child = new_ref<c_flow_sequence>(GetParser(), m_env, m_n, m_ctx);
        }
        else if(charclass::c_mapping_start(c))
        {
            m_child = new_ref<c_flow_mapping>(GetParser(), m_env, m_n, m_ctx);
        }
        else if(charclass::c_single_quote(c))
        {
            m_child = new_ref<c_single_quoted>(GetParser(), m_env, m_n, m_ctx);
        }
        else if(charclass::c_double_quote(c))
        {
            m_child = new_ref<c_double_quoted>(GetParser(), m_env, m_n, m_ctx);
        }
        else
        {
            throw Serious("yaml grammar: c-flow-json-content expected a JSON content start");
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-flow-content(n,c) ----

ns_flow_content::ns_flow_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

ns_flow_content::~ns_flow_content() noexcept = default;

void ns_flow_content::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0 && e.AtEnd())
        {
            //Neither content production matches EOS: e-node owns that.
            throw Serious("yaml grammar: ns-flow-content ran out of input");
        }
        if(JsonStartAt(e) == 1)
        {
            m_child = new_ref<c_flow_json_content>(GetParser(), m_env, m_n, m_ctx);
        }
        else
        {
            m_child = new_ref<ns_flow_yaml_content>(GetParser(), m_env, m_n, m_ctx);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-flow-yaml-node(n,c) ----

ns_flow_yaml_node::ns_flow_yaml_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

ns_flow_yaml_node::~ns_flow_yaml_node() noexcept = default;

void ns_flow_yaml_node::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0 && e.AtEnd())
        {
            throw Serious("yaml grammar: ns-flow-yaml-node ran out of input");
        }
        if(e.ViewSize() > 0 && charclass::c_alias(e.At(0)))
        {
            m_child = new_ref<c_ns_alias_node>(GetParser(), m_env);
            m_phase = 2;   //node complete when the child completes
        }
        else if(PropertiesStartAt(e) == 1)
        {
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 1;
        }
        else
        {
            m_child = new_ref<ns_flow_yaml_content>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 2;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //Properties are complete: s-separate plus content when a separator
        //starts, otherwise the empty scalar (which applies the pending
        //property through the env, D8).
        if(StartsSeparate(e, m_ctx) == 1)
        {
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 10;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_child = new_ref<e_scalar>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        m_child = new_ref<ns_flow_yaml_content>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-flow-json-node(n,c) ----

c_flow_json_node::c_flow_json_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

c_flow_json_node::~c_flow_json_node() noexcept = default;

void c_flow_json_node::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0 && e.AtEnd())
        {
            throw Serious("yaml grammar: c-flow-json-node ran out of input");
        }
        if(PropertiesStartAt(e) == 1)
        {
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(JsonStartAt(e) == 1)
        {
            m_child = new_ref<c_flow_json_content>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        throw Serious("yaml grammar: c-flow-json-node expected a JSON content start or properties");
    }
    if(m_phase == 1)
    {
        //The properties branch: the s-separate is mandatory (the grammar
        //only applies the properties with a separator in front of the
        //JSON content); latching without one is the strict route (D7).
        if(StartsSeparate(e, m_ctx) != 1)
        {
            throw Serious("yaml grammar: c-flow-json-node expected s-separate after properties");
        }
        m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 10;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        m_child = new_ref<c_flow_json_content>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-flow-node(n,c) ----

ns_flow_node::ns_flow_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

ns_flow_node::~ns_flow_node() noexcept = default;

void ns_flow_node::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0 && e.AtEnd())
        {
            throw Serious("yaml grammar: ns-flow-node ran out of input");
        }
        if(e.ViewSize() > 0 && charclass::c_alias(e.At(0)))
        {
            m_child = new_ref<c_ns_alias_node>(GetParser(), m_env);
            m_phase = 2;   //node complete when the child completes
        }
        else if(PropertiesStartAt(e) == 1)
        {
            m_child = new_ref<c_ns_properties>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 1;
        }
        else
        {
            m_child = new_ref<ns_flow_content>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 2;
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //Properties are complete: s-separate plus content when a separator
        //starts, otherwise the empty scalar (which applies the pending
        //property through the env, D8).
        if(StartsSeparate(e, m_ctx) == 1)
        {
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 10;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_child = new_ref<e_scalar>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        m_child = new_ref<ns_flow_content>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-flow-mapping(n,c) ----

c_flow_mapping::c_flow_mapping(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

c_flow_mapping::~c_flow_mapping() noexcept = default;

void c_flow_mapping::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_phase == 0)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: c-flow-mapping ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::c_mapping_start(e.At(0)))
            {
                throw Serious("yaml grammar: c-flow-mapping expected a mapping start '{'");
            }
            e.Commit(1);
            //The collection node owns the properties c-ns-properties landed
            //in front of the '{': capture them so the entry nodes cannot
            //consume them through their own attaches (D8).
            m_pendingTag = e.m_props.m_tag;
            m_pendingAnchor = e.m_props.m_anchor;
            e.m_props.m_tag.clear();
            e.m_props.m_anchor.clear();
            //The container exists from open; the finish's wrap also covers
            //the empty mapping. No slot is pushed here: each entry pushes
            //and pops its own MapPair slot (D4).
            m_map = new_ref<model::yaml::Mapping>();
            m_phase = 1;
            continue;
        }
        if(m_phase == 1)
        {
            if(StartsSeparate(e, m_ctx))
            {
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 2;
        }
        if(m_phase == 2)
        {
            //The entries are taken unless the close or EOS follows; at EOS
            //the close check below reports the unclosed flow (D7).
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    m_phase = 3;
                    continue;
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::c_mapping_end(e.At(0)))
            {
                m_child = new_ref<ns_s_flow_map_entries>(GetParser(), m_env, m_n,
                    InFlowCtx(m_ctx), m_map);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 3;
        }
        //phase 3: c-mapping-end, then the finish.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: unclosed flow mapping at end of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::c_mapping_end(e.At(0)))
        {
            throw Serious("yaml grammar: c-flow-mapping expected a mapping end '}'");
        }
        e.Commit(1);
        if(m_map.IsNull())
        {
            //Null-container guard: wrap an empty container when none was
            //ever opened.
            m_map = new_ref<model::yaml::Mapping>();
        }
        //The wrap attaches through the slot the parent pushed, which is not
        //popped here (D4). The captured properties are restored to the env
        //first so the attach applies them to the collection node and
        //registers its anchor (D8).
        e.m_props.m_tag = m_pendingTag;
        e.m_props.m_anchor = m_pendingAnchor;
        m_env->AttachCompleted(m_env->Wrap(m_map));
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

//---- ns-s-flow-map-entries(n,c) ----

ns_s_flow_map_entries::ns_s_flow_map_entries(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

ns_s_flow_map_entries::~ns_s_flow_map_entries() noexcept = default;

void ns_s_flow_map_entries::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<ns_flow_map_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    for(;;)
    {
        if(m_phase == 1)
        {
            if(StartsSeparate(e, m_ctx))
            {
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 2;
        }
        if(m_phase == 2)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: unclosed flow mapping at end of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t c = e.At(0);
            if(charclass::c_mapping_end(c))
            {
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            if(charclass::c_collect_entry(c))
            {
                e.Commit(1);
                m_phase = 3;
            }
            else
            {
                throw Serious("yaml grammar: ns-s-flow-map-entries expected a collect entry ',' or a mapping end");
            }
        }
        if(m_phase == 3)
        {
            if(StartsSeparate(e, m_ctx))
            {
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 4;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 4;
        }
        //phase 4: the right-recursive ns-s-flow-map-entries? branch: another
        //entry unless the close follows (trailing comma).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: unclosed flow mapping at end of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::c_mapping_end(e.At(0)))
        {
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<ns_flow_map_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
        m_phase = 1;   //stay: re-loop after each sibling entry
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
}

//---- ns-flow-map-entry(n,c) ----

ns_flow_map_entry::ns_flow_map_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

ns_flow_map_entry::~ns_flow_map_entry() noexcept = default;

void ns_flow_map_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(2);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-flow-map-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::c_mapping_key(e.At(0)))
        {
            //c-mapping-key counts as the indicator only when no non-white
            //char follows it; otherwise '?' starts a plain scalar.
            int indicator = 0;
            if(e.ViewSize() < 2)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                indicator = 1;
            }
            else
            {
                const uint32_t c = e.At(1);
                indicator = (charclass::s_white(c) || charclass::b_break(c)) ? 1 : 0;
            }
            if(indicator == 1)
            {
                e.Commit(1);
                e.Ensure(1);
                if(e.ViewSize() == 0)
                {
                    if(e.AtEnd())
                    {
                        throw Serious("yaml grammar: ns-flow-map-entry expected s-separate after a mapping key indicator");
                    }
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                if(!StartsSeparate(e, m_ctx))
                {
                    throw Serious("yaml grammar: ns-flow-map-entry expected s-separate after a mapping key indicator");
                }
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 10;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_child = new_ref<ns_flow_map_implicit_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        m_child = new_ref<ns_flow_map_explicit_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-flow-map-explicit-entry(n,c) ----

ns_flow_map_explicit_entry::ns_flow_map_explicit_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

ns_flow_map_explicit_entry::~ns_flow_map_explicit_entry() noexcept = default;

void ns_flow_map_explicit_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: unclosed flow mapping at end of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const uint32_t c = e.At(0);
        if(charclass::c_collect_entry(c) || charclass::c_mapping_end(c))
        {
            //e-node e-node: the null-key, null-value pair. The key e-node
            //attaches into the capture slot; the value e-node into the
            //pair itself (D4).
            m_pair = new_ref<model::yaml::Pair>();
            m_map->m_pairs.push_back(m_pair);
            m_capture = new_ref<model::yaml::Pair>();
            YamlEnv::Pending slot;
            slot.m_kind = YamlEnv::Pending::MapPair;
            slot.m_pair = m_capture;
            m_env->PushSlot(slot);
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_child = new_ref<ns_flow_map_implicit_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
        m_phase = 3;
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
        m_child = new_ref<e_node>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        m_env->PopSlot();
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-flow-map-implicit-entry(n,c) ----

ns_flow_map_implicit_entry::ns_flow_map_implicit_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

ns_flow_map_implicit_entry::~ns_flow_map_implicit_entry() noexcept = default;

void ns_flow_map_implicit_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-flow-map-implicit-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int branch = ImplicitEntryBranch(e);
        if(branch < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        switch(branch)
        {
        case 0:
            m_child = new_ref<c_ns_flow_map_empty_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        case 1:
            m_child = new_ref<c_ns_flow_map_json_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        default:
            m_child = new_ref<ns_flow_map_yaml_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-flow-map-yaml-key-entry(n,c) ----

ns_flow_map_yaml_key_entry::ns_flow_map_yaml_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

ns_flow_map_yaml_key_entry::~ns_flow_map_yaml_key_entry() noexcept = default;

void ns_flow_map_yaml_key_entry::Run()
{
    YamlEnv& e = *m_env;
    //The value half of the pair always attaches through the entry's own
    //MapPair slot (D4).
    auto valueSlot = [this]
    {
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_pair;
        m_env->PushSlot(slot);
    };
    if(m_phase == 0)
    {
        //The pair is created and appended at entry; the key node attaches
        //through the throwaway capture slot so its pending anchor/tag apply
        //normally (D8).
        m_pair = new_ref<model::yaml::Pair>();
        m_map->m_pairs.push_back(m_pair);
        m_capture = new_ref<model::yaml::Pair>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_capture;
        m_env->PushSlot(slot);
        m_child = new_ref<ns_flow_yaml_node>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_env->PopSlot();
        m_pair->SetKey(PairKeyText(m_capture->GetValue()));
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            //EOS after the key: the e-node value alternative; the parent
            //reports the unclosed flow (D7).
            valueSlot();
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 4;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::c_mapping_value(e.At(0)))
        {
            valueSlot();
            m_child = new_ref<c_ns_flow_map_separate_value>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(StartsSeparate(e, m_ctx) == 1)
        {
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        //Neither the separator nor ':' follows: the e-node value
        //alternative (whatever follows then latches at the entry chain).
        valueSlot();
        m_child = new_ref<e_node>(GetParser(), m_env);
        m_phase = 4;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            valueSlot();
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 4;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::c_mapping_value(e.At(0)))
        {
            valueSlot();
            m_child = new_ref<c_ns_flow_map_separate_value>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        valueSlot();
        m_child = new_ref<e_node>(GetParser(), m_env);
        m_phase = 4;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 3/4: the value alternative is complete; the entry pops the slot
    //it pushed (D4).
    m_env->PopSlot();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-ns-flow-map-empty-key-entry(n,c) ----

c_ns_flow_map_empty_key_entry::c_ns_flow_map_empty_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

c_ns_flow_map_empty_key_entry::~c_ns_flow_map_empty_key_entry() noexcept = default;

void c_ns_flow_map_empty_key_entry::Run()
{
    if(m_phase == 0)
    {
        m_pair = new_ref<model::yaml::Pair>();
        m_map->m_pairs.push_back(m_pair);
        //The null key e-node attaches through the capture slot; pending
        //properties (if any) apply to it there (D8).
        m_capture = new_ref<model::yaml::Pair>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_capture;
        m_env->PushSlot(slot);
        m_child = new_ref<e_node>(GetParser(), m_env);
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
        m_child = new_ref<c_ns_flow_map_separate_value>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_env->PopSlot();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-ns-flow-map-separate-value(n,c) ----

c_ns_flow_map_separate_value::c_ns_flow_map_separate_value(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

c_ns_flow_map_separate_value::~c_ns_flow_map_separate_value() noexcept = default;

void c_ns_flow_map_separate_value::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_phase == 0)
        {
            e.Ensure(2);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: c-ns-flow-map-separate-value ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::c_mapping_value(e.At(0)))
            {
                throw Serious("yaml grammar: c-ns-flow-map-separate-value expected ':'");
            }
            if(e.ViewSize() < 2)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
            }
            else if(NsPlainSafe(e.At(1), m_ctx))
            {
                //The grammar's ns-plain-safe(c] lookahead: this ':' can
                //only belong to a plain scalar, so the separate-value
                //production does not match here (D7).
                throw Serious("yaml grammar: ':' cannot separate a flow mapping value here (D7)");
            }
            e.Commit(1);
            m_phase = 1;
            continue;
        }
        if(m_phase == 1)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t c = e.At(0);
            if(charclass::c_mapping_end(c) || charclass::c_collect_entry(c))
            {
                //The close or a collect entry follows: the e-node value.
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(StartsSeparate(e, m_ctx) == 1)
            {
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_phase == 2)
        {
            //After the separator: the close or a collect entry (or EOS)
            //leaves the e-node value, anything else the value node.
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t c = e.At(0);
            if(charclass::c_mapping_end(c) || charclass::c_collect_entry(c))
            {
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        //phase 3: the value is complete; this production owns no slot (D4).
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

//---- c-ns-flow-map-json-key-entry(n,c) ----

c_ns_flow_map_json_key_entry::c_ns_flow_map_json_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

c_ns_flow_map_json_key_entry::~c_ns_flow_map_json_key_entry() noexcept = default;

void c_ns_flow_map_json_key_entry::Run()
{
    YamlEnv& e = *m_env;
    auto valueSlot = [this]
    {
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_pair;
        m_env->PushSlot(slot);
    };
    if(m_phase == 0)
    {
        m_pair = new_ref<model::yaml::Pair>();
        m_map->m_pairs.push_back(m_pair);
        m_capture = new_ref<model::yaml::Pair>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_capture;
        m_env->PushSlot(slot);
        m_child = new_ref<c_flow_json_node>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_env->PopSlot();
        m_pair->SetKey(PairKeyText(m_capture->GetValue()));
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            valueSlot();
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 4;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::c_mapping_value(e.At(0)))
        {
            valueSlot();
            m_child = new_ref<c_ns_flow_map_adjacent_value>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(StartsSeparate(e, m_ctx) == 1)
        {
            m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        valueSlot();
        m_child = new_ref<e_node>(GetParser(), m_env);
        m_phase = 4;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            valueSlot();
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 4;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::c_mapping_value(e.At(0)))
        {
            valueSlot();
            m_child = new_ref<c_ns_flow_map_adjacent_value>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        valueSlot();
        m_child = new_ref<e_node>(GetParser(), m_env);
        m_phase = 4;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_env->PopSlot();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-ns-flow-map-adjacent-value(n,c) ----

c_ns_flow_map_adjacent_value::c_ns_flow_map_adjacent_value(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

c_ns_flow_map_adjacent_value::~c_ns_flow_map_adjacent_value() noexcept = default;

void c_ns_flow_map_adjacent_value::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_phase == 0)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: c-ns-flow-map-adjacent-value ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::c_mapping_value(e.At(0)))
            {
                throw Serious("yaml grammar: c-ns-flow-map-adjacent-value expected ':'");
            }
            //The JSON key form takes ':' with no plain-safe lookahead:
            //{"a":1} is valid here.
            e.Commit(1);
            m_phase = 1;
            continue;
        }
        if(m_phase == 1)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t c = e.At(0);
            if(charclass::c_mapping_end(c) || charclass::c_collect_entry(c))
            {
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(StartsSeparate(e, m_ctx) == 1)
            {
                m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_phase == 2)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(!e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t c = e.At(0);
            if(charclass::c_mapping_end(c) || charclass::c_collect_entry(c))
            {
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_child = new_ref<ns_flow_node>(GetParser(), m_env, m_n, m_ctx);
            m_phase = 3;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        //phase 3: the value alternative is complete; no slot of its own.
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

//---- ns-flow-pair(n,c) ----

ns_flow_pair::ns_flow_pair(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

ns_flow_pair::~ns_flow_pair() noexcept = default;

void ns_flow_pair::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_phase == 0)
        {
            e.Ensure(2);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: ns-flow-pair ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            //The mapping receives its one pair from the branch; created at
            //entry so the finish's wrap is always defined.
            m_map = new_ref<model::yaml::Mapping>();
            if(charclass::c_mapping_key(e.At(0)))
            {
                if(e.ViewSize() < 2 && !e.AtEnd())
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                bool indicator = true;   //'?' at EOS: no non-white follower
                if(e.ViewSize() >= 2)
                {
                    indicator = charclass::s_white(e.At(1))
                        || charclass::b_non_content(e.At(1));
                }
                if(indicator)
                {
                    //c-mapping-key s-separate(n,c) ns-flow-map-explicit-
                    //entry(n,c): the separator is mandatory (s-separate
                    //latches when none starts, D7).
                    e.Commit(1);
                    m_child = new_ref<s_separate>(GetParser(), m_env, m_n, m_ctx);
                    m_phase = 1;
                    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                    m_result.code = Result::MORE_DATA;
                    return;
                }
            }
            m_child = new_ref<ns_flow_pair_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_phase == 1)
        {
            //The reused mapping production lands the pair through the
            //entry's mapping (D1); its e-node form covers '? : v'.
            m_child = new_ref<ns_flow_map_explicit_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        //phase 2: the pair landed in m_map; attach Wrap(map) through the
        //slot the parent pushed (the sequence's reused SeqItem slot),
        //popping nothing of its own (D4).
        m_env->AttachCompleted(m_env->Wrap(m_map));
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

//---- ns-flow-pair-entry(n,c) ----

ns_flow_pair_entry::ns_flow_pair_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
    const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

ns_flow_pair_entry::~ns_flow_pair_entry() noexcept = default;

void ns_flow_pair_entry::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: ns-flow-pair-entry ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        //The same bounded property-skipping selector as the flow mapping's
        //implicit entry: ':' front = empty-key form (reused production,
        //D1), JSON content start = the JSON key entry, else YAML key.
        switch(ImplicitEntryBranch(e))
        {
        case -1:
            m_result.code = Result::MORE_DATA;
            return;
        case 0:
            m_child = new_ref<c_ns_flow_map_empty_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        case 1:
            m_child = new_ref<c_ns_flow_pair_json_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        default:
            m_child = new_ref<ns_flow_pair_yaml_key_entry>(GetParser(), m_env, m_n, m_ctx, m_map);
            break;
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-flow-pair-yaml-key-entry(n,c) ----

ns_flow_pair_yaml_key_entry::ns_flow_pair_yaml_key_entry(Parser* parser, YamlEnv* env, size_t n,
    EContext ctx, const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

ns_flow_pair_yaml_key_entry::~ns_flow_pair_yaml_key_entry() noexcept = default;

void ns_flow_pair_yaml_key_entry::Run()
{
    if(m_phase == 0)
    {
        //The pair is created and appended to the pair production's
        //mapping; the key node attaches through the throwaway capture
        //slot so its pending anchor/tag apply normally (D8).
        m_pair = new_ref<model::yaml::Pair>();
        m_map->m_pairs.push_back(m_pair);
        m_capture = new_ref<model::yaml::Pair>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_capture;
        m_env->PushSlot(slot);
        m_child = new_ref<ns_s_implicit_yaml_key>(GetParser(), m_env, EContext::FLOW_KEY);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_env->PopSlot();
        m_pair->SetKey(PairKeyText(m_capture->GetValue()));
        //The pair dispatch already established that a ':' follows the
        //key, so the reused separate-value chain is pushed directly (it
        //latches when the shape turns out wrong, D7).
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_pair;
        m_env->PushSlot(slot);
        m_child = new_ref<c_ns_flow_map_separate_value>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_env->PopSlot();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-ns-flow-pair-json-key-entry(n,c) ----

c_ns_flow_pair_json_key_entry::c_ns_flow_pair_json_key_entry(Parser* parser, YamlEnv* env,
    size_t n, EContext ctx, const ref_of<model::yaml::Mapping>::type& map) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_map(map)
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

c_ns_flow_pair_json_key_entry::~c_ns_flow_pair_json_key_entry() noexcept = default;

void c_ns_flow_pair_json_key_entry::Run()
{
    if(m_phase == 0)
    {
        m_pair = new_ref<model::yaml::Pair>();
        m_map->m_pairs.push_back(m_pair);
        m_capture = new_ref<model::yaml::Pair>();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_capture;
        m_env->PushSlot(slot);
        m_child = new_ref<c_s_implicit_json_key>(GetParser(), m_env, EContext::FLOW_KEY);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_env->PopSlot();
        m_pair->SetKey(PairKeyText(m_capture->GetValue()));
        //JSON key form: the reused adjacent-value chain takes the ':'
        //with no plain-safe lookahead.
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::MapPair;
        slot.m_pair = m_pair;
        m_env->PushSlot(slot);
        m_child = new_ref<c_ns_flow_map_adjacent_value>(GetParser(), m_env, m_n, m_ctx);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_env->PopSlot();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-s-implicit-yaml-key(c) ----

ns_s_implicit_yaml_key::ns_s_implicit_yaml_key(Parser* parser, YamlEnv* env, EContext ctx) :
    ParserState(parser), m_env(env), m_ctx(ctx)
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

ns_s_implicit_yaml_key::~ns_s_implicit_yaml_key() noexcept = default;

void ns_s_implicit_yaml_key::Run()
{
    YamlEnv& e = *m_env;
    //The grammar's 1024-character ceiling, measured over everything this
    //production commits (properties and content included).
    auto ceiling = [&e, this]()
    {
        if(e.ConsumedTotal() - m_start > 1024)
        {
            throw Serious("yaml grammar: implicit key exceeds 1024 characters");
        }
    };
    for(;;)
    {
        if(m_phase == 0)
        {
            m_start = e.ConsumedTotal();
            //n = 0: no line-crossing separator inside an implicit key.
            m_child = new_ref<ns_flow_yaml_node>(GetParser(), m_env, 0, m_ctx);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_phase == 1)
        {
            ceiling();
            if(StartsSeparate(e, EContext::FLOW_KEY) == 1)
            {
                m_child = new_ref<s_separate_in_line>(GetParser(), m_env);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        ceiling();
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

//---- c-s-implicit-json-key(c) ----

c_s_implicit_json_key::c_s_implicit_json_key(Parser* parser, YamlEnv* env, EContext ctx) :
    ParserState(parser), m_env(env), m_ctx(ctx)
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

c_s_implicit_json_key::~c_s_implicit_json_key() noexcept = default;

void c_s_implicit_json_key::Run()
{
    YamlEnv& e = *m_env;
    auto ceiling = [&e, this]()
    {
        if(e.ConsumedTotal() - m_start > 1024)
        {
            throw Serious("yaml grammar: implicit key exceeds 1024 characters");
        }
    };
    for(;;)
    {
        if(m_phase == 0)
        {
            m_start = e.ConsumedTotal();
            //n = 0, and the JSON node's own properties/separator
            //discipline per c-flow-json-node.
            m_child = new_ref<c_flow_json_node>(GetParser(), m_env, 0, m_ctx);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_phase == 1)
        {
            ceiling();
            if(StartsSeparate(e, EContext::FLOW_KEY) == 1)
            {
                m_child = new_ref<s_separate_in_line>(GetParser(), m_env);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        ceiling();
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
}

}}}//qor::protocols::yaml
