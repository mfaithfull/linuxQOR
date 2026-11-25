// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/alias/c_ns_alias_node.md

#include "src/configuration/configuration.h"

#include "c_ns_alias_node.h"
#include "../../wire.h"
#include "../../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

c_ns_alias_node::c_ns_alias_node(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &c_ns_alias_node::Run);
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

}}} //qor::protocols::yaml
