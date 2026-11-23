// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_global_tag_prefix.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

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

}}} //qor::protocols::yaml
