// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE_IN_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE_IN_LINE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //s-separate-in-line ::= s-white+ | <start-of-line>. Consumer: a nonempty
    //greedy s-white run; at line start matches empty.
    class qor_pp_module_interface(QOR_YAML) s_separate_in_line final : public ParserState, public CharRunProbeBase
    {
    public:
        s_separate_in_line(Parser* parser, YamlEnv* env);
        virtual ~s_separate_in_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_S_SEPARATE_IN_LINE
