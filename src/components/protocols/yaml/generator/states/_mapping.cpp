// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_mapping.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <vector>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/protocols/yaml/model/mapping.h"
#include "src/components/protocols/yaml/model/sequence.h"
#include "src/components/protocols/yaml/model/pair.h"
#include "src/components/protocols/yaml/model/value.h"
#include "_mapping.h"
#include "_value.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    _mapping::_mapping(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Mapping* mapping, size_t indent, EmittedNodes* emitted) :
        qor::components::generator::GeneratorState(generator),
        m_steps(),
        m_emitted(emitted),
        m_childIndent(indent + 2),
        m_position(0)
    {
        //Build the whole step list up front so that Enter only has to walk
        //over steps that have already been decided.
        if(mapping->m_flow)
        {
            m_steps.push_back({ static_cast<byte>('{'), nullptr });
            for(size_t entry = 0; entry < mapping->m_pairs.size(); ++entry)
            {
                if(entry != 0)
                {
                    m_steps.push_back({ static_cast<byte>(','), nullptr });
                }
                qor::protocols::model::yaml::Pair* pair = mapping->m_pairs[entry].operator->();
                if(pair->m_explicitKey)
                {
                    //The explicit form keeps the key indicator in flow too,
                    //with the key after it on the same line.
                    m_steps.push_back({ static_cast<byte>('?'), nullptr });
                    m_steps.push_back({ static_cast<byte>(' '), nullptr });
                }
                if(pair->m_key.IsNotNull())
                {
                    m_steps.push_back({ 0, pair->m_key.operator->() });
                }
                m_steps.push_back({ static_cast<byte>(':' ), nullptr });
                m_steps.push_back({ static_cast<byte>(' '), nullptr });
                if(pair->m_value.IsNotNull())
                {
                    m_steps.push_back({ 0, pair->m_value.operator->() });
                }
            }
            m_steps.push_back({ static_cast<byte>('}'), nullptr });
        }
        else
        {
            for(size_t entry = 0; entry < mapping->m_pairs.size(); ++entry)
            {
                //Each block entry opens its own line at the carried indent,
                //including the first, so a nested mapping after a key lands
                //on the line below it.
                m_steps.push_back({ static_cast<byte>('\n'), nullptr });
                for(size_t pad = 0; pad < indent; ++pad)
                {
                    m_steps.push_back({ static_cast<byte>(' '), nullptr });
                }
                qor::protocols::model::yaml::Pair* pair = mapping->m_pairs[entry].operator->();
                qor::protocols::model::yaml::Value* key = pair->m_key.IsNotNull() ? pair->m_key.operator->() : nullptr;
                qor::protocols::model::yaml::Value* value = pair->m_value.IsNotNull() ? pair->m_value.operator->() : nullptr;

                if(pair->m_explicitKey)
                {
                    //The explicit form writes the key after the mapping-key
                    //indicator on its own line, then the value after a bare
                    //colon at the entry indent.
                    m_steps.push_back({ static_cast<byte>('?'), nullptr });
                    if(key != nullptr)
                    {
                        if(!IsBlockCollectionNode(key) || NeedsIndicatorSpace(key, m_emitted))
                        {
                            m_steps.push_back({ static_cast<byte>(' '), nullptr });
                        }
                        m_steps.push_back({ 0, key });
                    }
                    m_steps.push_back({ static_cast<byte>('\n'), nullptr });
                    for(size_t pad = 0; pad < indent; ++pad)
                    {
                        m_steps.push_back({ static_cast<byte>(' '), nullptr });
                    }
                }
                else if(key != nullptr)
                {
                    m_steps.push_back({ 0, key });
                }

                m_steps.push_back({ static_cast<byte>(':' ), nullptr });
                if(value != nullptr)
                {
                    if(!IsBlockCollectionNode(value) || NeedsIndicatorSpace(value, m_emitted))
                    {
                        m_steps.push_back({ static_cast<byte>(' '), nullptr });
                    }
                    m_steps.push_back({ 0, value });
                }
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

    _mapping::~_mapping() noexcept = default;

}}}}//qor::protocols::generator::yaml
