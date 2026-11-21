// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "tagprops.h"
#include "../charclass.h"

//Tag resolution policy (LandPropertyAnchorProdu context, root D8): the
//shorthand handle resolves through the env handle table landed by the %TAG
//directives - primary '!' keeps the suffix as a local tag ("!" + suffix),
//"!!" expands to the core schema prefix tag:yaml.org,2002:, a named handle is
//looked up (an unregistered named handle latches a grammar error through the
//parser error path (Serious)). A verbatim tag stores its URI without the
//!< > delimiters; a lone '!' becomes the non-specific tag "!". The property
//classes write only the env pending slots (m_tag / m_anchor); node classes
//apply them later.
namespace qor { namespace protocols { namespace yaml {

namespace
{
    //Greedy run length of pred() items starting at view offset off. SIZE_MAX
    //= starved ring (more data); EOS terminates the run.
    size_t RunLenAt(YamlEnv& e, size_t off, bool (*pred)(uint32_t))
    {
        size_t k = 0;
        for(;;)
        {
            e.Ensure(off + k + 1);
            if(e.ViewSize() < off + k + 1)
            {
                return e.AtEnd() ? k : SIZE_MAX;
            }
            if(!pred(e.At(off + k)))
            {
                return k;
            }
            ++k;
        }
    }

    //Line break peeked at view offset off: 1 = LF, 2 = CRLF, 1 = lone CR,
    //0 = not a break (or EOS), -1 = more data needed.
    int BreakLenAt(YamlEnv& e, size_t off)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(off);
        if(c == 0x0A)
        {
            return 1;
        }
        if(c == 0x0D)
        {
            e.Ensure(off + 2);
            if(e.ViewSize() < off + 2)
            {
                return e.AtEnd() ? 1 : -1;
            }
            return e.At(off + 1) == 0x0A ? 2 : 1;
        }
        return 0;
    }

    //ns-anchor-char ::= ns-char - c-flow-indicator
    bool AnchorChar(uint32_t cp)
    {
        if(!charclass::ns_char(cp))
        {
            return false;
        }
        switch(cp)
        {
        case 0x2C:      //','
        case 0x5B:      //'['
        case 0x5D:      //']'
        case 0x7B:      //'{'
        case 0x7D:      //'}'
            return false;
        default:
            return true;
        }
    }

    //c-tag-handle alternatives peeked at view offset off, tried in grammar
    //order (named, secondary, primary). 1 = matched (handle length in len,
    //kind: 0 named, 1 secondary, 2 primary), 0 = no alternative matches,
    //-1 = more data needed.
    int TagHandleAt(YamlEnv& e, size_t off, size_t& len, int& kind)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return -1;
        }
        if(!charclass::c_tag(e.At(off)))
        {
            return 0;
        }
        const size_t w = RunLenAt(e, off + 1, charclass::ns_word_char);
        if(w == SIZE_MAX)
        {
            return -1;
        }
        if(w >= 1)
        {
            e.Ensure(off + w + 2);
            if(e.ViewSize() < off + w + 2)
            {
                if(!e.AtEnd())
                {
                    return -1;
                }
                len = 1;      //no closing '!': named fails, primary matches
                kind = 2;
                return 1;
            }
            if(charclass::c_tag(e.At(off + 1 + w)))
            {
                len = w + 2;
                kind = 0;
                return 1;
            }
            len = 1;
            kind = 2;
            return 1;
        }
        e.Ensure(off + 2);
        if(e.ViewSize() < off + 2)
        {
            if(!e.AtEnd())
            {
                return -1;
            }
            len = 1;
            kind = 2;
            return 1;
        }
        if(charclass::c_tag(e.At(off + 1)))
        {
            len = 2;
            kind = 1;
            return 1;
        }
        len = 1;
        kind = 2;
        return 1;
    }

    //c-ns-shorthand-tag peeked at view offset off: handle + ns-tag-char+
    //suffix, resolved through the env handle table (policy header above).
    //SIZE_MAX = more data needed, 0 = no match (no suffix, or no handle),
    //otherwise the total length with the resolved tag in out. An
    //unregistered named handle throws.
    size_t ShorthandTagAt(YamlEnv& e, size_t off, std::string& out)
    {
        size_t h = 0;
        int hkind = 0;
        const int hr = TagHandleAt(e, off, h, hkind);
        if(hr < 0)
        {
            return SIZE_MAX;
        }
        if(hr == 0)
        {
            return 0;
        }
        const size_t sfx = RunLenAt(e, off + h, charclass::ns_tag_char);
        if(sfx == SIZE_MAX)
        {
            return SIZE_MAX;
        }
        if(sfx == 0)
        {
            return 0;       //the grammar shorthand alternative needs a suffix
        }
        std::string suffix;
        for(size_t i = 0; i < sfx; ++i)
        {
            YamlEnv::AppendUTF8(suffix, e.At(off + h + i));
        }
        if(hkind == 0)
        {
            std::string handle;
            for(size_t i = 0; i < h; ++i)
            {
                handle += static_cast<char>(e.At(off + i));
            }
            std::string prefix;
            if(!e.LookupTagHandle(handle, prefix))
            {
                throw Serious("yaml grammar: undefined tag handle");
            }
            out = prefix + suffix;
        }
        else if(hkind == 1)
        {
            out = "tag:yaml.org,2002:" + suffix;
        }
        else
        {
            out = "!" + suffix;
        }
        return h + sfx;
    }

