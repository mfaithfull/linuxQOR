// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_TEXT_ACCUMULATOR_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_TEXT_ACCUMULATOR_BASE

#include <string>

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the scalar text accumulator pointer and
    //blank-line state shared by the flow-quoted and block-scalar chains
    //(LiftSharedStateBases: flow_quoted, block_scalars).
    class qor_pp_module_interface(QOR_YAML) TextAccumulatorBase
    {
    protected:
        explicit TextAccumulatorBase(std::string* text) : m_text(text) {}
        ~TextAccumulatorBase() = default;

        //A single plain break folds to one space; each additional blank line
        //folds to one line feed.
        void AppendFoldText(size_t blanks);

        std::string* m_text{nullptr};
        size_t m_blanks{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_TEXT_ACCUMULATOR_BASE
