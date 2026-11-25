// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_document.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include <vector>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/protocols/yaml/model/document.h"
#include "src/components/protocols/yaml/model/value.h"
#include "_document.h"
#include "_value.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    _document::_document(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Document* document) :
        qor::components::generator::GeneratorState(generator),
        m_steps(),
        m_emitted(),
        m_position(0)
    {
        //Build the whole step list up front so that Enter only has to walk
        //over steps that have already been decided.
        if(document->HasYamlVersion())
        {
            const std::string version = "%YAML " + std::to_string(document->GetYamlMajor()) + "." + std::to_string(document->GetYamlMinor()) + "\n";
            for(char ch : version)
            {
                m_steps.push_back({ static_cast<byte>(ch), nullptr });
            }
        }

        const qor::ref_of<qor::protocols::model::yaml::Value>::type rootRef = document->GetRoot();
        qor::protocols::model::yaml::Value* root = rootRef.IsNotNull() ? rootRef.operator->() : nullptr;

        if(document->m_explicitStart)
        {
            m_steps.push_back({ static_cast<byte>('-'), nullptr });
            m_steps.push_back({ static_cast<byte>('-'), nullptr });
            m_steps.push_back({ static_cast<byte>('-'), nullptr });
            //A block collection root opens its own line, so the break after
            //the marker is the one the root itself emits. A root carrying
            //properties or re-emitted as an alias puts the prologue on the
            //marker's line, so the marker needs its separation space.
            if(!IsBlockCollectionNode(root))
            {
                m_steps.push_back({ static_cast<byte>('\n'), nullptr });
            }
            else if(NeedsIndicatorSpace(root, &m_emitted))
            {
                m_steps.push_back({ static_cast<byte>(' '), nullptr });
            }
        }

        if(root != nullptr)
        {
            m_steps.push_back({ 0, root });
            //Close the root's last line so the next marker or document starts
            //on a fresh line.
            m_steps.push_back({ static_cast<byte>('\n'), nullptr });
        }

        if(document->m_explicitEnd)
        {
            m_steps.push_back({ static_cast<byte>('.'), nullptr });
            m_steps.push_back({ static_cast<byte>('.'), nullptr });
            m_steps.push_back({ static_cast<byte>('.'), nullptr });
            m_steps.push_back({ static_cast<byte>('\n'), nullptr });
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
                    //The root routes through the value state with this
                    //document's emitted-anchor set.
                    Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_value>(GetGenerator(), step.value, 0, &m_emitted));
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

    _document::~_document() noexcept = default;

}}}}//qor::protocols::generator::yaml
