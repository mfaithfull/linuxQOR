// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_CHOMPED_EMPTY
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_CHOMPED_EMPTY

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"
#include "../header/echomp.h"

namespace qor { namespace protocols { namespace yaml {

    //l-chomped-empty(n,STRIP) ::= l-strip-empty(n)
    //l-chomped-empty(n,CLIP)  ::= l-strip-empty(n)
    //l-chomped-empty(n,KEEP)  ::= l-keep-empty(n) (D1 collapse)
    //Dispatcher: pushes the mode's empty-line tail; pops when it completes.
    class qor_pp_module_interface(QOR_YAML) l_chomped_empty final : public ParserState, public TextAccumulatorBase
    {
    public:
        l_chomped_empty(Parser* parser, YamlEnv* env, size_t n, EChomp mode, std::string* text);
        virtual ~l_chomped_empty() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EChomp m_mode;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_CHOMPED_L_CHOMPED_EMPTY
