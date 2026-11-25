// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/implicit/ns_s_block_map_implicit_key.md

#include "src/configuration/configuration.h"

#include "ns_s_block_map_implicit_key.h"
#include "../../../wire.h"
#include "../../../../charclass.h"
#include "../../../flow/key/ns_s_implicit_yaml_key.h"
#include "../../../flow/key/c_s_implicit_json_key.h"

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //Implicit-key branch selector (the bounded property-skipping scan of
    //the flow implicit entries, peek only, D2): 1 = a JSON content start
    //directly or behind the property tokens, 0 = the YAML key branch.
    int BlockJsonKeyAhead(YamlEnv& e)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return 0;
        }
        size_t i = 0;
        for(int props = 0; props < 2; ++props)
        {
            e.Ensure(i + 1);
            if(i >= e.ViewSize())
            {
                return 0;
            }
            const uint32_t c = e.At(i);
            if(!(charclass::c_tag(c) || charclass::c_anchor(c)))
            {
                break;
            }
            ++i;
            for(;;)
            {
                e.Ensure(i + 1);
                if(i >= e.ViewSize())
                {
                    return 0;
                }
                const uint32_t n = e.At(i);
                if(charclass::s_white(n) || charclass::b_non_content(n)
                    || charclass::c_flow_indicator(n))
                {
                    break;
                }
                ++i;
            }
            for(;;)
            {
                e.Ensure(i + 1);
                if(i >= e.ViewSize())
                {
                    return 0;
                }
                if(!charclass::s_white(e.At(i)))
                {
                    break;
                }
                ++i;
            }
        }
        e.Ensure(i + 1);
        if(i >= e.ViewSize())
        {
            return 0;
        }
        const uint32_t c = e.At(i);
        return (charclass::c_sequence_start(c) || charclass::c_mapping_start(c)
            || charclass::c_single_quote(c) || charclass::c_double_quote(c)) ? 1 : 0;
    }
}

ns_s_block_map_implicit_key::ns_s_block_map_implicit_key(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    WireRun(*this, &ns_s_block_map_implicit_key::Run);
}

ns_s_block_map_implicit_key::~ns_s_block_map_implicit_key() noexcept = default;

void ns_s_block_map_implicit_key::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //The bounded property-skipping JSON/YAML selector (as in the flow
        //implicit entries, D2); the key attaches through the capture slot.
        if(BlockJsonKeyAhead(e) == 1)
        {
            m_child = new_ref<c_s_implicit_json_key>(GetParser(), m_env, EContext::BLOCK_KEY);
        }
        else
        {
            m_child = new_ref<ns_s_implicit_yaml_key>(GetParser(), m_env, EContext::BLOCK_KEY);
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
