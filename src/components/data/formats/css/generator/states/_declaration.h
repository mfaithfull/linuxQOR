// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_declaration.md

#ifndef QOR_PP_H_DATA_CSS_GENERATOR_DECLARATION
#define QOR_PP_H_DATA_CSS_GENERATOR_DECLARATION

#include <cstddef>

#include "src/components/data/formats/css/model/declaration.h"
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace data { namespace generator { namespace css {

    //declaration = name ":" value [ important ]
    //
    //Writes the property name, the colon, the value and, when the model flag is
    //set, the ASCII text "!important".
    class qor_pp_module_interface(QOR_CSS) _declaration final : public qor::components::generator::GeneratorState
    {
    public:

        _declaration(qor::components::generator::Generator* generator, const qor::data::model::css::Declaration* declaration);
        virtual ~_declaration() noexcept;

    private:

        const qor::data::model::css::Declaration* m_declaration;
        size_t m_position;
    };

}}}}//qor::data::generator::css

#endif//QOR_PP_H_DATA_CSS_GENERATOR_DECLARATION
