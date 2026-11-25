// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/alias/c_ns_alias_node.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_ALIAS_C_NS_ALIAS_NODE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_ALIAS_C_NS_ALIAS_NODE

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-alias-node ::= c-alias ns-anchor-name
    //Consumer: '*' and the anchor name (the env's incremental alias reader);
    //the resolved model node - the SAME object the anchor registered (D8) -
     //attaches to the innermost open container, which is not popped (D4).
     //An unknown anchor latches a grammar error (D7).
    class qor_pp_module_interface(QOR_YAML) c_ns_alias_node final : public ParserState
    {
    public:
        c_ns_alias_node(Parser* parser, YamlEnv* env);
        virtual ~c_ns_alias_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_ALIAS_C_NS_ALIAS_NODE
