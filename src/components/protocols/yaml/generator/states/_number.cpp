// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_number.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <cmath>
#include <charconv>
#include <system_error>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "_number.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //Read a double from the number model and render it as a YAML decimal
    //number. The standard shortest round trip conversion may choose an
    //exponent, so the number production includes the optional exponent part.
    //Non finite values are rejected because the YAML core schema has no
    //decimal token for them (its .inf/.nan spellings would not re-resolve to
    //the same model value).
    _number::_number(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Number* number) :
        qor::components::generator::GeneratorState(generator),
        m_text{},
        m_length(0),
        m_position(0),
        m_valid(true)
    {
        double value = number->GetValue();

        if(!std::isfinite(value))
        {
            m_valid = false;
        }
        else
        {
            char text[64] = {};

            auto [ptr, errorCode] = std::to_chars(text, text + sizeof(text), value);

            if(errorCode == std::errc())
            {
                m_length = static_cast<size_t>(ptr - text);

                for(size_t index = 0; index < m_length; ++index)
                {
                    m_text[index] = static_cast<byte>(text[index]);
                }
            }
            else
            {
                m_valid = false;
            }
        }

        Enter = [this]()->void
        {
            if(!m_valid)
            {
                m_result.code = qor::components::generator::Result::FAILURE;
                Workflow()->PopState();
            }
            else if(m_position < m_length)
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

    _number::~_number() noexcept = default;

}}}}//qor::protocols::generator::yaml
