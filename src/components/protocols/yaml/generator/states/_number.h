// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_number.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_NUMBER
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_NUMBER

#include <cstddef>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/number.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //ns-dec-number ::= [ '-' ] int [ frac ] [ exp ]
    //
    //Writes the model double in its shortest round-trip form: a leading minus
    //for negative values, no leading zeroes and no leading plus. The standard
    //shortest conversion may choose a fractional point and a signed exponent,
    //both of which the YAML decimal number grammar accepts.
    class qor_pp_module_interface(QOR_YAML) _number final : public qor::components::generator::GeneratorState
    {
    public:

        _number(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Number* number);
        virtual ~_number() noexcept;

    private:

        //A double rendered as decimal digits, a fractional point and a
        //possible exponent fits comfortably in this buffer.
        byte m_text[64];
        size_t m_length;
        size_t m_position;
        bool m_valid;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_NUMBER
