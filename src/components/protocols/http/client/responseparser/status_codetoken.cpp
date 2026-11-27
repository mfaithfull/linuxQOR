// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/status_codetoken.md

#include "src/configuration/configuration.h"
#include "src/components/data/parser/parser.h"
#include "status_codetoken.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

using namespace qor;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace http {

    status_code::status_code(data::Parser* parser) :
            data::parser::Sequence( parser,
                new_ref<data::parser::DIGIT<uint32_t>>(parser),
                new_ref<data::parser::Sequence>( parser,
                    new_ref<data::parser::DIGIT<uint32_t>>(parser),
                    new_ref<data::parser::DIGIT<uint32_t>>(parser)
                ),
                static_cast<uint64_t>(httpResponseToken::status_code)
            )
    { }

    status_code::~status_code() = default;

    void status_code::Prepare()
    {
        log::debug("Expecting a status code.");
        GetParser()->PushNode(new_ref<StatusCodeNode>());
    }

    void status_code::Emit()
    {
        log::debug("Emitting a status code.");
        std::vector<int> digits;
        auto node = GetParser()->PopNode();
        while(node.IsNotNull() && node->GetToken() != m_token)
        {
            uint64_t token = node->GetToken();
            if(token == static_cast<uint64_t>(data::parser::eToken::Digit))
            {
                auto digitNode = node.AsRef<DigitNode>();
                if(digitNode.IsNotNull())
                {
                    digits.push_back(digitNode->GetValue());
                }
            }
            else
            {
                continuable("Unexpected token.");
            }
            node = GetParser()->PopNode();
        }

        if(node.IsNotNull())
        {
            auto statusCodeNode = node.AsRef<StatusCodeNode>();
            if(statusCodeNode.IsNotNull() && digits.size() >= 3)
            {
                //Digits are popped in reverse order: ones, tens, hundreds.
                unsigned int statusCode = static_cast<unsigned int>(digits[2]) * 100
                    + static_cast<unsigned int>(digits[1]) * 10
                    + static_cast<unsigned int>(digits[0]);
                statusCodeNode->GetObject()->m_statusCode = statusCode;
                log::debug("Status Code: {0}", statusCode);
            }
            GetParser()->PushNode(node);
        }
    }

    void status_code::Fail()
    {
        UnwindNodes();
    }

}}}}//qor::components::protocols::http
