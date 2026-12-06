// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_atrule.md

#ifndef QOR_PP_H_DATA_CSS_GENERATOR_ATRULE
#define QOR_PP_H_DATA_CSS_GENERATOR_ATRULE

#include <cstddef>
#include <string>
#include <vector>

#include "src/components/data/formats/css/model/atrule.h"
#include "src/components/data/formats/css/model/rulemodel.h"
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"

namespace qor { namespace data { namespace generator { namespace css {

    //Pushes the generator state for a rule, selected by its model type.
    void PushRuleState(qor::components::generator::Generator* generator, const qor::data::model::css::Rule* rule);

    //at-rule = "@" name prelude (";" | "{" declarations rules "}")
    //
    //Writes the at-keyword, the name, the prelude when present, and either a
    //semicolon for an empty block or a block containing declarations followed
    //by nested rules.
    class qor_pp_module_interface(QOR_CSS) _atrule final : public qor::components::generator::GeneratorState
    {
    public:

        _atrule(qor::components::generator::Generator* generator, const qor::data::model::css::AtRule* rule);
        virtual ~_atrule() noexcept;

    private:

        struct Step
        {
            enum Kind
            {
                Char,
                Name,
                Prelude,
                Declaration,
                Rule,
                Comment
            };

            Kind m_kind;
            byte m_ch;
            size_t m_index;
        };

        const qor::data::model::css::AtRule* m_rule;
        std::u32string m_nameText;
        std::vector<Step> m_steps;
        size_t m_position;
    };

}}}}//qor::data::generator::css

#endif//QOR_PP_H_DATA_CSS_GENERATOR_ATRULE
