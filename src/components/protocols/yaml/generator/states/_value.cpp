// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_value.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <cmath>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/protocols/yaml/model/value.h"
#include "src/components/protocols/yaml/model/string.h"
#include "src/components/protocols/yaml/model/number.h"
#include "src/components/protocols/yaml/model/sequence.h"
#include "src/components/protocols/yaml/model/mapping.h"
#include "_value.h"
#include "_null.h"
#include "_true.h"
#include "_false.h"
#include "_string.h"
#include "_number.h"
#include "_blockscalar.h"
#include "_sequence.h"
#include "_mapping.h"
#include "_properties.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    _value::_value(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Value* value, size_t indent, EmittedNodes* emitted) :
        qor::components::generator::GeneratorState(generator),
        m_value(value),
        m_emitted(emitted),
        m_indent(indent),
        m_isAlias(false),
        m_hasProperties(false),
        m_position(0)
    {
        //Push the state that writes the node itself, chosen from the value
        //type and the recorded style/flow flags.
        auto pushNodeState = [this]()->void
        {
            switch(m_value->GetType())
            {
                case model::yaml::ValueType::_null:
                {
                    Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_null>(GetGenerator()));
                    break;
                }
                case model::yaml::ValueType::_true:
                {
                    Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_true>(GetGenerator()));
                    break;
                }
                case model::yaml::ValueType::_false:
                {
                    Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_false>(GetGenerator()));
                    break;
                }
                case model::yaml::ValueType::number:
                {
                    //Reach the concrete Number model and let the number
                    //state render its double. Non finite values have no
                    //decimal token in the core schema, so they are
                    //rejected before number is entered.
                    auto numberModel = dynamic_cast<model::yaml::Number*>(m_value->GetValue().operator->());
                    if(numberModel != nullptr && std::isfinite(numberModel->GetValue()))
                    {
                        Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_number>(GetGenerator(), numberModel));
                    }
                    else
                    {
                        m_result.code = qor::components::generator::Result::FAILURE;
                        Workflow()->PopState();
                    }
                    break;
                }
                case model::yaml::ValueType::string:
                {
                    //Reach the concrete String model and route it by the
                    //style the parser recorded: block styles go to the
                    //block scalar state, the flow styles to the string
                    //state, which adds the quoting.
                    auto stringModel = dynamic_cast<model::yaml::String*>(m_value->GetValue().operator->());
                    if(stringModel != nullptr)
                    {
                        const model::yaml::ScalarStyle style = stringModel->GetStyle();
                        if(style == model::yaml::ScalarStyle::literal || style == model::yaml::ScalarStyle::folded)
                        {
                            //The block scalar content sits one level
                            //deeper than the line that introduces it.
                            Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_blockscalar>(GetGenerator(), stringModel, m_indent + 2));
                        }
                        else
                        {
                            Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_string>(GetGenerator(), stringModel));
                        }
                    }
                    else
                    {
                        m_result.code = qor::components::generator::Result::FAILURE;
                        Workflow()->PopState();
                    }
                    break;
                }
                case model::yaml::ValueType::sequence:
                {
                    //Reach the concrete Sequence model and let the
                    //sequence state choose flow or block form from the
                    //recorded flag.
                    auto sequenceModel = dynamic_cast<model::yaml::Sequence*>(m_value->GetValue().operator->());
                    if(sequenceModel != nullptr)
                    {
                        Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_sequence>(GetGenerator(), sequenceModel, m_indent, m_emitted));
                    }
                    else
                    {
                        m_result.code = qor::components::generator::Result::FAILURE;
                        Workflow()->PopState();
                    }
                    break;
                }
                case model::yaml::ValueType::mapping:
                {
                    //Reach the concrete Mapping model and let the mapping
                    //state choose flow or block form from the recorded
                    //flag.
                    auto mappingModel = dynamic_cast<model::yaml::Mapping*>(m_value->GetValue().operator->());
                    if(mappingModel != nullptr)
                    {
                        Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_mapping>(GetGenerator(), mappingModel, m_indent, m_emitted));
                    }
                    else
                    {
                        m_result.code = qor::components::generator::Result::FAILURE;
                        Workflow()->PopState();
                    }
                    break;
                }
                default:
                {
                    //An unrecognised value type cannot be generated.
                    m_result.code = qor::components::generator::Result::FAILURE;
                    Workflow()->PopState();
                    break;
                }
            }
        };

        Enter = [this, pushNodeState]()->void
        {
            if(m_position == 0)
            {
                //An alias resolves to the same model node object, so ref
                //identity in the emitted set says this node was already
                //written and comes back as *name with no node state to
                //follow. A node with anchor or tag properties gets the
                //property prologue before its node state.
                m_isAlias = (m_emitted != nullptr && m_emitted->find(m_value) != m_emitted->end());
                m_hasProperties = !m_isAlias && (!m_value->GetAnchor().empty() || !m_value->GetTag().empty());
                if(m_isAlias || m_hasProperties)
                {
                    Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_properties>(GetGenerator(), m_value, m_emitted));
                }
                else
                {
                    ++m_position;
                    pushNodeState();
                }
            }
            else if(m_position == 1)
            {
                if(m_isAlias || !m_hasProperties)
                {
                    //The alias prologue is the whole node, or the node
                    //state has already been pushed and has completed.
                    m_result.code = qor::components::generator::Result::SUCCESS;
                    Workflow()->PopState();
                }
                else
                {
                    ++m_position;
                    pushNodeState();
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

    _value::~_value() noexcept = default;

}}}}//qor::protocols::generator::yaml
