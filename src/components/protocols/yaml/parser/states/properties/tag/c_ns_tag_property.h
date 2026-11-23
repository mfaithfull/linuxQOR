// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_TAG_PROPERTY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_TAG_PROPERTY

#include "../../../tokens.h"
#include "../../../env.h"
#include "tag_property_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-tag-property ::= c-verbatim-tag | c-ns-shorthand-tag
    //c-non-specific-tag
    //Consumer: one tag property by dispatch; resolved tag lands in the env
    //pending tag slot.
    class qor_pp_module_interface(QOR_YAML) c_ns_tag_property final : public ParserState, public TagPropertyProbeBase
    {
    public:
        c_ns_tag_property(Parser* parser, YamlEnv* env);
        virtual ~c_ns_tag_property() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_TAG_PROPERTY
