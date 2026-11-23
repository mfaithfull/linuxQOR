// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_tag_directive.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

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

}}} //qor::protocols::yaml
