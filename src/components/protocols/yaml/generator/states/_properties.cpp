// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_properties.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/protocols/yaml/model/value.h"
#include "_properties.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    _properties::_properties(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Value* value, EmittedNodes* emitted) :
        qor::components::generator::GeneratorState(generator),
        m_text(),
        m_position(0)
    {
        const std::string anchor = value->GetAnchor();
        const std::string tag = value->GetTag();

        if(emitted != nullptr && emitted->find(value) != emitted->end())
        {
            //The parser resolves an alias to the same model node object, so
            //ref identity in the emitted set says this node was already
            //written under its anchor and comes back as an alias reference.
            m_text = "*" + anchor;
        }
        else
        {
            if(!anchor.empty())
            {
                m_text = "&" + anchor;
                if(emitted != nullptr)
                {
                    //Join the anchored node to the set now, before its
                    //content is written, so a self-referencing child sees it.
                    emitted->insert(value);
                }
            }
            if(!tag.empty())
            {
                //Tags are emitted verbatim in resolved form (G9): shorthand
                //and handle forms re-resolve to the same URI.
                if(!m_text.empty())
                {
                    m_text.push_back(' ');
                }
                m_text += "!<" + tag + ">";
            }
            if(!m_text.empty())
            {
                //Separation space between the properties and the node.
                m_text.push_back(' ');
            }
        }

        Enter = [this]()->void
        {
            if(m_position < m_text.size())
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>(m_text[m_position])));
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

    _properties::~_properties() noexcept = default;

}}}}//qor::protocols::generator::yaml
