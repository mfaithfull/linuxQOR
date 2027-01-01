// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/tokens.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_TOKENS
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_TOKENS

#include <cstdint>

//parser.h must precede state.h and the states/* headers: ParserState's
//helper states (Specific, ZeroOrMore, OneOfARange, Sequence, deferred) and
//state.h's AcceptAll call Parser methods inside their Enter lambdas, so the
//complete Parser type has to be visible when those headers are parsed.
//Including parser.h last left them seeing only state.h's forward declaration,
//which GCC reports as an invalid use of an incomplete type.
#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/optional.h"
#include "src/components/data/parser/states/deferred.h"
#include "src/components/data/parser/tokens.h"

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

}}}//qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_TOKENS