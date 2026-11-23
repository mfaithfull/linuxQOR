// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_SHORTHAND_TAG
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_SHORTHAND_TAG

#include "../../../tokens.h"
#include "../../../env.h"
#include "tag_property_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-shorthand-tag ::= c-tag-handle ns-tag-char+
    //Consumer: handle plus suffix; the handle resolves through the env
    //tag-handle table ('!' local form, "!!" core schema tag:yaml.org,2002:,
    //named handles looked up; an unregistered named handle latches a grammar
    //error). The resolved tag lands in the env pending tag slot.
    class qor_pp_module_interface(QOR_YAML) c_ns_shorthand_tag final : public ParserState, public TagPropertyProbeBase
    {
    public:
        c_ns_shorthand_tag(Parser* parser, YamlEnv* env);
        virtual ~c_ns_shorthand_tag() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_SHORTHAND_TAG