    //c-ns-tag-property alternatives peeked at view offset off, tried in
    //grammar order (verbatim, shorthand, non-specific). SIZE_MAX = more
    //data, 0 = no tag at off, otherwise the total length with the resolved
    //tag in out. Verbatim without its closing '>' falls through to the
    //shorthand alternative per the grammar alternation.
    size_t PeekTagAt(YamlEnv& e, size_t off, std::string& out)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return e.AtEnd() ? 0 : SIZE_MAX;
        }
        if(!charclass::c_tag(e.At(off)))
        {
            return 0;
        }
        e.Ensure(off + 2);
        const bool have2 = e.ViewSize() >= off + 2;
        if(!have2 && !e.AtEnd())
        {
            return SIZE_MAX;
        }
        if(have2 && e.At(off + 1) == 0x3C)      //'!' '<'
        {
            const size_t uri = RunLenAt(e, off + 2, charclass::ns_uri_char);
            if(uri == SIZE_MAX)
            {
                return SIZE_MAX;
            }
            if(uri > 0)
            {
                e.Ensure(off + 2 + uri + 1);
                if(e.ViewSize() < off + 2 + uri + 1)
                {
                    if(!e.AtEnd())
                    {
                        return SIZE_MAX;
                    }
                }
                else if(e.At(off + 2 + uri) == 0x3E)   //'>'
                {
                    for(size_t i = 0; i < uri; ++i)
                    {
                        YamlEnv::AppendUTF8(out, e.At(off + 2 + i));
                    }
                    return 2 + uri + 1;
                }
            }
            //no closing '>': fall through to the shorthand alternative.
        }
        const size_t sh = ShorthandTagAt(e, off, out);
        if(sh != 0)
        {
            return sh;
        }
        if(out.empty() && e.At(off) == 0x21)
        {
            //c-non-specific-tag: a lone '!' (only when the shorthand
            //alternative did not match with a longer handle).
            if(e.ViewSize() >= off + 2 &&
               (charclass::c_tag(e.At(off + 1)) || charclass::ns_word_char(e.At(off + 1))))
            {
                return 0;   //a '!!'/named handle with no suffix matches nothing
            }
            if(!have2 && !e.AtEnd())
            {
                return SIZE_MAX;
            }
            if(e.ViewSize() >= off + 2)
            {
                const size_t sfx = RunLenAt(e, off + 1, charclass::ns_tag_char);
                if(sfx == SIZE_MAX)
                {
                    return SIZE_MAX;
                }
                if(sfx >= 1)
                {
                    return 0;   //shorthand with primary handle: already covered
                }
            }
            out = "!";
            return 1;
        }
        return 0;
    }

    //c-ns-anchor-property peeked at view offset off: '&' then a greedy
    //ns-anchor-name run. SIZE_MAX = more data, 0 = no match, otherwise the
    //total length with the anchor name (without '&') in out.
    size_t PeekAnchorAt(YamlEnv& e, size_t off, std::string& out)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return e.AtEnd() ? 0 : SIZE_MAX;
        }
        if(e.At(off) != 0x26)       //'&'
        {
            return 0;
        }
        const size_t w = RunLenAt(e, off + 1, AnchorChar);
        if(w == SIZE_MAX)
        {
            return SIZE_MAX;
        }
        if(w == 0)
        {
            return 0;       //c-ns-anchor-property requires a nonempty name
        }
        for(size_t i = 0; i < w; ++i)
        {
            YamlEnv::AppendUTF8(out, e.At(off + 1 + i));
        }
        return 1 + w;
    }

    //s-separate(n,c) peeked from view offset off, matched only far enough to
    //find a property start ('!' or '&'): the inline branch needs a nonempty
    //s-white run (except in the cross-line branch's line prefixes); the
    //cross-line branch takes an optional comment and every following
    //comment/blank line, then exactly n leading spaces plus optional flow
    //white. Returns the absolute offset of the property start, 0 = no
    //separator-to-property match, SIZE_MAX = more data needed.
    size_t ProbeSeparateToProperty(YamlEnv& e, size_t off, size_t n, EContext ctx)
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
        if(!keyCtx && (e.At(k) == 0x23 || BreakLenAt(e, k) > 0))   //'#' or a break
        {
            for(;;)
            {
                int bl = BreakLenAt(e, k);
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
                    bl = BreakLenAt(e, k);
                    if(bl < 0)
                    {
                        return SIZE_MAX;
                    }
                    if(bl == 0)
                    {
                        return 0;       //comment ran into EOS: no property
                    }
                }
                k += bl;
                const size_t w2 = RunLenAt(e, k, charclass::s_white);
                if(w2 == SIZE_MAX)
                {
                    return SIZE_MAX;
                }
                k += w2;
                e.Ensure(k + 1);
                if(e.ViewSize() < k + 1)
                {
                    return e.AtEnd() ? 0 : SIZE_MAX;
                }
                const uint32_t c = e.At(k);
                if(c == 0x0A || c == 0x0D || c == 0x23)
                {
                    continue;   //blank or comment line
                }
                break;          //start of the next content line
            }
            const size_t sp = RunLenAt(e, k, charclass::s_space);
            if(sp == SIZE_MAX)
            {
                return SIZE_MAX;
            }
            if(sp < n)
            {
                return 0;       //s-flow-line-prefix(n) needs n spaces
            }
            k += n;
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
}//anonymous namespace

