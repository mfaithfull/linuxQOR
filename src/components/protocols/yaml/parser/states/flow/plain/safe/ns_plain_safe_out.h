// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE_OUT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE_OUT

#include "../../../../tokens.h"
#include "../../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-plain-safe-out ::= ns-char
    //One-item lookahead guard: verifies the front item is an ns-char and
    //pops without committing; latches when it is not.
    class qor_pp_module_interface(QOR_YAML) ns_plain_safe_out final : public ParserState
    {
    public:
        ns_plain_safe_out(Parser* parser, YamlEnv* env);
        virtual ~ns_plain_safe_out() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE_OUT
