// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_atrule.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include <vector>

#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/data/formats/css/model/atrule.h"
#include "src/components/data/formats/css/model/comment.h"
#include "src/components/data/formats/css/model/qualifiedrule.h"
#include "src/components/data/formats/css/model/rulemodel.h"
#include "_atrule.h"
#include "_qualifiedrule.h"
#include "_declaration.h"
#include "_text.h"

namespace qor { namespace data { namespace generator { namespace css {

    void PushRuleState(qor::components::generator::Generator* generator, const qor::data::model::css::Rule* rule)
    {
        if(rule->GetType() == qor::data::model::css::RuleType::qualified)
        {
            generator->PushState(new_ref<qor::data::generator::css::_qualifiedrule>(generator,
                static_cast<const qor::data::model::css::QualifiedRule*>(rule)));
        }
        else if(rule->GetType() == qor::data::model::css::RuleType::comment)
        {
            auto comment = static_cast<const qor::data::model::css::Comment*>(rule);
            generator->PushState(new_ref<qor::data::generator::css::_text>(generator, comment->m_text, TextMode::comment));
        }
        else
        {
            generator->PushState(new_ref<qor::data::generator::css::_atrule>(generator,
                static_cast<const qor::data::model::css::AtRule*>(rule)));
        }
    }

    _atrule::_atrule(qor::components::generator::Generator* generator, const qor::data::model::css::AtRule* rule) :
        qor::components::generator::GeneratorState(generator),
        m_rule(rule),
        m_nameText(rule->m_name),
        m_steps(),
        m_position(0)
    {
        if(!m_nameText.empty() && m_nameText.front() == U'@')
        {
            m_nameText.erase(0, 1);
        }
        auto addChar = [this](char ch)->void
        {
            Step step;
            step.m_kind = Step::Char;
            step.m_ch = static_cast<byte>(ch);
            step.m_index = 0;
            m_steps.push_back(step);
        };

        auto addStep = [this](Step::Kind kind, size_t index)->void
        {
            Step step;
            step.m_kind = kind;
            step.m_ch = 0;
            step.m_index = index;
            m_steps.push_back(step);
        };

        m_steps.reserve(5 + (rule->m_declarations.size() * 2) + rule->m_rules.size());

        addChar('@');
        addStep(Step::Name, 0);

        if(!rule->m_prelude.empty())
        {
            addChar(' ');
            addStep(Step::Prelude, 0);
        }

        if(rule->m_declarations.empty() && rule->m_rules.empty())
        {
            addChar(';');
        }
        else
        {
            addChar('{');

            for(size_t index(0); index < rule->m_declarations.size(); ++index)
            {
                if(index != 0)
                {
                    addChar(';');
                }
                addStep(Step::Declaration, index);
            }

            if(!rule->m_declarations.empty() && (!rule->m_rules.empty() || !rule->m_trailingComment.empty()))
            {
                addChar(';');
            }

            for(size_t index(0); index < rule->m_rules.size(); ++index)
            {
                addStep(Step::Rule, index);
            }

            if(!rule->m_trailingComment.empty())
            {
                addStep(Step::Comment, 0);
            }

            addChar('}');
        }

        Enter = [this]()->void
        {
            if(m_position < m_steps.size())
            {
                const Step& step = m_steps[m_position];

                switch(step.m_kind)
                {
                    case Step::Char:
                    {
                        Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), step.m_ch));
                        break;
                    }
                    case Step::Name:
                    {
                        Workflow()->PushState(new_ref<qor::data::generator::css::_text>(GetGenerator(), m_nameText, TextMode::ident));
                        break;
                    }
                    case Step::Prelude:
                    {
                        Workflow()->PushState(new_ref<qor::data::generator::css::_text>(GetGenerator(), m_rule->m_prelude, TextMode::run));
                        break;
                    }
                    case Step::Declaration:
                    {
                        Workflow()->PushState(new_ref<qor::data::generator::css::_declaration>(GetGenerator(), &m_rule->m_declarations[step.m_index]));
                        break;
                    }
                    case Step::Rule:
                    {
                        PushRuleState(GetGenerator(), m_rule->m_rules[step.m_index].get());
                        break;
                    }
                    case Step::Comment:
                    {
                        Workflow()->PushState(new_ref<qor::data::generator::css::_text>(GetGenerator(), m_rule->m_trailingComment, TextMode::comment));
                        break;
                    }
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

    _atrule::~_atrule() noexcept = default;

}}}}//qor::data::generator::css
