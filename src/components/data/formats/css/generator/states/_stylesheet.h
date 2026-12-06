// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_stylesheet.md

#ifndef QOR_PP_H_DATA_CSS_GENERATOR_STYLESHEET
#define QOR_PP_H_DATA_CSS_GENERATOR_STYLESHEET

#include <cstddef>

#include "src/components/data/formats/css/model/stylesheet.h"
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace data { namespace generator { namespace css {

    //stylesheet = rule*
    //
    //Writes each top-level rule in model order. This is the initial state for a
    //generator run.
    class qor_pp_module_interface(QOR_CSS) _stylesheet final : public qor::components::generator::GeneratorState
    {
    public:

        _stylesheet(qor::components::generator::Generator* generator, const qor::data::model::css::Stylesheet* stylesheet);
        virtual ~_stylesheet() noexcept;

    private:

        const qor::data::model::css::Stylesheet* m_stylesheet;
        size_t m_count;
        size_t m_position;
    };

}}}}//qor::data::generator::css

#endif//QOR_PP_H_DATA_CSS_GENERATOR_STYLESHEET
