// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_qualifiedrule.md

#ifndef QOR_PP_H_DATA_CSS_GENERATOR_QUALIFIEDRULE
#define QOR_PP_H_DATA_CSS_GENERATOR_QUALIFIEDRULE

#include <cstddef>
#include <vector>

#include "src/components/data/formats/css/model/qualifiedrule.h"
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace data { namespace generator { namespace css {

    //qualified-rule = selector "{" declarations rules "}" (D142)
    //
    //Writes the selector, the braces, the declarations separated by
    //semicolons, then the nested rules (canonical order; declarations first).
    class qor_pp_module_interface(QOR_CSS) _qualifiedrule final : public qor::components::generator::GeneratorState
    {
    public:

        _qualifiedrule(qor::components::generator::Generator* generator, const qor::data::model::css::QualifiedRule* rule);
        virtual ~_qualifiedrule() noexcept;

    private:

        struct Step
        {
            enum Kind
            {
                Char,
                Selector,
                Declaration,
                Rule,
                Comment
            };

            Kind m_kind;
            byte m_ch;
            size_t m_index;
        };

        const qor::data::model::css::QualifiedRule* m_rule;
        std::vector<Step> m_steps;
        size_t m_position;
    };

}}}}//qor::data::generator::css

#endif//QOR_PP_H_DATA_CSS_GENERATOR_QUALIFIEDRULE
