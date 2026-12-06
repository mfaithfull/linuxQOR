// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_stylesheet.md

#include "src/configuration/configuration.h"

#include <cstddef>

#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/data/formats/css/model/stylesheet.h"
#include "_stylesheet.h"
#include "_atrule.h"

namespace qor { namespace data { namespace generator { namespace css {

    _stylesheet::_stylesheet(qor::components::generator::Generator* generator, const qor::data::model::css::Stylesheet* stylesheet) :
        qor::components::generator::GeneratorState(generator),
        m_stylesheet(stylesheet),
        m_count(stylesheet->m_rules.size()),
        m_position(0)
    {
        Enter = [this]()->void
        {
            if(m_position < m_count)
            {
                PushRuleState(GetGenerator(), m_stylesheet->m_rules[m_position].get());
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

    _stylesheet::~_stylesheet() noexcept = default;

}}}}//qor::data::generator::css
