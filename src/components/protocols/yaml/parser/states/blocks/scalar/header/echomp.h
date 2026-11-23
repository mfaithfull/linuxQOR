// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_ECHOMP
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_ECHOMP

namespace qor { namespace protocols { namespace yaml {

    //Block scalar chomping mode recorded on the YamlEnv header result.
    enum class EChomp
    {
        Strip = -1,   //'-' : discard every trailing break (b-non-content)
        Clip = 0,     //absent : keep exactly one trailing break
        Keep = 1      //'+' : keep every trailing break
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_HEADER_ECHOMP
