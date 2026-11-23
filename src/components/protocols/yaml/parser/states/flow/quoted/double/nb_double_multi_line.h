// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_NB_DOUBLE_MULTI_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_NB_DOUBLE_MULTI_LINE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/double_escape_frame_base.h"
#include "../../../base/flow_line_fold_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //nb-double-multi-line(n) ::= nb-ns-double-in-line ( s-double-next-line(n) | s-white* )
    //Consumer: the first line's content run, then either the next-line
    //chain or the terminating inline white run (preserved verbatim).
    class qor_pp_module_interface(QOR_YAML) nb_double_multi_line final : public ParserState, public DoubleEscapeFrameBase, public FlowLineFoldProbeBase
    {
    public:
        nb_double_multi_line(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~nb_double_multi_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_DOUBLE_NB_DOUBLE_MULTI_LINE
