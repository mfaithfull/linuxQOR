// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_SCALAR_LINE_TEXT_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_SCALAR_LINE_TEXT_BASE

#include "../../env.h"
#include "text_accumulator_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the shared s-indent(n) prologue probe and
    //the verbatim nb-char text loop of the block scalar text lines
    //(SplitBlockScalarStates).
    class qor_pp_module_interface(QOR_YAML) ScalarLineTextBase : public TextAccumulatorBase
    {
    protected:
        explicit ScalarLineTextBase(std::string* text) : TextAccumulatorBase(text) {}
        ~ScalarLineTextBase() = default;

        //Prologue probe for the s-indent(n) unit: pred() must hold at
        //column n. 1 = provable, 0 = predicate false, -1 = more data,
        //-2 = the view starved at end of input.
        static int ProbeIndentChar(YamlEnv& e, size_t n, bool (*pred)(uint32_t));

        //Appends every following nb-char to the text verbatim without
        //consuming the line break. false = the view needs more data.
        bool AppendNbRunToText(YamlEnv& e);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_SCALAR_LINE_TEXT_BASE
