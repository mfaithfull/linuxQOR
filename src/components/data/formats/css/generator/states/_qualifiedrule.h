// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_qualifiedrule.md

#ifndef QOR_PP_H_DATA_CSS_GENERATOR_QUALIFIEDRULE
#define QOR_PP_H_DATA_CSS_GENERATOR_QUALIFIEDRULE

#include <cstddef>

#include "src/components/data/formats/css/model/qualifiedrule.h"
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace data { namespace generator { namespace css {

    //qualified-rule = selector "{" declarations "}"
    //
    //Writes the selector, the braces and the declarations separated by
    //semicolons. Qualified-rule blocks hold declarations only (D133).
    class qor_pp_module_interface(QOR_CSS) _qualifiedrule final : public qor::components::generator::GeneratorState
    {
    public:

        _qualifiedrule(qor::components::generator::Generator* generator, qor::data::model::css::QualifiedRule* rule);
        virtual ~_qualifiedrule() noexcept;

    private:

        qor::data::model::css::QualifiedRule* m_rule;
        size_t m_count;
        size_t m_position;
    };

}}}}//qor::data::generator::css

#endif//QOR_PP_H_DATA_CSS_GENERATOR_QUALIFIEDRULE
