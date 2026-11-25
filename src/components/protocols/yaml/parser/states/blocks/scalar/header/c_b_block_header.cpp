// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/scalar/header/c_b_block_header.md

#include "src/configuration/configuration.h"

#include "c_b_block_header.h"
#include "../../../wire.h"
#include "c_indentation_indicator.h"
#include "c_chomping_indicator.h"
#include "../../../structure/comment/s_b_comment.h"

namespace qor { namespace protocols { namespace yaml {

c_b_block_header::c_b_block_header(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env)
{
    env->m_blockScalar.m_parentIndent = n;
    env->m_blockScalar.m_explicitDigit = 0;
    env->m_blockScalar.m_chomp = 0;
    WireRun(*this, &c_b_block_header::Run);
}

c_b_block_header::~c_b_block_header() noexcept = default;

void c_b_block_header::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 5;    //no header items at all: CLIP and auto indent
        }
        else
        {
            const uint32_t c = e.At(0);
            if(c >= 0x31 && c <= 0x39)
            {
                m_child = new_ref<c_indentation_indicator>(GetParser(), m_env);
                m_phase = 1;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(c == 0x2D || c == 0x2B)   //'-' or '+'
            {
                m_child = new_ref<c_chomping_indicator>(GetParser(), m_env,
                    c == 0x2D ? EChomp::Strip : EChomp::Keep);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 5;    //neither indicator: both operands absent
        }
    }
    if(m_phase == 1)
    {
        //Indentation digit consumed: an optional chomp indicator may follow.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        else
        {
            const uint32_t c = e.At(0);
            if(c == 0x2D || c == 0x2B)
            {
                m_child = new_ref<c_chomping_indicator>(GetParser(), m_env,
                    c == 0x2D ? EChomp::Strip : EChomp::Keep);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_phase = 5;
    }
    if(m_phase == 3)
    {
        //Chomp indicator consumed: an optional indentation digit may follow.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        else
        {
            const uint32_t c = e.At(0);
            if(c >= 0x31 && c <= 0x39)
            {
                m_child = new_ref<c_indentation_indicator>(GetParser(), m_env);
                m_phase = 4;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_phase = 5;
    }
    if(m_phase == 5)
    {
        m_child = new_ref<s_b_comment>(GetParser(), m_env);
        m_phase = 6;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
