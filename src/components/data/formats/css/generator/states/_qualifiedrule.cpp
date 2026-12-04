// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_qualifiedrule.md

#include "src/configuration/configuration.h"

#include <cstddef>

#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/data/formats/css/model/qualifiedrule.h"
#include "_qualifiedrule.h"
#include "_declaration.h"
#include "_text.h"

namespace qor { namespace data { namespace generator { namespace css {

    //The push sequence is:
    //   position 0            : selector
    //   position 1            : opening brace
    //   position 2 + 2k       : declaration k
    //   position 2 + 2k + 1   : semicolon before declaration k (k >= 1)
    //   position 2 + 2*count  : closing brace when count == 0
    //   position 2 + 2*count - 1 : closing brace when count > 0
    _qualifiedrule::_qualifiedrule(qor::components::generator::Generator* generator, qor::data::model::css::QualifiedRule* rule) :
        qor::components::generator::GeneratorState(generator),
        m_rule(rule),
        m_count(rule->m_declarations.size()),
        m_position(0)
    {
        Enter = [this]()->void
        {
            if(m_position == 0)
            {
                Workflow()->PushState(new_ref<qor::data::generator::css::_text>(GetGenerator(), m_rule->m_selector, TextMode::run));
            }
            else if(m_position == 1)
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>('{')));
            }
            else if(m_count == 0)
            {
                if(m_position == 2)
                {
                    Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>('}')));
                }
                else
                {
                    m_result.code = qor::components::generator::Result::SUCCESS;
                    Workflow()->PopState();
                }
            }
            else if(m_position < (2 + (m_count * 2) - 1))
            {
                size_t offset = m_position - 2;

                if((offset & 1) == 0)
                {
                    Workflow()->PushState(new_ref<qor::data::generator::css::_declaration>(GetGenerator(), &m_rule->m_declarations[offset / 2]));
                }
                else
                {
                    Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>(';')));
                }
            }
            else if(m_position == (2 + (m_count * 2) - 1))
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>('}')));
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

    _qualifiedrule::~_qualifiedrule() noexcept = default;

}}}}//qor::data::generator::css
