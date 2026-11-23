// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_C_NS_ANCHOR_PROPERTY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_C_NS_ANCHOR_PROPERTY

#include "../../../tokens.h"
#include "../../../env.h"
#include "../anchor_property_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-anchor-property ::= c-anchor ns-anchor-name
    //Consumer: '&' plus the name run; the name lands in the env pending
    //property slot (m_props.m_anchor), applied later by node classes.
    class qor_pp_module_interface(QOR_YAML) c_ns_anchor_property final : public ParserState, public AnchorPropertyProbeBase
    {
    public:
        c_ns_anchor_property(Parser* parser, YamlEnv* env);
        virtual ~c_ns_anchor_property() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_C_NS_ANCHOR_PROPERTY
