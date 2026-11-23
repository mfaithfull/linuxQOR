// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_NS_TAG_DIRECTIVE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_NS_TAG_DIRECTIVE

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/tag_handle_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-tag-directive ::= "TAG" s-separate-in-line c-tag-handle
    //s-separate-in-line ns-tag-prefix
    //Consumer: the whole tag directive; the handle and prefix are stored
    //through YamlEnv::AddTagHandle (storage consulted by shorthand
    //resolution, D8). Named-handle scans stop at '!' per the tag-handle
    //restriction on ns-uri-char.
    class qor_pp_module_interface(QOR_YAML) ns_tag_directive final : public ParserState, public TagHandleProbeBase
    {
    public:
        ns_tag_directive(Parser* parser, YamlEnv* env);
        virtual ~ns_tag_directive() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGDIRECTIVE_NS_TAG_DIRECTIVE
