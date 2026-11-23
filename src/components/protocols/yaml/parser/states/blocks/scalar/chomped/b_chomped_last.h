// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_B_CHOMPED_LAST
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_B_CHOMPED_LAST

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"
#include "../header/echomp.h"

namespace qor { namespace protocols { namespace yaml {

    //b-chomped-last(STRIP) ::= b-non-content | <end-of-input>
    //b-chomped-last(CLIP)  ::= b-as-line-feed | <end-of-input>
    //b-chomped-last(KEEP)  ::= b-as-line-feed | <end-of-input> (D1 collapse)
    //Consumer: exactly one line break, or nothing at EOS; for CLIP/KEEP the
    //break is an b-as-line-feed and enters the accumulated text as one line
    //feed, for STRIP it is b-non-content and is discarded. Anything else
    //latches (the content chain ended mid-line).
    class qor_pp_module_interface(QOR_YAML) b_chomped_last final : public ParserState, public TextAccumulatorBase
    {
    public:
        b_chomped_last(Parser* parser, YamlEnv* env, EChomp mode, std::string* text);
        virtual ~b_chomped_last() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EChomp m_mode;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_B_CHOMPED_LAST
