// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include <cstdio>

#include "document.h"
#include "directives.h"
#include "../charclass.h"
#include "../nodes/document.h"

//Document stream productions (grammar section 9, lines 1491-1574). The
//stream frame drives prefix/document/suffix per the production; each
//document gets one RootDoc slot (pushed here, popped here when the
//document child completes). On completion the stream stamps the
//document-scoped %YAML version on the root node and emits one DocumentNode
//per document onto the parser's node stack (MakeDocumentNode), so every
//document in the stream reaches the reader, not just the last. Every
//handler is phase-based and idempotent (D3); the document marker lookahead
//is strict (D7): '---'/'...' match only as whole marker lines, and the
//bare document's content never crosses one. The s-l+block-node(-1,BLOCK-IN)
//dispatcher is absorbed into l_bare_document on the landed class set (see
//the header).

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //1 = the view front is a c-document-end marker: '...' not followed by
    //a non-ws char ('....' and '...x' are plain content, not markers);
    //0 = not a marker, -1 = more data needed. Nothing consumed.
    int DotsMarkerAt(YamlEnv& e)
    {
        e.Ensure(3);
        if(e.ViewSize() < 3)
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(!(e.At(0) == '.' && e.At(1) == '.' && e.At(2) == '.'))
        {
            return 0;
        }
        e.Ensure(4);
        if(e.ViewSize() < 4)
        {
            return e.AtEnd() ? 1 : -1;   //'...' at EOS is a legal marker
        }
        const uint32_t nxt = e.At(3);
        return (YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt)) ? 1 : 0;
    }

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

    //1 = the content line at offset off starts a block map entry: the '?'
    //explicit indicator followed by white/EOL/EOS, or a c-mapping-value
    //':' (followed by white/EOL/EOS) somewhere on the rest of the line
    //with quoted spans and comments skipped. 0 = no, -1 = more data.
    //Nothing consumed. The env's line-scan owns the whole decision
    //('?' shape included): keeping a second '?' check here diverged
    //from it (the ns-plain-first '?content' key case).
    int MapEntryAt(YamlEnv& e, size_t off)
    {
        return e.PeekKeyColon(off);
    }

    //1 = the content line at offset off carries only c-ns-properties
    //tokens: up to two '!'/'&' lead tokens followed by nothing but
    //s-white/comment/EOL/EOS (the node itself is on a later line, so the
    //properties need the block-node machine, not the flow/plain one).
    //0 = the line starts with something else or carries inline content
    //after the properties (the existing flow/plain route handles those).
    //-1 = more data. Nothing consumed; bounded line scan (D2).
    int PropsOnlyLineAt(YamlEnv& e, size_t off)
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
            if(lead != '!' /*c-tag*/ && lead != '&' /*c-anchor*/)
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
                if(YamlEnv::IsSpace(t) || YamlEnv::IsEol(t) || t == '#')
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
            if(YamlEnv::IsEol(nx) || nx == '#')
            {
                return 1;
            }
        }
        return 0;
    }

    //Push one RootDoc attachment slot on the env's slot stack (the node
    //the document produces lands in YamlEnv::m_lastDoc). Anchors are scoped
    //to their document (YAML 1.2 section 6.10.2: "anchor names are unique
    //inside a single document... two documents may use the same anchor name
    //independently"), so each new document starts with an empty anchor
    //table; an alias in a later document may not resolve an anchor defined
    //in an earlier one. Directive state is scoped the same way (YAML 1.2
    //section 6.8: "the scope of a directive is a single document... after
    //the end of that document, the directives... are no longer in scope"),
    //so the version frame and the document-scope frame (%TAG handles,
    //anchors) are reset per document (the reset runs before the document's
    //own directives are parsed): a shorthand tag in a later document may
    //not resolve a handle declared in an earlier one, its %TAG duplicate
    //check starts fresh, and the version-directive state does not carry
    //over.
    void PushDocSlot(YamlEnv& e)
    {
        e.m_docScope.Reset();
        e.m_version.Reset();
        YamlEnv::Pending slot;
        slot.m_kind = YamlEnv::Pending::RootDoc;
        e.PushSlot(slot);
    }
}

//---- l-document-prefix ----

l_document_prefix::l_document_prefix(Parser* parser, YamlEnv* env) :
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

l_document_prefix::~l_document_prefix() noexcept = default;

void l_document_prefix::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-byte-order-mark? at the stream position.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == 0xFEFF /*c-byte-order-mark*/)
        {
            e.Commit(1);
        }
        m_phase = 1;
    }
    //l-comment*: blank lines, comment lines and trailing s-white, stopping
    //at a content column or EOS without consuming it (the env helper).
    e.SkipBlankLines();
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-directives-end ----

