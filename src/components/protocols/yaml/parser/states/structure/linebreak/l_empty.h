// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_L_EMPTY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_L_EMPTY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../context.h"
#include "../../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-empty(n,c) ::= (s-line-prefix(n,c) | s-indent-less-than(n)) b-as-line-feed.
    //Consumer: indent run then one break (CRLF as one); flow white may follow.
    class qor_pp_module_interface(QOR_YAML) l_empty final : public ParserState, public CharRunProbeBase
    {
    public:
        l_empty(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~l_empty() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        size_t m_spaces{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_L_EMPTY
