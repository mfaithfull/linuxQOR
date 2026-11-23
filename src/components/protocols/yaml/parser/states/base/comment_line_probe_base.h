// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_COMMENT_LINE_PROBE_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_COMMENT_LINE_PROBE_BASE

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the peek-only comment-line unit matcher used
    //by the comment and separator classes (SplitStructureStates).
    class qor_pp_module_interface(QOR_YAML) CommentLineProbeBase
    {
    protected:
        CommentLineProbeBase() = default;
        ~CommentLineProbeBase() = default;

        //Matches one (s-separate-in-line? c-nb-comment-text?) b-comment unit
        //at the current position without committing. 1 = matched (total
        //peeked length in len, inline white length in ws), 0 = no match,
        //-1 = more data.
        static int CommentLineUnit(YamlEnv& e, size_t& len, size_t& ws);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_COMMENT_LINE_PROBE_BASE
