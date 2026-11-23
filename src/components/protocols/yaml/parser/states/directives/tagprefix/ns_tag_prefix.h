// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGPREFIX_NS_TAG_PREFIX
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGPREFIX_NS_TAG_PREFIX

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-tag-prefix ::= c-ns-local-tag-prefix | ns-global-tag-prefix
    //Consumer: '!'-led local form, else ns-tag-char-led global form.
    class qor_pp_module_interface(QOR_YAML) ns_tag_prefix final : public ParserState, public CharRunProbeBase
    {
    public:
        ns_tag_prefix(Parser* parser, YamlEnv* env);
        virtual ~ns_tag_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGPREFIX_NS_TAG_PREFIX
