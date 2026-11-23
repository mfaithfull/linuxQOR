// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE_IN
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE_IN

#include "../../../../tokens.h"
#include "../../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-plain-safe-in ::= ns-char - c-flow-indicator
    //One-item lookahead guard as above, flow indicators excluded.
    class qor_pp_module_interface(QOR_YAML) ns_plain_safe_in final : public ParserState
    {
    public:
        ns_plain_safe_in(Parser* parser, YamlEnv* env);
        virtual ~ns_plain_safe_in() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE_IN
