// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NB_NS_PLAIN_IN_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NB_NS_PLAIN_IN_LINE

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/plain_safe_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //nb-ns-plain-in-line(c) ::= (s-white* ns-plain-char(c))*
    //Consumer: one greedy in-line plain run; an s-white run is consumed
    //verbatim only when another ns-plain-char follows on the same line,
    //otherwise it is left for the fold or the parent's separator. Pops when
    //the run is complete.
    class qor_pp_module_interface(QOR_YAML) nb_ns_plain_in_line final : public ParserState, public TextAccumulatorBase, public PlainSafeProbeBase
    {
    public:
        nb_ns_plain_in_line(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs);
        virtual ~nb_ns_plain_in_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        bool* m_prevNs;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NB_NS_PLAIN_IN_LINE
