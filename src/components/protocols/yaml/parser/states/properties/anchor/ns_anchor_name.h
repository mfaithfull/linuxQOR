// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_NS_ANCHOR_NAME
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_NS_ANCHOR_NAME

#include "../../../tokens.h"
#include "../../../env.h"
#include "../anchor_property_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-anchor-name ::= ns-anchor-char+
    //Consumer: one greedy anchor-name run.
    class qor_pp_module_interface(QOR_YAML) ns_anchor_name final : public ParserState, public AnchorPropertyProbeBase
    {
    public:
        ns_anchor_name(Parser* parser, YamlEnv* env);
        virtual ~ns_anchor_name() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_NS_ANCHOR_NAME
