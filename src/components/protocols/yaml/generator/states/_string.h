// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_string.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_STRING
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_STRING

#include <cstddef>
#include <string>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/string.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //c-single-quoted / c-double-quoted / ns-plain
    //
    //Writes a string scalar in the style the model recorded: single quotes
    //with doubled apostrophes, double quotes with YAML escapes, or bare text
    //when the text is safe as a plain scalar. Unsafe plain text (indicators,
    //': ' or ' #' hazards, edge spaces, control characters, or text that
    //would re-resolve as null/bool/number) falls back to the double-quoted
    //form; a forced style change there is tolerated by the model equality
    //rule (G7).
    class qor_pp_module_interface(QOR_YAML) _string final : public qor::components::generator::GeneratorState
    {
    public:

        _string(qor::components::generator::Generator* generator, qor::protocols::model::yaml::String* string);
        virtual ~_string() noexcept;

    private:

        std::string m_text;
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_STRING
