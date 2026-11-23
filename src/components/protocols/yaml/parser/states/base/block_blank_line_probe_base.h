// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_BLANK_LINE_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_BLANK_LINE_PROBE_BASE

#include <string>

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the block-scalar blank-line probes of the
    //l-empty star shape (SplitBlockScalarStates).
    class qor_pp_module_interface(QOR_YAML) BlockBlankLineProbeBase
    {
    protected:
        BlockBlankLineProbeBase() = default;
        ~BlockBlankLineProbeBase() = default;

        //Provable blank line of the l-strip-empty / l-keep-empty star shape
        //at the view front: a run of at most n spaces then exactly one
        //break. Total length, 0 when the line matches none, -1 when more
        //data is needed to decide.
        static int EmptyBlockLineAt(YamlEnv& e, size_t n);

        //EmptyBlockLineAt generalized to view offset off.
        static int EmptyBlockLineOffAt(YamlEnv& e, size_t n, size_t off);

        //Offset of the first line past every provable complete blank line
        //of at most n spaces, -1 when more data is needed to decide.
        static int ScanBlankLinesAt(YamlEnv& e, size_t n, size_t off);

        //Commits one blank block line, appending one line feed when feed:
        //1 = one line committed, 0 = the star ends here, -1 = more data.
        static int ConsumeBlankBlockLine(YamlEnv& e, size_t n, bool feed, std::string* text);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_BLOCK_BLANK_LINE_PROBE_BASE
