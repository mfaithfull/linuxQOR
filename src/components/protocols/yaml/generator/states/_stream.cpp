// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_stream.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <vector>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "src/components/protocols/yaml/model/stream.h"
#include "src/components/protocols/yaml/model/document.h"
#include "_stream.h"
#include "_document.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    _stream::_stream(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Stream* stream) :
        qor::components::generator::GeneratorState(generator),
        m_steps(),
        m_position(0)
    {
        //Build the whole step list up front so that Enter only has to walk
        //over steps that have already been decided.
        for(size_t index = 0; index < stream->m_documents.size(); ++index)
        {
            qor::protocols::model::yaml::Document* document = stream->m_documents[index].operator->();
            if(index != 0 && !document->m_explicitStart && !stream->m_documents[index - 1]->m_explicitEnd)
            {
                //A document that did not carry its own start marker still
                //needs the separator that ends the previous document, unless
                //the previous document already closed itself with '...'.
                m_steps.push_back({ static_cast<byte>('-'), nullptr });
                m_steps.push_back({ static_cast<byte>('-'), nullptr });
                m_steps.push_back({ static_cast<byte>('-'), nullptr });
                m_steps.push_back({ static_cast<byte>('\n'), nullptr });
            }
            m_steps.push_back({ 0, document });
        }

        Enter = [this]()->void
        {
            if(m_position < m_steps.size())
            {
                const Step& step = m_steps[m_position];
                if(step.document == nullptr)
                {
                    Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), step.ch));
                }
                else
                {
                    //Each document drives its own anchor set, so alias
                    //detection resets at the document boundary.
                    Workflow()->PushState(new_ref<qor::protocols::generator::yaml::_document>(GetGenerator(), step.document));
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

    _stream::~_stream() noexcept = default;

}}}}//qor::protocols::generator::yaml
