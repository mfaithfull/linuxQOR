// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/plain/line/ns_plain.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-plain(n,FLOW-OUT|FLOW-IN)  ::= ns-plain-multi-line(n,c)
    //ns-plain(n,BLOCK-KEY|FLOW-KEY) ::= ns-plain-one-line(c) (D1 collapse)
     //Consumer: the body for the context, then the core-schema scalar
     //resolution and attach to the innermost open container (D4), applying
     //the env's pending property (anchor/tag, D8); the container is not
     //popped.
    class qor_pp_module_interface(QOR_YAML) ns_plain final : public ParserState
    {
    public:
        ns_plain(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_plain() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string m_text;
        bool m_prevNs{false};
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN
