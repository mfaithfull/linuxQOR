// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_CONTEXT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_CONTEXT

namespace qor { namespace protocols { namespace yaml {

    //Structural-context parameter for the section-6 productions the grammar
    //parameterizes by context (D1 collapse); key contexts use the two *_KEY.
    enum class EContext
    {
        BLOCK_OUT,
        BLOCK_IN,
        FLOW_OUT,
        FLOW_IN,
        BLOCK_KEY,
        FLOW_KEY
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_CONTEXT
