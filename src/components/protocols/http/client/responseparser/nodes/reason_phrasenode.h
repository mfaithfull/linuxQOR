// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/nodes/reason_phrasenode.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_REASON_PHRASENODE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_REASON_PHRASENODE

#include <string>

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/nodes/char.h"
#include "../tokendefs.h"

namespace qor { namespace components { namespace protocols { namespace http {

    struct ReasonPhrase
    {
        std::string m_reasonPhrase;
    };

    class ReasonPhraseNode : public data::parser::NodeAdapter<ReasonPhrase>
    {
    public:

        ReasonPhraseNode() : data::parser::NodeAdapter<ReasonPhrase>(static_cast<uint64_t>(httpResponseToken::reason_phrase))
        {
        }

        ReasonPhraseNode(ref_of<ReasonPhrase>::type reason_phrase) : data::parser::NodeAdapter<ReasonPhrase>(reason_phrase, static_cast<uint64_t>(httpResponseToken::reason_phrase))
        {
        }

        virtual ~ReasonPhraseNode() = default;

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_REASON_PHRASENODE
