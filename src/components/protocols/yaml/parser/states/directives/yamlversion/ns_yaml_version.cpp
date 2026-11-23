// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_yaml_version.h"

namespace qor { namespace protocols { namespace yaml {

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

}}} //qor::protocols::yaml
