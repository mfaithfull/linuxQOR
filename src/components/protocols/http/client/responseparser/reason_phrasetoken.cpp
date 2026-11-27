// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/reason_phrasetoken.md

#include "src/configuration/configuration.h"
#include "src/components/data/parser/parser.h"
#include "reason_phrasetoken.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"

using namespace qor;
using namespace qor::data::parser;

namespace qor { namespace components { namespace protocols { namespace http {

    void fobst::Emit()
    {
        char c = static_cast<char>(m_result.first);
        GetParser()->PushNode(
            new_ref<data::parser::CharNode>(
                c, static_cast<uint64_t>(httpResponseToken::fobst)
            ).template AsRef<Node>()
        );
    }

    void reason_phrase::Prepare()
    {
        log::debug("Expecting a reason phrase.");
        GetParser()->PushNode(new_ref<ReasonPhraseNode>());
    }

    void reason_phrase::Emit()
    {
        log::debug("Emitting a reason phrase.");
        std::vector<char> chars;
        auto node = GetParser()->PopNode();
        while(node.IsNotNull() && node->GetToken() != m_token)
        {
            uint64_t token = node->GetToken();
            if(token == static_cast<uint64_t>(httpResponseToken::fobst))
            {
                auto charNode = node.AsRef<data::parser::CharNode>();
                if(charNode.IsNotNull())
                {
                    chars.push_back(charNode->GetValue());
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
            auto reasonPhraseNode = node.AsRef<ReasonPhraseNode>();
            if(reasonPhraseNode.IsNotNull())
            {
                //Characters are popped in reverse order.
                reasonPhraseNode->GetObject()->m_reasonPhrase = std::string(chars.rbegin(), chars.rend());
                log::debug("Reason Phrase: {0}", reasonPhraseNode->GetObject()->m_reasonPhrase);
            }
            GetParser()->PushNode(node);
        }
    }

    void reason_phrase::Fail()
    {
        UnwindNodes();
    }

}}}}//qor::components::protocols::http
