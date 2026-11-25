// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/node/c_flow_json_content.md

#include "src/configuration/configuration.h"

#include "c_flow_json_content.h"
#include "../../wire.h"
#include "../../../charclass.h"
#include "../sequence/c_flow_sequence.h"
#include "../mapping/c_flow_mapping.h"
#include "../quoted/scalar/c_single_quoted.h"
#include "../quoted/scalar/c_double_quoted.h"

namespace qor { namespace protocols { namespace yaml {

c_flow_json_content::c_flow_json_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    WireRun(*this, &c_flow_json_content::Run);
}

c_flow_json_content::~c_flow_json_content() noexcept = default;

void c_flow_json_content::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-flow-json-content ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        const uint32_t c = e.At(0);
        if(charclass::c_sequence_start(c))
        {
            m_child = new_ref<c_flow_sequence>(GetParser(), m_env, m_n, m_ctx);
        }
        else if(charclass::c_mapping_start(c))
        {
            m_child = new_ref<c_flow_mapping>(GetParser(), m_env, m_n, m_ctx);
        }
        else if(charclass::c_single_quote(c))
        {
            m_child = new_ref<c_single_quoted>(GetParser(), m_env, m_n, m_ctx);
        }
        else if(charclass::c_double_quote(c))
        {
            m_child = new_ref<c_double_quoted>(GetParser(), m_env, m_n, m_ctx);
        }
        else
        {
            throw Serious("yaml grammar: c-flow-json-content expected a JSON content start");
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
