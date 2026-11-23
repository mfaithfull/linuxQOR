// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SHAPE_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SHAPE_PROBE_BASE

#include "../../env.h"
#include "indent_shape_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the block dash-entry line-shape probe shared
    //by the sequence frames and the s-l+block-indented machine users.
    class qor_pp_module_interface(QOR_YAML) BlockShapeProbeBase : public IndentShapeProbeBase
    {
    protected:
        BlockShapeProbeBase() = default;
        ~BlockShapeProbeBase() = default;

        //1 = the line at offset off starts a c-l-block-seq-entry shape ('-'
        //followed by white/EOL/EOS); the env probe enforces the lookahead.
        static int DashShapeAt(YamlEnv& e, size_t off);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SHAPE_PROBE_BASE
