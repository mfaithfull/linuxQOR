// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/directives/entry/l_directive.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_L_DIRECTIVE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_L_DIRECTIVE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/tag_handle_probe_base.h"
#include "../../base/directive_version_probe_base.h"
#include "../../base/comment_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-directive ::= c-directive (ns-yaml-directive | ns-tag-directive
    //ns-reserved-directive) s-l-comments
    //Consumer: '%' then the branch chosen by the directive name (YAML/TAG
    //names demand their branch, any other name is reserved), then the
    //trailing comment/blank lines of s-l-comments.
    class qor_pp_module_interface(QOR_YAML) l_directive final : public ParserState, public TagHandleProbeBase, public DirectiveVersionProbeBase, public CommentLineProbeBase
    {
    public:
        l_directive(Parser* parser, YamlEnv* env);
        virtual ~l_directive() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        int m_kind{-1};        //0 YAML, 1 TAG, 2 reserved
        using TagHandleProbeBase::RunLenAt;    //shared scanner disambiguation
        using TagHandleProbeBase::UriRunAt;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_ENTRY_L_DIRECTIVE
