// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_blockscalar.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "_blockscalar.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    _blockscalar::_blockscalar(qor::components::generator::Generator* generator, qor::protocols::model::yaml::String* string, size_t indent) :
        qor::components::generator::GeneratorState(generator),
        m_text(),
        m_position(0)
    {
        //Build the whole block scalar up front so that Enter only has to walk
        //over the characters that have already been produced.
        const std::string content = string->GetValue();
        const model::yaml::ScalarStyle style = string->GetStyle();
        const bool folded = (style == model::yaml::ScalarStyle::folded);

        //The model stores the chomped content, so the trailing line feeds it
        //holds say which chomping indicator reproduces them: none strip, one
        //clip, more keep.
        size_t trailing = 0;
        while(trailing < content.size() && content[content.size() - 1 - trailing] == '\n')
        {
            ++trailing;
        }
        const std::string body = content.substr(0, content.size() - trailing);

        std::string header(1, folded ? '>' : '|');

        //A content line that starts with a space would otherwise set the
        //block indentation, so the header states it explicitly.
        if(!body.empty() && body.front() == ' ')
        {
            header.push_back(static_cast<char>('0' + indent));
        }

        if(trailing == 0)
        {
            header.push_back('-');
        }
        else if(trailing >= 2)
        {
            header.push_back('+');
        }

        m_text = header;
        m_text.push_back('\n');

        const std::string pad(indent, ' ');

        if(!body.empty())
        {
            size_t pos = 0;
            bool first = true;
            std::string previous;

            for(;;)
            {
                const size_t nl = body.find('\n', pos);
                const bool last = (nl == std::string::npos);
                const std::string line = body.substr(pos, last ? std::string::npos : nl - pos);

                if(!first)
                {
                    //The break that opens this line. A folded scalar folds a
                    //plain break to a space, so a stored break is written as
                    //a blank line, except beside a more-indented line whose
                    //break the parser keeps as a line feed on its own.
                    m_text.push_back('\n');
                    const bool moreIndented = (!line.empty() && line.front() == ' ')
                        || (!previous.empty() && previous.front() == ' ');
                    if(folded && !moreIndented)
                    {
                        m_text.push_back('\n');
                    }
                }

                m_text += pad;
                m_text += line;

                if(last)
                {
                    break;
                }
                pos = nl + 1;
                previous = line;
                first = false;
            }
        }

        //The break that ends the last content line is the one the consumer
        //emits before its next entry or at the document end, so only the
        //kept line feeds before it are written here.
        for(size_t kept = 1; kept < trailing; ++kept)
        {
            m_text.push_back('\n');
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

    _blockscalar::~_blockscalar() noexcept = default;

}}}}//qor::protocols::generator::yaml
