// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_S_NS_PLAIN_NEXT_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_S_NS_PLAIN_NEXT_LINE

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/plain_safe_probe_base.h"
#include "../../../base/flow_line_fold_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-ns-plain-next-line(n,c) ::= s-flow-folded(n) ns-plain-char(c)
    //                              nb-ns-plain-in-line(c)
    //Consumer: one line fold (one space, or one line feed per blank line
    //past the first break), then the continuation line's mandatory first
    //plain character and its in-line run. Pushed by the multi-line
    //production only when a continuation character is provably present.
    class qor_pp_module_interface(QOR_YAML) s_ns_plain_next_line final : public ParserState, public TextAccumulatorBase, public PlainSafeProbeBase, public FlowLineFoldProbeBase
    {
    public:
        s_ns_plain_next_line(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text, bool* prevNs);
        virtual ~s_ns_plain_next_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        bool* m_prevNs;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_S_NS_PLAIN_NEXT_LINE
