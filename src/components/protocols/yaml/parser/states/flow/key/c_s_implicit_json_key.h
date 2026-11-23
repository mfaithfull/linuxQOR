// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_KEY_C_S_IMPLICIT_JSON_KEY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_KEY_C_S_IMPLICIT_JSON_KEY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-s-implicit-json-key(c) ::= c-flow-json-node(0,c) s-separate-in-line?
    //   /* at most 1024 characters altogether */
    //Consumer: the JSON key node (flow collection or quoted scalar, possibly
    //behind properties and their mandatory separator, per c-flow-json-node),
    //then the optional inline white run; same 1024-character ceiling.
    class qor_pp_module_interface(QOR_YAML) c_s_implicit_json_key final : public ParserState, public SeparateStartProbeBase
    {
    public:
        c_s_implicit_json_key(Parser* parser, YamlEnv* env, EContext ctx);
        virtual ~c_s_implicit_json_key() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        int m_phase{0};
        size_t m_start{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_KEY_C_S_IMPLICIT_JSON_KEY
