// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_NS_SINGLE_IN_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_NS_SINGLE_IN_LINE

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "single_quoted_frame_base.h"

namespace qor { namespace protocols { namespace yaml {

    //nb-ns-single-in-line ::= (s-white* ns-single-char)*
    //Consumer: one greedy in-line run; run-ending white is left to the fold.
    class qor_pp_module_interface(QOR_YAML) nb_ns_single_in_line final : public ParserState, public SingleQuotedFrameBase
    {
    public:
        nb_ns_single_in_line(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_ns_single_in_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_NB_NS_SINGLE_IN_LINE
