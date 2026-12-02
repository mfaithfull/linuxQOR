// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jiprequestnode.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_REQUESTNODE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_REQUESTNODE

#include <map>
#include <string>
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/tokens.h"
#include "jiprequest.h"

namespace qor { namespace components { namespace protocols { namespace jip {

    enum class jipRequestToken : uint64_t
    {
        request = static_cast<uint64_t>(qor::data::parser::eToken::Max) + 1ull,
    };

    static const std::map<const uint64_t, const std::string> jipRequestTokenNames = {{
        {static_cast<uint64_t>(jipRequestToken::request), "request"},
    }};

    class RequestNode : public qor::data::parser::NodeAdapter<JipRequest>
    {
    public:

        RequestNode() : qor::data::parser::NodeAdapter<JipRequest>(static_cast<uint64_t>(jipRequestToken::request)){ }

        RequestNode(qor::ref_of<JipRequest>::type request) : qor::data::parser::NodeAdapter<JipRequest>(request, static_cast<uint64_t>(jipRequestToken::request)){ }

        virtual ~RequestNode() = default;

    };

}}}}//qor::components::protocols::jip

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_REQUESTNODE
