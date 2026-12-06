// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_componentvalue.md

#ifndef QOR_PP_H_DATA_CSS_GENERATOR_COMPONENTVALUE
#define QOR_PP_H_DATA_CSS_GENERATOR_COMPONENTVALUE

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "src/components/data/formats/css/model/componentvalue.h"
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "_text.h"

namespace qor { namespace data { namespace generator { namespace css {

    //component value list / one component value tree (D140)
    //
    //Drives the D127 _text escaping states and structural ASCIIChar bracket
    //pushes over a ComponentValue vector (the exported serializeComponentValues
    //entry) or a single tree (function args and block contents push child
    //states). Only the function/block bracket pairs are structural; commas and
    //colons are Delim components serialized from their text like any Delim,
    //and Url components emit their whole stored span verbatim (D132).
    class qor_pp_module_interface(QOR_CSS) _componentvalue final : public qor::components::generator::GeneratorState
    {
    public:

        _componentvalue(qor::components::generator::Generator* generator, const std::vector<qor::data::model::css::ComponentValue>* values);
        _componentvalue(qor::components::generator::Generator* generator, const qor::data::model::css::ComponentValue* component);
        virtual ~_componentvalue() noexcept;

    private:

        using ComponentValue = qor::data::model::css::ComponentValue;

        struct PlanItem
        {
            enum class Kind : uint8_t { Text, Char, Child };
            Kind m_kind = Kind::Char;
            std::u32string m_text;
            TextMode m_mode = TextMode::run;
            byte m_char = 0;
            const ComponentValue* m_component = nullptr;
        };

        void Advance();
        void BuildPlan(const ComponentValue& component);
        void AppendText(const std::u32string& text, TextMode mode);
        void AppendChar(byte ch);
        void AppendNumber(double value);
        void AppendUrl(const std::u32string& text);
        void AppendChildren(const std::vector<ComponentValue>& children);

        std::vector<PlanItem> m_plan;
        size_t m_index;
    };

}}}}//qor::data::generator::css

#endif//QOR_PP_H_DATA_CSS_GENERATOR_COMPONENTVALUE
