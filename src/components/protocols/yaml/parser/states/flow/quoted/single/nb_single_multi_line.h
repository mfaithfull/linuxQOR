// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_SINGLE_MULTI_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_SINGLE_MULTI_LINE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "single_quoted_frame_base.h"
#include "../../../base/flow_line_fold_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //nb-single-multi-line(n) ::= nb-ns-single-in-line ( s-single-next-line(n) | s-white* )
    //Consumer: the first line's content run, then either the next-line
    //chain or the terminating inline white run (preserved verbatim).
    class qor_pp_module_interface(QOR_YAML) nb_single_multi_line final : public ParserState, public SingleQuotedFrameBase, public FlowLineFoldProbeBase
    {
    public:
        nb_single_multi_line(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~nb_single_multi_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_SINGLE_MULTI_LINE
