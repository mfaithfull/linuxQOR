// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_sequence.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <vector>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/protocols/yaml/model/sequence.h"
#include "src/components/protocols/yaml/model/mapping.h"
#include "src/components/protocols/yaml/model/value.h"
#include "_sequence.h"
#include "_value.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    _sequence::_sequence(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Sequence* sequence, size_t indent, EmittedNodes* emitted) :
        qor::components::generator::GeneratorState(generator),
        m_steps(),
        m_emitted(emitted),
        m_childIndent(indent + 2),
        m_position(0)
    {
        //Build the whole step list up front so that Enter only has to walk
        //over steps that have already been decided.
        if(sequence->m_flow)
        {
            m_steps.push_back({ static_cast<byte>('['), nullptr });
            for(size_t entry = 0; entry < sequence->m_values.size(); ++entry)
            {
                if(entry != 0)
                {
                    m_steps.push_back({ static_cast<byte>(','), nullptr });
                }
                m_steps.push_back({ 0, sequence->m_values[entry].operator->() });
            }
            m_steps.push_back({ static_cast<byte>(']'), nullptr });
        }
        else
        {
            for(size_t entry = 0; entry < sequence->m_values.size(); ++entry)
            {
                //Each block entry opens its own line at the carried indent,
                //including the first, so a nested sequence after a key or a
                //dash lands on the line below it.
                m_steps.push_back({ static_cast<byte>('\n'), nullptr });
                for(size_t pad = 0; pad < indent; ++pad)
                {
                    m_steps.push_back({ static_cast<byte>(' '), nullptr });
                }
                m_steps.push_back({ static_cast<byte>('-'), nullptr });
                qor::protocols::model::yaml::Value* child = sequence->m_values[entry].operator->();
                if(!IsBlockCollectionNode(child) || NeedsIndicatorSpace(child, m_emitted))
                {
                    m_steps.push_back({ static_cast<byte>(' '), nullptr });
                }
                m_steps.push_back({ 0, child });
            }
        }

        Enter = [this]()->void
        {
            if(m_position < m_steps.size())
            {
                const Step& step = m_steps[m_position];
                if(step.value == nullptr)
                {
                    Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), step.ch));
                }
                else
                {
                    //The child lands back in the value state with the deeper
                    //indent so nested block collections line up under this one.
                    Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_value>(GetGenerator(), step.value, m_childIndent, m_emitted));
                }
            }
            else
            {
                m_result.code = qor::components::generator::Result::SUCCESS;
                Workflow()->PopState();
            }
        };

        Resume = [this]()->void
        {
            ++m_position;
        };
    }

    _sequence::~_sequence() noexcept = default;

}}}}//qor::protocols::generator::yaml
