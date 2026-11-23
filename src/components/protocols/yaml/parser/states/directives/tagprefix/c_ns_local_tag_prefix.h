// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGPREFIX_C_NS_LOCAL_TAG_PREFIX
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGPREFIX_C_NS_LOCAL_TAG_PREFIX

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-local-tag-prefix ::= c-tag ns-uri-char*
    //Consumer: '!' then a greedy (possibly empty) ns-uri-char run.
    class qor_pp_module_interface(QOR_YAML) c_ns_local_tag_prefix final : public ParserState, public CharRunProbeBase
    {
    public:
        c_ns_local_tag_prefix(Parser* parser, YamlEnv* env);
        virtual ~c_ns_local_tag_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES_TAGPREFIX_C_NS_LOCAL_TAG_PREFIX
