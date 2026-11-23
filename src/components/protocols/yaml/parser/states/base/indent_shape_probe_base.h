// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_INDENT_SHAPE_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_INDENT_SHAPE_PROBE_BASE

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the block indent and block-entry shape probes
    //duplicated as TU-local helpers (LiftSharedStateBases: the document and
    //block collection states).
    class qor_pp_module_interface(QOR_YAML) IndentShapeProbeBase
    {
    protected:
        IndentShapeProbeBase() = default;
        ~IndentShapeProbeBase() = default;

        //Scan the space run at the view front: 1 = a non-space item is visible
        //at offset spaces, 0 = EOS, -1 = more data needed. Nothing consumed.
        static int ScanIndent(YamlEnv& e, size_t& spaces);

        //1 = the content line at offset off starts a block map entry: the '?'
        //explicit indicator followed by white/EOL/EOS, or a c-mapping-value
        //':' (followed by white/EOL/EOS) somewhere on the rest of the line
        //with quoted spans and comments skipped. 0 = no, -1 = more data.
        //Nothing consumed. The env's line-scan owns the whole decision.
        static int MapEntryAt(YamlEnv& e, size_t off);

        //1 = the content line at offset off carries only c-ns-properties
        //tokens: up to two '!'/'&' lead tokens followed by nothing but
        //s-white/comment/EOL/EOS (the node itself sits on a later line).
        //0 = the line starts with something else or carries inline content
        //after the properties. -1 = more data. Nothing consumed; bounded
        //line scan (D2).
        static int PropsOnlyLineAt(YamlEnv& e, size_t off);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_INDENT_SHAPE_PROBE_BASE
