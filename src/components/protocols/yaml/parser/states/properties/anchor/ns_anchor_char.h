// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_NS_ANCHOR_CHAR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_NS_ANCHOR_CHAR

#include "../../../tokens.h"
#include "../../../env.h"
#include "../anchor_property_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-anchor-char ::= ns-char - c-flow-indicator
    //Consumer: exactly one anchor character.
    class qor_pp_module_interface(QOR_YAML) ns_anchor_char final : public ParserState, public AnchorPropertyProbeBase
    {
    public:
        ns_anchor_char(Parser* parser, YamlEnv* env);
        virtual ~ns_anchor_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_PROPERTIES_ANCHOR_NS_ANCHOR_CHAR
