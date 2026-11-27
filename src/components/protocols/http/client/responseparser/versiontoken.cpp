// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/versiontoken.md

#include "src/configuration/configuration.h"
#include "src/components/data/parser/parser.h"
#include "versiontoken.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

using namespace qor;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace http {

    version::version(data::Parser* parser) :
            data::parser::Sequence( parser,
                new_ref<data::parser::Specific<uint32_t>>( parser, 'H'),
                new_ref<data::parser::Sequence>( parser,
                    new_ref<data::parser::Specific<uint32_t>>( parser, 'T'),
                    new_ref<data::parser::Sequence>( parser,
                        new_ref<data::parser::Specific<uint32_t>>( parser, 'T'),
                        new_ref<data::parser::Sequence>( parser,
                            new_ref<data::parser::Specific<uint32_t>>( parser, 'P'),
                            new_ref<data::parser::Sequence>( parser,
                                new_ref<data::parser::Specific<uint32_t>>( parser, '/'),
                                new_ref<data::parser::Sequence>( parser,
                                    new_ref<data::parser::DIGIT<uint32_t>>(parser),
                                    new_ref<data::parser::Sequence>( parser,
                                        new_ref<data::parser::Specific<uint32_t>>( parser, '.'),
                                        new_ref<data::parser::DIGIT<uint32_t>>(parser)
                                    )
                                )
                            )
                        )
                    )
                ),
                static_cast<uint64_t>(httpResponseToken::version)
            )
    { }

    version::~version() = default;

    void version::Prepare()
    {
        log::debug("Expecting an HTTP version.");
        GetParser()->PushNode(new_ref<VersionNode>());
    }

    void version::Emit()
    {
        log::debug("Emitting an HTTP version.");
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
            auto versionNode = node.AsRef<VersionNode>();
            if(versionNode.IsNotNull() && digits.size() >= 2)
            {
                //Digits are popped in reverse order: minor first, then major.
                versionNode->GetObject()->m_version.minor = static_cast<unsigned int>(digits[0]);
                versionNode->GetObject()->m_version.major = static_cast<unsigned int>(digits[1]);
            }
            GetParser()->PushNode(node);
        }
    }

    void version::Fail()
    {
        UnwindNodes();
    }

}}}}//qor::components::protocols::http
