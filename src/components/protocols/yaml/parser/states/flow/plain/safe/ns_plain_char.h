// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_CHAR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_CHAR

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/plain_safe_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-plain-char(c) ::= (ns-plain-safe(c) - c-mapping-value - c-comment)
    //                   | ([lookbehind = ns-char] c-comment)
    //                   | (c-mapping-value [lookahead = ns-plain-safe(c)])
    //Consumer: one plain character. ':' is consumed only when a safe
    //character follows (a mapping-value colon otherwise ends the scalar);
    //'#' is consumed only when the previous committed character was an
    //ns-char (*prevNs). Updates *prevNs to whether the consumed code point
    //is an ns-char. Pops on match; latches when the front item starts none.
    class qor_pp_module_interface(QOR_YAML) ns_plain_char final : public ParserState, public TextAccumulatorBase, public PlainSafeProbeBase
    {
    public:
        ns_plain_char(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs);
        virtual ~ns_plain_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        bool* m_prevNs;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_CHAR
