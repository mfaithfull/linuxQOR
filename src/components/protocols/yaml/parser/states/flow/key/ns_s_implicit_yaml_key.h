// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_KEY_NS_S_IMPLICIT_YAML_KEY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_KEY_NS_S_IMPLICIT_YAML_KEY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"
#include "../../base/separate_start_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-s-implicit-yaml-key(c) ::= ns-flow-yaml-node(0,c) s-separate-in-line?
    //   /* at most 1024 characters altogether */
    //Consumer: the key-context node (n = 0: no line-crossing separator
    //inside an implicit key), then the optional inline white run; the
    //committed total from entry enforces the 1024-character ceiling.
    class qor_pp_module_interface(QOR_YAML) ns_s_implicit_yaml_key final : public ParserState, public SeparateStartProbeBase
    {
    public:
        ns_s_implicit_yaml_key(Parser* parser, YamlEnv* env, EContext ctx);
        virtual ~ns_s_implicit_yaml_key() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        int m_phase{0};
        size_t m_start{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_KEY_NS_S_IMPLICIT_YAML_KEY
