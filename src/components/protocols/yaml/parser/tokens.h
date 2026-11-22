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
    //Serious. 'value' is the state token of the root value state (its
    //state cache key); 'document' is the node token of the DocumentNode
    //that l-yaml-stream pushes per completed document onto the framework
    //node stack (an empty stream gets one null-document fallback node).
    enum class yamlToken : uint64_t
    {
        value = static_cast<uint64_t>(eToken::Max) + 1ull,
        document,
    };

    inline const std::map<yamlToken, std::string> yamlTokenNames = {{
        {yamlToken::value, "value"},
        {yamlToken::document, "document"}
    }};

}}}//qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_TOKENS