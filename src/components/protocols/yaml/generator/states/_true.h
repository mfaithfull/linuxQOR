// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_true.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_TRUE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_TRUE

#include <cstddef>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //ns-true ::= "true"
    class qor_pp_module_interface(QOR_YAML) _true final : public qor::components::generator::GeneratorState
    {
    public:

        _true(qor::components::generator::Generator* generator);
        virtual ~_true() noexcept;

    private:

        byte m_text[4];
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_TRUE
