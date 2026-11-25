// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_false.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_FALSE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_FALSE

#include <cstddef>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //ns-false ::= "false"
    class qor_pp_module_interface(QOR_YAML) _false final : public qor::components::generator::GeneratorState
    {
    public:

        _false(qor::components::generator::Generator* generator);
        virtual ~_false() noexcept;

    private:

        byte m_text[5];
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_FALSE
