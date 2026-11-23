// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_B_NB_LITERAL_NEXT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_B_NB_LITERAL_NEXT

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../base/text_accumulator_base.h"

namespace qor { namespace protocols { namespace yaml {

    //b-nb-literal-next(n) ::= b-as-line-feed l-nb-literal-text(n)
    //Consumer: the one line feed ending the previous literal text line
    //(entering the text), then the next l-nb-literal-text(n). Pushed by
    //l-literal-content only when that whole production is provable;
    //otherwise the star ends and the chomped tail runs.
    class qor_pp_module_interface(QOR_YAML) b_nb_literal_next final : public ParserState, public TextAccumulatorBase
    {
    public:
        b_nb_literal_next(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~b_nb_literal_next() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BLOCKS_SCALAR_LITERAL_B_NB_LITERAL_NEXT
