// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_VERBATIM_TAG
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_VERBATIM_TAG

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/char_run_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-verbatim-tag ::= "!<" ns-uri-char+ '>'
    //Consumer: the whole verbatim tag; the env pending tag becomes the URI.
    class qor_pp_module_interface(QOR_YAML) c_verbatim_tag final : public ParserState, public CharRunProbeBase
    {
    public:
        c_verbatim_tag(Parser* parser, YamlEnv* env);
        virtual ~c_verbatim_tag() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_VERBATIM_TAG
