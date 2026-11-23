// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_FIRST
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_FIRST

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/plain_safe_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-plain-first(c) ::= (ns-char - c-indicator)
    //                    | ((c-mapping-key | c-mapping-value | c-sequence-entry)
    //                       [lookahead = ns-plain-safe(c)])
    //Consumer: exactly one first plain character, appended to the text;
    //sets *prevNs true only for the ns-char branch (an indicator start is
    //not an ns-char). Pops on match; latches when the front item starts no
    //ns-plain-first.
    class qor_pp_module_interface(QOR_YAML) ns_plain_first final : public ParserState, public TextAccumulatorBase, public PlainSafeProbeBase
    {
    public:
        ns_plain_first(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs);
        virtual ~ns_plain_first() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        bool* m_prevNs;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_SAFE_NS_PLAIN_FIRST
