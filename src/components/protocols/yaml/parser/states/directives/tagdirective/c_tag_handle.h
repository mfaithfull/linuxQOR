// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_TAG_HANDLE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_TAG_HANDLE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/tag_handle_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-tag-handle ::= c-named-tag-handle | c-secondary-tag-handle
    //c-primary-tag-handle
    //Consumer: one tag handle; alternatives tried in grammar order.
    class qor_pp_module_interface(QOR_YAML) c_tag_handle final : public ParserState, public TagHandleProbeBase
    {
    public:
        c_tag_handle(Parser* parser, YamlEnv* env);
        virtual ~c_tag_handle() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_kind{-1};        //0 named, 1 secondary, 2 primary
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_C_TAG_HANDLE
