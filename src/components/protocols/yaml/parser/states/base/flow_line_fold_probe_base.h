// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_LINE_FOLD_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_LINE_FOLD_PROBE_BASE

#include "../../env.h"
#include "../structure/linebreak/blank_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Base owning the foldable-break peek shared by the quoted and plain flow
    //scalar chains (SplitFlowScalarStates: PeekDoubleBreak, PeekPlainFold).
    class qor_pp_module_interface(QOR_YAML) FlowLineFoldProbeBase : public BlankLineProbeBase
    {
    protected:
        FlowLineFoldProbeBase() = default;
        ~FlowLineFoldProbeBase() = default;

        //1 = escaped break (allowEscape only), 2 = foldable break, 0 = none,
        //-1 = more data needed; blanks counts blank lines after the first break.
        static int PeekFlowBreak(YamlEnv& e, size_t n, size_t& blanks, bool allowEscape);

        //One complete l-empty(n) blank line at view offset off: its total
        //length, 0 when the line is not blank, -1 when more data is needed.
        static int BlankLineAt(YamlEnv& e, size_t n, size_t off);

        //Commits one complete blank line at the view front. 1/0/-1.
        static int CommitBlankLines(YamlEnv& e, size_t n);

        //Commits a greedy inline s-white run verbatim into out.
        static void CommitWhiteRunVerbatim(YamlEnv& e, std::string& out);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_FLOW_LINE_FOLD_PROBE_BASE
