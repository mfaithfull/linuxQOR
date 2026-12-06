// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_declaration.md

#include "src/configuration/configuration.h"

#include <cstddef>

#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/data/formats/css/model/declaration.h"
#include "_declaration.h"
#include "_text.h"

namespace qor { namespace data { namespace generator { namespace css {

    _declaration::_declaration(qor::components::generator::Generator* generator, const qor::data::model::css::Declaration* declaration) :
        qor::components::generator::GeneratorState(generator),
        m_declaration(declaration),
        m_position(0)
    {
        const size_t base = m_declaration->m_comment.empty() ? 0 : 1;

        Enter = [this, base]()->void
        {
            if(base == 1 && m_position == 0)
            {
                Workflow()->PushState(new_ref<qor::data::generator::css::_text>(GetGenerator(), m_declaration->m_comment, TextMode::comment));
            }
            else if(m_position == base)
            {
                Workflow()->PushState(new_ref<qor::data::generator::css::_text>(GetGenerator(), m_declaration->m_name, TextMode::ident));
            }
            else if(m_position == (base + 1))
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>(':')));
            }
            else if(m_position == (base + 2))
            {
                Workflow()->PushState(new_ref<qor::data::generator::css::_text>(GetGenerator(), m_declaration->m_value, TextMode::value));
            }
            else if(m_declaration->m_important)
            {
                static const char important[] = "!important";
                size_t importantPosition = m_position - (base + 3);

                if(importantPosition < (sizeof(important) - 1))
                {
                    Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>(important[importantPosition])));
                }
                else
                {
                    m_result.code = qor::components::generator::Result::SUCCESS;
                    Workflow()->PopState();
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

    _declaration::~_declaration() noexcept = default;

}}}}//qor::data::generator::css
