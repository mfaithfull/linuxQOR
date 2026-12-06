// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_declarationlist.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <vector>

#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/data/formats/css/model/declaration.h"
#include "_declarationlist.h"
#include "_declaration.h"

namespace qor { namespace data { namespace generator { namespace css {

    _declarationlist::_declarationlist(qor::components::generator::Generator* generator, const std::vector<qor::data::model::css::Declaration>* declarations) :
        qor::components::generator::GeneratorState(generator),
        m_declarations(declarations),
        m_count(declarations->size()),
        m_index(0),
        m_phase(0)
    {
        Enter = [this]()->void
        {
            if(m_index >= m_count)
            {
                m_result.code = qor::components::generator::Result::SUCCESS;
                Workflow()->PopState();
                return;
            }

            if(m_phase == 0)
            {
                if(m_index > 0)
                {
                    Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>(';')));
                    m_phase = 1;
                }
                else
                {
                    Workflow()->PushState(new_ref<qor::data::generator::css::_declaration>(GetGenerator(), &(*m_declarations)[m_index]));
                    m_phase = 3;
                }
            }
            else if(m_phase == 1)
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>(' ')));
                m_phase = 2;
            }
            else
            {
                Workflow()->PushState(new_ref<qor::data::generator::css::_declaration>(GetGenerator(), &(*m_declarations)[m_index]));
                m_phase = 3;
            }
        };

        Resume = [this]()->void
        {
            if(m_phase == 3)
            {
                ++m_index;
                m_phase = 0;
            }
        };
    }

    _declarationlist::~_declarationlist() noexcept = default;

}}}}//qor::data::generator::css
