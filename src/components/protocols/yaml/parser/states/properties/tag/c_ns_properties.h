// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_PROPERTIES
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_PROPERTIES

#include "../../../tokens.h"
#include "../../../env.h"
#include "../anchor_property_probe_base.h"
#include "tag_property_probe_base.h"
#include "../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //c-ns-properties(n,c) ::= (c-ns-tag-property
    //                           (s-separate(n,c) c-ns-anchor-property)?)
    //                        | (c-ns-anchor-property
    //                           (s-separate(n,c) c-ns-tag-property)?)
    //Consumer: one or both properties in either order; the optional second
    //property is taken only when a s-separate to a property start exists
    //(the separator and both properties commit as one unit). Results land
    //in the env pending properties (m_props.m_tag / m_props.m_anchor);
    //nothing is attached here.
    class qor_pp_module_interface(QOR_YAML) c_ns_properties final : public ParserState, public AnchorPropertyProbeBase, public TagPropertyProbeBase
    {
    public:
        c_ns_properties(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_ns_properties() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_TAG_C_NS_PROPERTIES
