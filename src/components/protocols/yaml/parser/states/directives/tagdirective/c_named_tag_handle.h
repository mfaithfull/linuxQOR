// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_NAMED_TAG_HANDLE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_NAMED_TAG_HANDLE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-named-tag-handle ::= c-tag ns-word-char+ c-tag
    //Consumer: '!' name '!' (name is ns-word-char+, not uri chars).
    class qor_pp_module_interface(QOR_YAML) c_named_tag_handle final : public ParserState, public CharRunProbeBase
    {
    public:
        c_named_tag_handle(Parser* parser, YamlEnv* env);
        virtual ~c_named_tag_handle() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_NAMED_TAG_HANDLE
