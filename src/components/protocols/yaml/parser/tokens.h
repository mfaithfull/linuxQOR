// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_TOKENS
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_TOKENS

#include <map>
#include <string>

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/optional.h"
#include "src/components/data/parser/states/deferred.h"
#include "src/components/data/parser/tokens.h"
#include "src/components/data/parser/parser.h"

namespace qor { namespace protocols { namespace yaml {

    using namespace qor::data;
    using namespace qor::data::parser;

    //The streaming grammar states carry no emitted-token plumbing: they
    //consume through YamlEnv and latch grammar errors through thrown
    //Serious. The one token that survives is the root contract shared by
    //the stream's value state, its ValueNode and the reader test.
    enum class yamlToken : uint64_t
    {
        value = static_cast<uint64_t>(eToken::Max) + 1ull,
    };

    inline const std::map<yamlToken, std::string> yamlTokenNames = {{
        {yamlToken::value, "value"}
    }};

}}}//qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_TOKENS