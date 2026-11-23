// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_SEPARATOR_LINES_PHASE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_SEPARATOR_LINES_PHASE_BASE

#include "../../base/char_run_probe_base.h"
#include "../../base/comment_line_probe_base.h"
#include "../../base/exact_space_run_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Separator-folder base for the s-separate-lines(n) phase machine,
    //composing the comment-line unit, exact-space run, and white-run probes.
    class qor_pp_module_interface(QOR_YAML) SeparatorLinesPhaseBase : public CommentLineProbeBase, public ExactSpaceRunBase, public CharRunProbeBase
    {
    protected:
        SeparatorLinesPhaseBase(size_t n = 0) : ExactSpaceRunBase(n) { }
        ~SeparatorLinesPhaseBase() = default;

        //Machine phase carried across resume calls (0 comment units, 1
        //l-comment* continuation, 2 line prefix).
        int m_phase{0};

        //Runs the machine to completion: 0 = more data needed, 1 = matched.
        int SeparateLinesPhase(YamlEnv& e);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_STRUCTURE_SEPARATOR_SEPARATOR_LINES_PHASE_BASE