c_directives_end::c_directives_end(Parser* parser, YamlEnv* env) :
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

c_directives_end::~c_directives_end() noexcept = default;

void c_directives_end::Run()
{
    YamlEnv& e = *m_env;
    //The env's strict marker probe (three '-' plus the ws/b-char/EOS
    //lookahead; a fourth '-' is not a marker).
    const int marker = e.AtDocMarker();
    if(marker < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(marker != 1)
    {
        throw Serious("yaml grammar: c-directives-end expected '---'");
    }
    e.Commit(3);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-document-end ----

c_document_end::c_document_end(Parser* parser, YamlEnv* env) :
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

c_document_end::~c_document_end() noexcept = default;

void c_document_end::Run()
{
    YamlEnv& e = *m_env;
    const int marker = DotsMarkerAt(e);
    if(marker < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(marker != 1)
    {
        throw Serious("yaml grammar: c-document-end expected '...'");
    }
    e.Commit(3);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-document-suffix ----

l_document_suffix::l_document_suffix(Parser* parser, YamlEnv* env) :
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

l_document_suffix::~l_document_suffix() noexcept = default;

void l_document_suffix::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //c-document-end: this class is pushed only where the suffix is
        //required, so a non-marker front is the caller's bug or invalid
        //input (latch, D7).
        const int marker = DotsMarkerAt(e);
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker != 1)
        {
            throw Serious("yaml grammar: l-document-suffix expected '...'");
        }
        e.Commit(3);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //s-l-comments done: the front is a content line start, a marker line
    //or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-forbidden ----

c_forbidden::c_forbidden(Parser* parser, YamlEnv* env) :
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

c_forbidden::~c_forbidden() noexcept = default;

void c_forbidden::Run()
{
    YamlEnv& e = *m_env;
    //Called at a content-line start inside node content: a complete
    //document marker there is c-forbidden content (D7 latch); anything
    //else passes without consuming.
    const int dash = e.AtDocMarker();
    if(dash < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    const int dots = DotsMarkerAt(e);
    if(dots < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(dash == 1 || dots == 1)
    {
        throw Serious("yaml grammar: c-forbidden document marker inside content");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-bare-document ----

l_bare_document::l_bare_document(Parser* parser, YamlEnv* env) :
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

l_bare_document::~l_bare_document() noexcept = default;

void l_bare_document::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //Absorbed s-l+block-node lead: a marker line, EOS or a bare
        //comment/break line at the front empties the node and leaves the
        //position unconsumed for the stream loop (the grammar's
        //"excluding c-forbidden content" boundary).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 8;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker == 1 || YamlEnv::IsEol(e.At(0)) || e.AtCommentStart())
        {
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 8;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //Node dispatch at the content line (D2 probes, nothing consumed):
        //block scalar header, block collection frame, or the flow/plain
        //node; a frame or scalar chain ends at the next content line or
        //EOS, so those branches finish straight away.
        size_t ind = 0;
        const int scan = ScanIndent(e, ind);
        if(scan < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(scan == 0)
        {
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 8;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_n = ind;
        if(e.At(ind) == '!' /*c-tag*/ || e.At(ind) == '&' /*c-anchor*/)
        {
            //A properties-only line in front of the document node: the
            //block-node machine lands the tag/anchor in the env and the
            //node on the following line carries them (D8 capture at the
            //frame open). Lines with inline content after the properties
            //keep the flow/plain route below (they already pass).
            const int props = PropsOnlyLineAt(e, ind);
            if(props < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(props == 1)
            {
                e.Commit(ind);
                m_child = new_ref<c_ns_properties>(GetParser(), m_env, 0, EContext::BLOCK_IN);
                m_phase = 10;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        if(e.At(ind) == '|' /*c-literal*/ || e.At(ind) == '>' /*c-folded*/)
        {
            m_folded = (e.At(ind) == '>');
            e.Commit(ind + 1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 2;
        }
        else
        {
            const int dash = e.PeekDashSpace(ind);
            if(dash < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            const int map = MapEntryAt(e, ind);
            if(map < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(dash == 1)
            {
                e.Commit(ind);
                m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, ind);
                m_phase = 9;
            }
            else if(map == 1)
            {
                e.Commit(ind);
                m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind);
                m_phase = 9;
            }
            else
            {
                e.Commit(ind);
                m_child = new_ref<ns_flow_node>(GetParser(), m_env, ind, EContext::BLOCK_IN);
                m_phase = 3;
            }
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //Header done: the content frame runs at the effective indent and
        //attaches the string node through the RootDoc slot (D4).
        const size_t content = m_n + m_env->m_blockScalar.m_explicitDigit;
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
    if(m_phase == 3)
    {
        //Flow/plain node done: s-l-comments ends the document line.
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 8)
    {
        //Empty node: the production pairs it with s-l-comments.
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 10)
    {
        //Properties landed in the env: a block-scalar header follows the
        //properties directly, or the properties line ends and
        //s-l-comments hands over to the node line below.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: document properties ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '|' /*c-literal*/ || e.At(0) == '>' /*c-folded*/)
        {
            m_folded = (e.At(0) == '>');
            e.Commit(1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t ws = 0;
        for(;;)
        {
            e.Ensure(ws + 1);
            if(ws >= e.ViewSize())
            {
                break;
            }
            if(!charclass::s_space(e.At(ws)))
            {
                break;
            }
            ++ws;
        }
        e.Commit(ws);
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 11;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 11)
    {
        //Properties in front of the document's following node line: the
        //collection frame or scalar chain attaches the env properties to
        //the node itself (captured at frame open, D8).
        const int doc = e.AtDocMarker();
        if(doc < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(doc == 1)
        {
            throw Serious("yaml grammar: document properties expect a node");
        }
        size_t ind2 = 0;
        const int scan = ScanIndent(e, ind2);
        if(scan < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(scan == 0)
        {
            throw Serious("yaml grammar: document properties ran out of input");
        }
        if(e.At(ind2) == '!' /*c-tag*/ || e.At(ind2) == '&' /*c-anchor*/)
        {
            throw Serious("yaml grammar: document properties expect a node");
        }
        if(e.At(ind2) == '|' /*c-literal*/ || e.At(ind2) == '>' /*c-folded*/)
        {
            m_n = ind2;
            m_folded = (e.At(ind2) == '>');
            e.Commit(ind2 + 1);
            m_child = new_ref<c_b_block_header>(GetParser(), m_env, m_n);
            m_phase = 2;
        }
        else
        {
            const int dash = e.PeekDashSpace(ind2);
            if(dash < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            const int map = MapEntryAt(e, ind2);
            if(map < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(dash == 1)
            {
                e.Commit(ind2);
                m_child = new_ref<ns_l_compact_sequence>(GetParser(), m_env, ind2);
                m_phase = 9;
            }
            else if(map == 1)
            {
                e.Commit(ind2);
                m_child = new_ref<ns_l_compact_mapping>(GetParser(), m_env, ind2);
                m_phase = 9;
            }
            else
            {
                e.Commit(ind2);
                m_child = new_ref<ns_flow_node>(GetParser(), m_env, ind2, EContext::BLOCK_IN);
                m_phase = 3;
            }
        }
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the document node completed through the stream's RootDoc
    //slot; the view front is a content line start, a marker line or EOS.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-explicit-document ----

l_explicit_document::l_explicit_document(Parser* parser, YamlEnv* env) :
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

l_explicit_document::~l_explicit_document() noexcept = default;

void l_explicit_document::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<c_directives_end>(GetParser(), m_env);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //The absorbed s-l+block-node's leading s-separate: inline white,
        //then comment/break runs up to the document content or EOS.
        m_child = new_ref<s_separate>(GetParser(), m_env, 0, EContext::BLOCK_IN);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //l-bare-document | (e-node s-l-comments): the separator left the
        //front at the document content, a marker/EOS (empty document) or
        //needs more data.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 8;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker == 1 || YamlEnv::IsEol(e.At(0)) || e.AtCommentStart())
        {
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 8;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_child = new_ref<l_bare_document>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 8)
    {
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-directive-document ----

l_directive_document::l_directive_document(Parser* parser, YamlEnv* env) :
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

l_directive_document::~l_directive_document() noexcept = default;

void l_directive_document::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //l-directive+ loop: the directive state latches on malformed
        //input (strict, D7); its Resume re-enters this phase.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: directives without an explicit document");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '%' /*c-directive*/)
        {
            m_child = new_ref<l_directive>(GetParser(), m_env);
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //l-explicit-document lead: a document with directives must start
        //with '---' (a bare document after directives latches, D7).
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker != 1)
        {
            throw Serious("yaml grammar: directive document without '---'");
        }
        m_child = new_ref<c_directives_end>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        m_child = new_ref<s_separate>(GetParser(), m_env, 0, EContext::BLOCK_IN);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 3)
    {
        //Document node or the empty-document branch (as in
        //l-explicit-document).
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_child = new_ref<e_node>(GetParser(), m_env);
                m_phase = 8;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker == 1 || YamlEnv::IsEol(e.At(0)) || e.AtCommentStart())
        {
            m_child = new_ref<e_node>(GetParser(), m_env);
            m_phase = 8;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        m_child = new_ref<l_bare_document>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 8)
    {
        m_child = new_ref<s_l_comments>(GetParser(), m_env);
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-any-document ----

l_any_document::l_any_document(Parser* parser, YamlEnv* env) :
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

l_any_document::~l_any_document() noexcept = default;

void l_any_document::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //D2 dispatch: '%' followed by directive-name content selects the
        //directive document ('% x' is a plain scalar, not a directive);
        //a directives-end marker the explicit document; else bare.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_child = new_ref<l_bare_document>(GetParser(), m_env);
                m_phase = 9;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == '%' /*c-directive*/)
        {
            e.Ensure(2);
            if(e.ViewSize() < 2)
            {
                if(e.AtEnd())
                {
                    //'%': directive name cannot end at EOS, but a lone
                    //leading '%' is plain content.
                    m_child = new_ref<l_bare_document>(GetParser(), m_env);
                    m_phase = 9;
                    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t nxt = e.At(1);
            if(YamlEnv::IsSpace(nxt) || YamlEnv::IsEol(nxt))
            {
                m_child = new_ref<l_bare_document>(GetParser(), m_env);
            }
            else
            {
                m_child = new_ref<l_directive_document>(GetParser(), m_env);
            }
            m_phase = 9;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker == 1)
        {
            m_child = new_ref<l_explicit_document>(GetParser(), m_env);
        }
        else
        {
            m_child = new_ref<l_bare_document>(GetParser(), m_env);
        }
        m_phase = 9;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 9: the document child completed.
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-yaml-stream ----

l_yaml_stream::l_yaml_stream(Parser* parser, YamlEnv* env) :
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

l_yaml_stream::~l_yaml_stream() noexcept = default;

void l_yaml_stream::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<l_document_prefix>(GetParser(), m_env);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //l-any-document? (after l-document-prefix*): EOS ends the stream
        //without a document; the RootDoc slot captures the node.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        PushDocSlot(e);
        m_docPending = true;
        m_child = new_ref<l_any_document>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        //Document child done (the ONLY phase 2 entry with m_docPending:
        //the suffix-loop and chrome re-entries below re-enter phase 2
        //without a pending document): pop its RootDoc slot and emit its
        //DocumentNode before the next document's PushDocSlot resets the
        //directive frame. Then the stream tail: l-document-suffix+ loops
        //here, then prefix*/any-document? may start another document;
        //the bare tail alternatives are the explicit document (a marker
        //line) and mid-stream BOM/comment chrome. Anything else at
        //content latches (D7).
        if(m_docPending)
        {
            m_docPending = false;
            e.PopSlot();
            MakeDocumentNode(GetParser(), e);
        }
        const int dots = DotsMarkerAt(e);
        if(dots < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(dots == 1)
        {
            m_suffixed = true;
            m_child = new_ref<l_document_suffix>(GetParser(), m_env);
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_suffixed)
        {
            //l-document-suffix+ done: the prefix* l-any-document? tail of
            //the same star iteration (a bare document after '...' is
            //legal; phase 1 handles EOS). A BOM here is inside the
            //stream: c-forbidden (D7).
            e.Ensure(1);
            if(e.ViewSize() > 0 && e.At(0) == 0xFEFF /*c-byte-order-mark*/)
            {
                throw Serious("yaml grammar: c-forbidden byte-order mark inside the stream");
            }
            m_suffixed = false;
            m_child = new_ref<l_document_prefix>(GetParser(), m_env);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) == 0xFEFF /*c-byte-order-mark*/)
        {
            //Only the stream-start prefix may carry a BOM; after the
            //first document it is c-forbidden content (D7).
            throw Serious("yaml grammar: c-forbidden byte-order mark inside the stream");
        }
        const int marker = e.AtDocMarker();
        if(marker < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(marker == 1)
        {
            PushDocSlot(e);
            m_docPending = true;
            m_child = new_ref<l_explicit_document>(GetParser(), m_env);
            m_phase = 2;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.AtCommentStart())
        {
            m_child = new_ref<l_document_prefix>(GetParser(), m_env);
            m_phase = 1;
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
        throw Serious("yaml grammar: l-yaml-stream document without '...' before further content");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml

