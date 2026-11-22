// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstdio>

#include "src/qor/flyers/error/error.h"

#include "directives.h"
#include "../charclass.h"

//Version tolerance for %YAML (LandDirectiveProductions context, root D7):
//per YAML 1.2 section 6.8.1 the major version must be 1 (any other major
//latches a grammar error through the parser error path (Serious)); a 1.x
//minor other than 2 is accepted with a qor::warning and the document is
//processed as 1.2. The declared major/minor land in YamlEnv::m_version
//and are stamped onto the document root of the object model.
//A %YAML name without a version is not rescued by the reserved-directive
//branch. This replaces the HEAD scanner's lenient line-discard for
//directives.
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

    //Value of a digit run already ensured in the view (saturating).
    size_t DecValueAt(YamlEnv& e, size_t off, size_t len)
    {
        size_t v = 0;
        for(size_t i = 0; i < len; ++i)
        {
            const uint32_t d = e.At(off + i) - 0x30;
            if(v > (SIZE_MAX - d) / 10)
            {
                return SIZE_MAX;
            }
            v = v * 10 + d;
        }
        return v;
    }

    //Peek the dotted ns-yaml-version at offset off. On success the length
    //lands in len and the parsed halves in major/minor. 1 = matched,
    //0 = shape mismatch, -1 = more data needed.
    int VersionAt(YamlEnv& e, size_t off, size_t& len, size_t& major, size_t& minor)
    {
        const size_t maj = RunLenAt(e, off, charclass::ns_dec_digit);
        if(maj == SIZE_MAX)
        {
            return -1;
        }
        if(maj == 0)
        {
            return 0;
        }
        e.Ensure(off + maj + 1);
        if(e.ViewSize() < off + maj + 1)
        {
            return -1;
        }
        if(e.At(off + maj) != 0x2E)
        {
            return 0;
        }
        const size_t min = RunLenAt(e, off + maj + 1, charclass::ns_dec_digit);
        if(min == SIZE_MAX)
        {
            return -1;
        }
        if(min == 0)
        {
            return 0;
        }
        major = DecValueAt(e, off, maj);
        minor = DecValueAt(e, off + maj + 1, min);
        len = maj + 1 + min;
        return 1;
    }

    //Peek one (s-separate-in-line? c-nb-comment-text?) b-comment unit at the
    //current position without committing. 1 = matched (total length in len),
    //0 = no match, -1 = more data needed.
    int CommentUnit(YamlEnv& e, size_t& len)
    {
        size_t off = 0;
        for(;;)
        {
            e.Ensure(off + 1);
            if(e.ViewSize() < off + 1)
            {
                if(!e.AtEnd())
                {
                    return -1;
                }
                len = off;
                return 1;
            }
            if(!charclass::s_white(e.At(off)))
            {
                break;
            }
            ++off;
        }
        if(e.At(off) == 0x23)
        {
            size_t k = off + 1;
            for(;;)
            {
                e.Ensure(k + 1);
                if(e.ViewSize() < k + 1)
                {
                    if(!e.AtEnd())
                    {
                        return -1;
                    }
                    break;
                }
                if(!charclass::nb_char(e.At(k)))
                {
                    break;
                }
                ++k;
            }
            off = k;
            e.Ensure(off + 1);
            if(e.ViewSize() < off + 1)
            {
                if(!e.AtEnd())
                {
                    return -1;
                }
                len = off;
                return 1;
            }
        }
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return -1;
        }
        const uint32_t c = e.At(off);
        if(c == 0x0A)
        {
            len = off + 1;
            return 1;
        }
        if(c == 0x0D)
        {
            e.Ensure(off + 2);
            if(e.ViewSize() < off + 2)
            {
                if(!e.AtEnd())
                {
                    return -1;
                }
                len = off + 1;
                return 1;
            }
            len = off + (e.At(off + 1) == 0x0A ? 2u : 1u);
            return 1;
        }
        return 0;
    }
}//anonymous namespace

//---- ns-directive-name ----

ns_directive_name::ns_directive_name(Parser* parser, YamlEnv* env) :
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

ns_directive_name::~ns_directive_name() noexcept = default;

void ns_directive_name::Run()
{
    YamlEnv& e = *m_env;
    const size_t k = RunLenAt(e, 0, charclass::ns_char);
    if(k == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(k == 0)
    {
        throw Serious("yaml grammar: ns-directive-name expected an ns-char");
    }
    e.Commit(k);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-directive-parameter ----

ns_directive_parameter::ns_directive_parameter(Parser* parser, YamlEnv* env) :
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

ns_directive_parameter::~ns_directive_parameter() noexcept = default;

void ns_directive_parameter::Run()
{
    YamlEnv& e = *m_env;
    const size_t k = RunLenAt(e, 0, charclass::ns_char);
    if(k == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(k == 0)
    {
        throw Serious("yaml grammar: ns-directive-parameter expected an ns-char");
    }
    e.Commit(k);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-reserved-directive ----

ns_reserved_directive::ns_reserved_directive(Parser* parser, YamlEnv* env) :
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

ns_reserved_directive::~ns_reserved_directive() noexcept = default;

void ns_reserved_directive::Run()
{
    YamlEnv& e = *m_env;
    size_t total = RunLenAt(e, 0, charclass::ns_char);
    if(total == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(total == 0)
    {
        throw Serious("yaml grammar: ns-reserved-directive expected a directive name");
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
            break;      //trailing white belongs to s-l-comments
        }
        total += ws + p;
    }
    e.Commit(total);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-yaml-version ----

ns_yaml_version::ns_yaml_version(Parser* parser, YamlEnv* env) :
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

ns_yaml_version::~ns_yaml_version() noexcept = default;

void ns_yaml_version::Run()
{
    YamlEnv& e = *m_env;
    size_t len = 0;
    const int r = VersionAt(e, 0, len, m_major, m_minor);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: ns-yaml-version expected digits '.' digits");
    }
    e.Commit(len);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-yaml-directive ----

ns_yaml_directive::ns_yaml_directive(Parser* parser, YamlEnv* env) :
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

ns_yaml_directive::~ns_yaml_directive() noexcept = default;

void ns_yaml_directive::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(4);
    if(e.ViewSize() < 4)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-yaml-directive ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x59 || e.At(1) != 0x41 || e.At(2) != 0x4D || e.At(3) != 0x4C)
    {
        throw Serious("yaml grammar: ns-yaml-directive expected 'YAML'");
    }
    const size_t ws = RunLenAt(e, 4, charclass::s_white);
    if(ws == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(ws == 0)
    {
        throw Serious("yaml grammar: ns-yaml-directive expected white before the version");
    }
    size_t len = 0, major = 0, minor = 0;
    const int r = VersionAt(e, 4 + ws, len, major, minor);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: ns-yaml-directive expected a dotted version");
    }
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
    e.Commit(4 + ws + len);
    m_env->m_version.m_major = major;
    m_env->m_version.m_minor = minor;
    m_env->m_version.m_seen = true;
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-tag-directive ----

ns_tag_directive::ns_tag_directive(Parser* parser, YamlEnv* env) :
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

ns_tag_directive::~ns_tag_directive() noexcept = default;

void ns_tag_directive::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(3);
    if(e.ViewSize() < 3)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-tag-directive ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x54 || e.At(1) != 0x41 || e.At(2) != 0x47)
    {
        throw Serious("yaml grammar: ns-tag-directive expected 'TAG'");
    }
    size_t off = 3;
    const size_t ws1 = RunLenAt(e, off, charclass::s_white);
    if(ws1 == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(ws1 == 0)
    {
        throw Serious("yaml grammar: ns-tag-directive expected white after 'TAG'");
    }
    off += ws1;
    size_t h = 0;
    int hkind = 0;
    const int hr = TagHandleAt(e, off, h, hkind);
    if(hr < 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-tag-directive ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(hr == 0)
    {
        throw Serious("yaml grammar: ns-tag-directive expected '!' to open the tag handle");
    }
    std::string handle;
    for(size_t i = 0; i < h; ++i)
    {
        handle += static_cast<char>(e.At(off + i));
    }
    off += h;
    const size_t ws2 = RunLenAt(e, off, charclass::s_white);
    if(ws2 == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(ws2 == 0)
    {
        throw Serious("yaml grammar: ns-tag-directive expected white after the tag handle");
    }
    off += ws2;
    //ns-tag-prefix: ns-uri-char+ ('%'-led escapes are accepted by the
    //leading discriminator; the ns-uri-char state refines this.)
    const size_t pre = RunLenAt(e, off, charclass::ns_uri_char);
    if(pre == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(pre == 0)
    {
        throw Serious("yaml grammar: ns-tag-directive expected a tag prefix");
    }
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
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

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
            if(ws == 0)
            {
                throw Serious("yaml grammar: %YAML name without a version is not reserved");
            }
            size_t len = 0, major = 0, minor = 0;
            const int r = VersionAt(e, ws, len, major, minor);
            if(r < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(r == 0)
            {
                throw Serious("yaml grammar: %YAML directive expected a dotted version");
            }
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
        else if(m_kind == 1)
        {
            size_t off = 0;
            const size_t ws1 = RunLenAt(e, off, charclass::s_white);
            if(ws1 == SIZE_MAX)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(ws1 == 0)
            {
                throw Serious("yaml grammar: %TAG directive expected white after 'TAG'");
            }
            off += ws1;
            size_t h = 0;
            int hkind = 0;
            const int hr = TagHandleAt(e, off, h, hkind);
            if(hr < 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: l-directive ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(hr == 0)
            {
                throw Serious("yaml grammar: %TAG directive expected '!' to open the tag handle");
            }
            std::string handle;
            for(size_t i = 0; i < h; ++i)
            {
                handle += static_cast<char>(e.At(off + i));
            }
            off += h;
            const size_t ws2 = RunLenAt(e, off, charclass::s_white);
            if(ws2 == SIZE_MAX)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(ws2 == 0)
            {
                throw Serious("yaml grammar: %TAG directive expected white after the tag handle");
            }
            off += ws2;
            const size_t pre = RunLenAt(e, off, charclass::ns_uri_char);
            if(pre == SIZE_MAX)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(pre == 0)
            {
                throw Serious("yaml grammar: %TAG directive expected a tag prefix");
            }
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
        else
        {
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
        //s-l-comments tail: exactly one comment/break unit ends the line.
        size_t len = 0;
        const int r = CommentUnit(e, len);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0)
        {
            if(m_kind != 2)
            {
                throw Serious("yaml grammar: directive content must end the line");
            }
        }
        else if(len > 0)
        {
            e.Commit(len);
        }
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

//---- c-tag-handle ----

c_tag_handle::c_tag_handle(Parser* parser, YamlEnv* env) :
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

c_tag_handle::~c_tag_handle() noexcept = default;

void c_tag_handle::Run()
{
    YamlEnv& e = *m_env;
    size_t len = 0;
    const int r = TagHandleAt(e, 0, len, m_kind);
    if(r < 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: c-tag-handle expected '!' to open the tag handle");
    }
    e.Commit(len);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-primary-tag-handle ----

c_primary_tag_handle::c_primary_tag_handle(Parser* parser, YamlEnv* env) :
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

c_primary_tag_handle::~c_primary_tag_handle() noexcept = default;

void c_primary_tag_handle::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-primary-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(0)))
    {
        throw Serious("yaml grammar: c-primary-tag-handle expected '!'");
    }
    e.Commit(1);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-secondary-tag-handle ----

c_secondary_tag_handle::c_secondary_tag_handle(Parser* parser, YamlEnv* env) :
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

c_secondary_tag_handle::~c_secondary_tag_handle() noexcept = default;

void c_secondary_tag_handle::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(2);
    if(e.ViewSize() < 2)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-secondary-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(0)) || !charclass::c_tag(e.At(1)))
    {
        throw Serious("yaml grammar: c-secondary-tag-handle expected '!!'");
    }
    e.Commit(2);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-named-tag-handle ----

c_named_tag_handle::c_named_tag_handle(Parser* parser, YamlEnv* env) :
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

c_named_tag_handle::~c_named_tag_handle() noexcept = default;

void c_named_tag_handle::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-named-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(0)))
    {
        throw Serious("yaml grammar: c-named-tag-handle expected '!'");
    }
    const size_t w = RunLenAt(e, 1, charclass::ns_word_char);
    if(w == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(w == 0)
    {
        throw Serious("yaml grammar: c-named-tag-handle expected a word-char name");
    }
    e.Ensure(w + 2);
    if(e.ViewSize() < w + 2)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-named-tag-handle ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(1 + w)))
    {
        throw Serious("yaml grammar: c-named-tag-handle expected closing '!'");
    }
    e.Commit(w + 2);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-ns-local-tag-prefix ----

c_ns_local_tag_prefix::c_ns_local_tag_prefix(Parser* parser, YamlEnv* env) :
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

c_ns_local_tag_prefix::~c_ns_local_tag_prefix() noexcept = default;

void c_ns_local_tag_prefix::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-ns-local-tag-prefix ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::c_tag(e.At(0)))
    {
        throw Serious("yaml grammar: c-ns-local-tag-prefix expected '!'");
    }
    const size_t uri = RunLenAt(e, 1, charclass::ns_uri_char);
    if(uri == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    e.Commit(1 + uri);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-global-tag-prefix ----

ns_global_tag_prefix::ns_global_tag_prefix(Parser* parser, YamlEnv* env) :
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

ns_global_tag_prefix::~ns_global_tag_prefix() noexcept = default;

void ns_global_tag_prefix::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-global-tag-prefix ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::ns_tag_char(e.At(0)))
    {
        throw Serious("yaml grammar: ns-global-tag-prefix expected an ns-tag-char");
    }
    const size_t uri = RunLenAt(e, 1, charclass::ns_uri_char);
    if(uri == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    e.Commit(1 + uri);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-tag-prefix ----

ns_tag_prefix::ns_tag_prefix(Parser* parser, YamlEnv* env) :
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

ns_tag_prefix::~ns_tag_prefix() noexcept = default;

void ns_tag_prefix::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-tag-prefix ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const bool local = charclass::c_tag(e.At(0));
    if(!local && !charclass::ns_tag_char(e.At(0)))
    {
        throw Serious("yaml grammar: ns-tag-prefix expected '!' or an ns-tag-char");
    }
    const size_t uri = RunLenAt(e, 1, charclass::ns_uri_char);
    if(uri == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    e.Commit(1 + uri);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