//---- ns-anchor-char ----

ns_anchor_char::ns_anchor_char(Parser* parser, YamlEnv* env) :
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

ns_anchor_char::~ns_anchor_char() noexcept = default;

void ns_anchor_char::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-anchor-char ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!AnchorChar(e.At(0)))
    {
        throw Serious("yaml grammar: ns-anchor-char expected an ns-char that is not a flow indicator");
    }
    e.Commit(1);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-anchor-name ----

ns_anchor_name::ns_anchor_name(Parser* parser, YamlEnv* env) :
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

ns_anchor_name::~ns_anchor_name() noexcept = default;

void ns_anchor_name::Run()
{
    YamlEnv& e = *m_env;
    const size_t k = RunLenAt(e, 0, AnchorChar);
    if(k == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(k == 0)
    {
        throw Serious("yaml grammar: ns-anchor-name expected an anchor char");
    }
    e.Commit(k);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-ns-anchor-property ----

c_ns_anchor_property::c_ns_anchor_property(Parser* parser, YamlEnv* env) :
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

c_ns_anchor_property::~c_ns_anchor_property() noexcept = default;

void c_ns_anchor_property::Run()
{
    YamlEnv& e = *m_env;
    std::string name;
    const size_t len = PeekAnchorAt(e, 0, name);
    if(len == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: c-ns-anchor-property expected '&' then an anchor name");
    }
    e.Commit(len);
    m_env->m_anchor = name;
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-non-specific-tag ----

c_non_specific_tag::c_non_specific_tag(Parser* parser, YamlEnv* env) :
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

c_non_specific_tag::~c_non_specific_tag() noexcept = default;

void c_non_specific_tag::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-non-specific-tag ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x21)       //'!'
    {
        throw Serious("yaml grammar: c-non-specific-tag expected '!'");
    }
    e.Commit(1);
    m_env->m_tag = "!";
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-verbatim-tag ----

c_verbatim_tag::c_verbatim_tag(Parser* parser, YamlEnv* env) :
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

c_verbatim_tag::~c_verbatim_tag() noexcept = default;

void c_verbatim_tag::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(2);
    if(e.ViewSize() < 2)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-verbatim-tag ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x21 || e.At(1) != 0x3C)       //'!' '<'
    {
        throw Serious("yaml grammar: c-verbatim-tag expected '!<'");
    }
    const size_t uri = RunLenAt(e, 2, charclass::ns_uri_char);
    if(uri == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(uri == 0)
    {
        throw Serious("yaml grammar: c-verbatim-tag expected a nonempty URI");
    }
    e.Ensure(2 + uri + 1);
    if(e.ViewSize() < 2 + uri + 1)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-verbatim-tag ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(2 + uri) != 0x3E)       //'>'
    {
        throw Serious("yaml grammar: c-verbatim-tag expected closing '>'");
    }
    std::string text;
    for(size_t i = 0; i < uri; ++i)
    {
        YamlEnv::AppendUTF8(text, e.At(2 + i));
    }
    e.Commit(2 + uri + 1);
    m_env->m_tag = text;
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-ns-shorthand-tag ----

c_ns_shorthand_tag::c_ns_shorthand_tag(Parser* parser, YamlEnv* env) :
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

c_ns_shorthand_tag::~c_ns_shorthand_tag() noexcept = default;

void c_ns_shorthand_tag::Run()
{
    YamlEnv& e = *m_env;
    std::string tag;
    const size_t len = ShorthandTagAt(e, 0, tag);
    if(len == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: c-ns-shorthand-tag expected a tag handle and a nonempty suffix");
    }
    e.Commit(len);
    m_env->m_tag = tag;
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-ns-tag-property ----

c_ns_tag_property::c_ns_tag_property(Parser* parser, YamlEnv* env) :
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

c_ns_tag_property::~c_ns_tag_property() noexcept = default;

void c_ns_tag_property::Run()
{
    YamlEnv& e = *m_env;
    std::string tag;
    const size_t len = PeekTagAt(e, 0, tag);
    if(len == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: c-ns-tag-property expected a tag");
    }
    e.Commit(len);
    m_env->m_tag = tag;
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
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
        const size_t sep = ProbeSeparateToProperty(e, total, m_n, m_ctx);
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
        const size_t sep = ProbeSeparateToProperty(e, total, m_n, m_ctx);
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
        m_env->m_tag = tag;
    }
    if(!anchor.empty())
    {
        m_env->m_anchor = anchor;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
