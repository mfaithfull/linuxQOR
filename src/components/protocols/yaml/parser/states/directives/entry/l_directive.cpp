// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/directives/entry/l_directive.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "l_directive.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

//---- l-directive ----

l_directive::l_directive(Parser* parser, YamlEnv* env) :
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

l_directive::~l_directive() noexcept = default;

void l_directive::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-directive ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) != 0x25)
        {
            throw Serious("yaml grammar: l-directive expected '%'");
        }
        e.Commit(1);
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        const size_t k = RunLenAt(e, 0, charclass::ns_char);
        if(k == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(k == 0)
        {
            throw Serious("yaml grammar: l-directive expected a directive name");
        }
        const bool yaml = k == 4 && e.At(0) == 0x59 && e.At(1) == 0x41 &&
                          e.At(2) == 0x4D && e.At(3) == 0x4C;
        const bool tag = k == 3 && e.At(0) == 0x54 && e.At(1) == 0x41 &&
                         e.At(2) == 0x47;
        m_kind = yaml ? 0 : (tag ? 1 : 2);
        e.Commit(k);
        m_phase = 2;
    }
    if(m_phase == 2)
    {
        if(m_kind == 0)
        {
            const size_t ws = RunLenAt(e, 0, charclass::s_white);
            if(ws == SIZE_MAX)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            size_t len = 0, major = 0, minor = 0;
            int r = 0;
            if(ws > 0)
            {
                r = VersionAt(e, ws, len, major, minor);
                if(r < 0)
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
            }
            if(ws == 0 || r == 0)
            {
                m_kind = 2;   //not a yaml-directive: reserved fallback
            }
            else
            {
                if(major != 1)
                {
                    throw Serious("yaml grammar: %YAML major version must be 1");
                }
                if(minor != 2)
                {
                    //Scoped handler (see YamlWarningHandler, parser/env.h): must wrap
                    //the warning() call itself, not the state's lifetime.
                    YamlWarningHandler toleratedVersion;
                    warning("yaml directive: %YAML version {0}.{1} is not 1.2: processing the document as 1.2", major, minor);
                }
                e.Commit(ws + len);
                m_env->m_version.m_major = major;
                m_env->m_version.m_minor = minor;
                m_env->m_version.m_seen = true;
            }
        }
        if(m_kind == 1)
        {
            size_t off = 0;
            const size_t ws1 = RunLenAt(e, off, charclass::s_white);
            if(ws1 == SIZE_MAX)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            size_t h = 0;
            int hkind = 0;
            int hr = 0;
            if(ws1 > 0)
            {
                off += ws1;
                hr = TagHandleAt(e, off, h, hkind);
                if(hr < 0)
                {
                    if(e.AtEnd())
                    {
                        throw Serious("yaml grammar: l-directive ran out of input");
                    }
                    m_result.code = Result::MORE_DATA;
                    return;
                }
            }
            std::string handle;
            size_t ws2 = 0;
            bool ok = (ws1 > 0 && hr == 1);
            if(ok)
            {
                for(size_t i = 0; i < h; ++i)
                {
                    handle += static_cast<char>(e.At(off + i));
                }
                off += h;
                ws2 = RunLenAt(e, off, charclass::s_white);
                if(ws2 == SIZE_MAX)
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                ok = (ws2 > 0);
            }
            size_t pre = 0;
            if(ok)
            {
                off += ws2;
                //ns-global-tag-prefix / ns-local-tag-prefix: the first
                //character is ns-tag-char, the rest ns-uri-char.
                e.Ensure(off + 1);
                if(e.ViewSize() < off + 1)
                {
                    if(!e.AtEnd())
                    {
                        m_result.code = Result::MORE_DATA;
                        return;
                    }
                    ok = false;
                }
                else if(!charclass::ns_tag_char(e.At(off)))
                {
                    ok = false;   //first char is a flow indicator: not a prefix
                }
                else
                {
                    pre = UriRunAt(e, off, charclass::ns_uri_char);
                    if(pre == SIZE_MAX)
                    {
                        m_result.code = Result::MORE_DATA;
                        return;
                    }
                    ok = (pre > 0);
                }
            }
            if(!ok)
            {
                m_kind = 2;   //not a tag-directive: reserved fallback
            }
            else
            {
                std::string prefix;
                for(size_t i = 0; i < pre; ++i)
                {
                    prefix += static_cast<char>(e.At(off + i));
                }
                std::string prior;
                if(m_env->LookupTagHandle(handle, prior))
                {
                    throw Serious("yaml grammar: duplicate %TAG handle");
                }
                e.Commit(off + pre);
                m_env->AddTagHandle(handle, prefix);
            }
        }
        if(m_kind == 2)
        {
            //reserved-directive: warn-and-continue through the scoped handler.
            YamlWarningHandler reservedDirective;
            warning("yaml directive: unrecognized directive treated as reserved");
            size_t total = RunLenAt(e, 0, charclass::ns_char);
            if(total == SIZE_MAX)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            for(;;)
            {
                const size_t ws = RunLenAt(e, total, charclass::s_white);
                if(ws == SIZE_MAX)
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                if(ws == 0)
                {
                    break;
                }
                const size_t p = RunLenAt(e, total + ws, charclass::ns_char);
                if(p == SIZE_MAX)
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                if(p == 0)
                {
                    break;
                }
                total += ws + p;
            }
            e.Commit(total);
        }
        m_phase = 3;
    }
    if(m_phase == 3)
    {
        //s-l-comments head: the directive line's own s-b-comment unit. The
        //line-end rule applies to every kind, reserved included.
        size_t len = 0, ws = 0;
        const int r = CommentLineUnit(e, len, ws);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0)
        {
            throw Serious("yaml grammar: directive content must end the line");
        }
        if(len > 0)
        {
            e.Commit(len);
        }
        m_phase = 4;
    }
    if(m_phase == 4)
    {
        //l-comment* greedy loop (as in separator_lines_phase_base): comment
        //and blank lines may follow the directive, stopping before content.
        for(;;)
        {
            size_t len = 0, ws = 0;
            const int r = CommentLineUnit(e, len, ws);
            if(r < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(r == 0 || len == 0)
            {
                break;
            }
            e.Commit(len);
        }
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

}}} //qor::protocols::yaml
