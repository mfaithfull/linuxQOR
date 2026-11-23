// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_CHOMPED_EMPTY_TAIL_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_CHOMPED_EMPTY_TAIL_BASE

#include <string>

#include "../../../../env.h"
#include "../../../base/block_blank_line_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Chomped-folder base owning the shared l-strip-empty / l-keep-empty
    //star-plus-tail skeleton and the trail-comment probes.
    class qor_pp_module_interface(QOR_YAML) ChompedEmptyTailBase : public BlockBlankLineProbeBase
    {
    protected:
        explicit ChompedEmptyTailBase(std::string* text = nullptr) : m_text(text) {}
        ~ChompedEmptyTailBase() = default;

        //Skeleton phase of l-strip-empty and l-keep_empty: commit every
        //complete blank line of at most n spaces (one line feed to the
        //text when feed), then peek for the optional trailing comment.
        //1 = a trailing comment is provable, 0 = none or end of input,
        //-1 = more data.
        int EmptyTailPhase(YamlEnv& e, size_t n, bool feed);

        //1 when the line at the view front starts an l-trail-comments
        //shape: strictly fewer than n spaces then '#'. 0 = not one,
        //-1 = more data.
        static int TrailCommentStartAt(YamlEnv& e, size_t n);

        //1 when the line at the view front is a complete l-comment line
        //(blank or comment). 0 = content line, -1 = more data.
        static int CommentLineAt(YamlEnv& e);

        std::string* m_text{nullptr};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_CHOMPED_EMPTY_TAIL_BASE
