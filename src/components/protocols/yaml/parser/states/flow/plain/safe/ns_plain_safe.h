// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-plain-safe(FLOW-OUT|BLOCK-KEY) ::= ns-plain-safe-out
    //ns-plain-safe(FLOW-IN|FLOW-KEY)  ::= ns-plain-safe-in (D1 collapse)
    //Dispatcher: pushes the context's safe predicate; pops when it pops.
    class qor_pp_module_interface(QOR_YAML) ns_plain_safe final : public ParserState
    {
    public:
        ns_plain_safe(Parser* parser, YamlEnv* env, EContext ctx);
        virtual ~ns_plain_safe() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_SAFE
