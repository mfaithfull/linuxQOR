// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "ns_yaml_directive.h"
#include "../../../charclass.h"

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

}}} //qor::protocols::yaml
