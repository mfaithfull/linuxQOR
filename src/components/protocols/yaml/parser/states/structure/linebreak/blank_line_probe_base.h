// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_BLANK_LINE_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_BLANK_LINE_PROBE_BASE

#include "../../../env.h"
#include "../context.h"

namespace qor { namespace protocols { namespace yaml {

    //Linebreak-folder base owning the greedy blank-line peek-and-commit
    //probe used by the l-empty family (SplitStructureStates).
    class qor_pp_module_interface(QOR_YAML) BlankLineProbeBase
    {
    protected:
        BlankLineProbeBase() = default;
        ~BlankLineProbeBase() = default;

        //Peeks forward over one whole l-empty line (space run, flow-context
        //white, one break) and commits each complete one. 1 = one blank
        //line committed (blanks incremented), 0 = stopped (peek discarded),
        //-1 = more data needed.
        static int ConsumeBlankLines(YamlEnv& e, size_t n, EContext ctx, size_t& blanks);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_LINEBREAK_BLANK_LINE_PROBE_BASE
