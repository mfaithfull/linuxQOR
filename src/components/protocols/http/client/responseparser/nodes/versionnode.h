// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/nodes/versionnode.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_VERSIONNODE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_VERSIONNODE

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/nodes/char.h"
#include "../tokendefs.h"
#include "../../../version.h"

namespace qor { namespace components { namespace protocols { namespace http {

    struct Version
    {
        HTTPVersion m_version;
    };

    class VersionNode : public data::parser::NodeAdapter<Version>
    {
    public:

        VersionNode() : data::parser::NodeAdapter<Version>(static_cast<uint64_t>(httpResponseToken::version))
        {
        }

        VersionNode(ref_of<Version>::type version) : data::parser::NodeAdapter<Version>(version, static_cast<uint64_t>(httpResponseToken::version))
        {
        }

        virtual ~VersionNode() = default;

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_VERSIONNODE
