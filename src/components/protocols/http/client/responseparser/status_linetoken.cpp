// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/status_linetoken.md

#include "src/configuration/configuration.h"
#include "src/components/data/parser/parser.h"
#include "status_linetoken.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

using namespace qor;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace http {

    status_line::status_line(data::Parser* parser) :
            data::parser::Sequence( parser,
                new_ref<version>(parser),
                new_ref<data::parser::Sequence>( parser,
                    new_ref<data::parser::SP<uint32_t>>(parser),
                    new_ref<data::parser::Sequence>( parser,
                        new_ref<status_code>(parser),
                        new_ref<data::parser::Sequence>( parser,
                            new_ref<data::parser::SP<uint32_t>>(parser),
                            new_ref<data::parser::Sequence>( parser,
                                new_ref<reason_phrase>(parser),
                                new_ref<data::parser::CRLF<uint32_t>>(parser)
                            )
                        )
                    )
                ),
                static_cast<uint64_t>(httpResponseToken::status_line)
            )
    { }

    status_line::~status_line() = default;

    void status_line::Prepare()
    {
        log::debug("Expecting a status line.");
        GetParser()->PushNode(new_ref<StatusLineNode>());
    }

    void status_line::Emit()
    {
        log::debug("Emitting a status line.");
        HTTPVersion version;
        unsigned int statusCode = 0;
        std::string reasonPhrase;
        auto node = GetParser()->PopNode();
        while(node.IsNotNull() && node->GetToken() != m_token)
        {
            uint64_t token = node->GetToken();

            if(token == static_cast<uint64_t>(httpResponseToken::version))
            {
                auto versionNode = node.AsRef<VersionNode>();
                if(versionNode.IsNotNull())
                {
                    version = versionNode->GetObject()->m_version;
                }
            }
            else if(token == static_cast<uint64_t>(httpResponseToken::status_code))
            {
                auto statusCodeNode = node.AsRef<StatusCodeNode>();
                if(statusCodeNode.IsNotNull())
                {
                    statusCode = statusCodeNode->GetObject()->m_statusCode;
                }
            }
            else if(token == static_cast<uint64_t>(httpResponseToken::reason_phrase))
            {
                auto reasonPhraseNode = node.AsRef<ReasonPhraseNode>();
                if(reasonPhraseNode.IsNotNull())
                {
                    reasonPhrase = reasonPhraseNode->GetObject()->m_reasonPhrase;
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
            auto statusLineNode = node.AsRef<StatusLineNode>();
            if(statusLineNode.IsNotNull())
            {
                statusLineNode->GetObject()->m_version = version;
                statusLineNode->GetObject()->m_statusCode = statusCode;
                statusLineNode->GetObject()->m_reasonPhrase = reasonPhrase;
            }
            GetParser()->PushNode(node);
        }
    }

    void status_line::Fail()
    {
        UnwindNodes();
    }

}}}}//qor::components::protocols::http
