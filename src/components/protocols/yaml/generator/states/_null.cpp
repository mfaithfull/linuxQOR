// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_null.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "_null.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    _null::_null(qor::components::generator::Generator* generator) :
        qor::components::generator::GeneratorState(generator),
        m_text{ 0x6e, 0x75, 0x6c, 0x6c },
        m_position(0)
    {
        Enter = [this]()->void
        {
            if(m_position < sizeof(m_text))
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), m_text[m_position]));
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

    _null::~_null() noexcept = default;

}}}}//qor::protocols::generator::yaml
