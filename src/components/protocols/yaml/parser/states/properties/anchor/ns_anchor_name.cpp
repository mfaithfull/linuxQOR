// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_anchor_name.h"

namespace qor { namespace protocols { namespace yaml {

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

}}} //qor::protocols::yaml
