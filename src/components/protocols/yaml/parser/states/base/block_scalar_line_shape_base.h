// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SCALAR_LINE_SHAPE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SCALAR_LINE_SHAPE_BASE

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the predicate-parameterized column-shape
    //probe for the block scalar text lines (SplitBlockScalarStates).
    class qor_pp_module_interface(QOR_YAML) BlockScalarLineShapeBase
    {
    protected:
        BlockScalarLineShapeBase() = default;
        ~BlockScalarLineShapeBase() = default;

        //Line starting at view offset off: n s-space items then pred() at
        //column n. 1 = shape provable, 0 = not one, -1 = more data.
        static int ColumnShapeAt(YamlEnv& e, size_t n, size_t off, bool (*pred)(uint32_t));

        //l-nb-literal-text shape: nb-char at column n.
        static int LiteralLineAt(YamlEnv& e, size_t n, size_t off);

        //s-nb-folded-text shape: ns-char at column n.
        static int FoldedLineAt(YamlEnv& e, size_t n, size_t off);

        //s-nb-spaced-text shape: s-white char at column n.
        static int SpacedLineAt(YamlEnv& e, size_t n, size_t off);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_SCALAR_LINE_SHAPE_BASE
