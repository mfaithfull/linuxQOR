// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN_MULTI_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN_MULTI_LINE

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/text_accumulator_base.h"
#include "../../../base/plain_safe_probe_base.h"
#include "../../../base/flow_line_fold_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-plain-multi-line(n,c) ::= ns-plain-one-line(c)
    //                             s-ns-plain-next-line(n,c)*
    //Consumer: the first line then every provably-continued following line;
    //the right-recursive star is taken by looping. Stops without consuming a
    //fold that has no continuation character.
    class qor_pp_module_interface(QOR_YAML) ns_plain_multi_line final : public ParserState, public TextAccumulatorBase, public PlainSafeProbeBase, public FlowLineFoldProbeBase
    {
    public:
        ns_plain_multi_line(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text, bool* prevNs);
        virtual ~ns_plain_multi_line() noexcept;

    private:
        void Run();
        //1 = a provable plain continuation line follows (a fold then an
        //ns-plain-char after the n-space flow line prefix), 0 = the scalar
        //ends here, -1 = more data needed to decide. The fold and prefix are
        //NOT committed; this only tells the production whether to take a
        //s-ns-plain-next-line frame.
        static int PlainContinuesNextLine(YamlEnv& e, size_t n, EContext ctx);
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        bool* m_prevNs;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN_MULTI_LINE
