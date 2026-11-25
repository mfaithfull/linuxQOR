// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/blocks/mapping/implicit/ns_s_block_map_implicit_key.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_NS_S_BLOCK_MAP_IMPLICIT_KEY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_NS_S_BLOCK_MAP_IMPLICIT_KEY

#include "../../../../tokens.h"
#include "../../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-s-block-map-implicit-key ::= c-s-implicit-json-key(BLOCK-KEY)
    //   | ns-s-implicit-yaml-key(BLOCK-KEY)
     //Dispatcher: the bounded property-skipping JSON/YAML selector (as in
     //the flow implicit entries, D2); the key node attaches through the
     //entry's open mapping.
    class qor_pp_module_interface(QOR_YAML) ns_s_block_map_implicit_key final : public ParserState
    {
    public:
        ns_s_block_map_implicit_key(Parser* parser, YamlEnv* env);
        virtual ~ns_s_block_map_implicit_key() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_MAPPING_IMPLICIT_NS_S_BLOCK_MAP_IMPLICIT_KEY
