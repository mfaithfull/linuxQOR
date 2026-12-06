// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/componentvalue.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_COMPONENTVALUE
#define QOR_PP_H_DATA_CSS_MODEL_COMPONENTVALUE

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "src/configuration/configuration.h"
#include "src/components/data/formats/css/model/atrule.h"
#include "src/components/data/formats/css/model/declaration.h"
#include "src/components/data/formats/css/model/qualifiedrule.h"

namespace qor { namespace data { namespace model { namespace css {

    //D140 CSS Syntax 5.3.10 component values as a view over canonical text
    //(D114/D126 unchanged); text decoded as-is, structural operator== (D118).

    enum class ComponentValueKind : uint8_t
    {
        Whitespace,
        String,
        Ident,
        Number,
        Percentage,
        Dimension,
        Hash,
        Url,
        Delim,
        Function,
        SimpleBlock
    };

    //which bracket opened a SimpleBlock; independent of ComponentValueKind.
    enum class ComponentValueBlockKind : uint8_t
    {
        Parenthesis,
        SquareBracket,
        CurlyBrace
    };

    class ComponentValue
    {
    public:

        ComponentValue() = default;

        ComponentValue(ComponentValueKind kind, std::u32string text)
            : m_kind(kind), m_text(std::move(text))
        {
        }

        ComponentValue(ComponentValueKind kind, double number, std::u32string unit)
            : m_kind(kind), m_text(std::move(unit)), m_number(number)
        {
        }

        //Function: text is the name, children the args until the ')'.
        ComponentValue(ComponentValueKind kind, std::u32string text, std::vector<ComponentValue> children)
            : m_kind(kind), m_text(std::move(text)), m_children(std::move(children))
        {
        }

        //SimpleBlock: blockKind the opening bracket, children the contents.
        ComponentValue(ComponentValueKind kind, ComponentValueBlockKind blockKind, std::vector<ComponentValue> children)
            : m_kind(kind), m_blockKind(blockKind), m_children(std::move(children))
        {
        }

        bool operator==(const ComponentValue&) const = default;

        ComponentValueKind m_kind = ComponentValueKind::Whitespace;
        std::u32string m_text;
        double m_number = 0.0;
        ComponentValueBlockKind m_blockKind = ComponentValueBlockKind::SquareBracket;
        std::vector<ComponentValue> m_children;
    };

    //D140 lazily-materialized typed view over canonical text: the view owns a
    //copy of the source text (user-confirmed 5 Dec 2026), so moving or later
    //mutating the owning Declaration/Rule cannot dangle it, and the vector is
    //parsed on first get(). No cache members on the model classes themselves.
    //get() is defined in model/componentvalue.cpp, so the class carries the
    //module export marker (unlike the header-only model types).
    class qor_pp_module_interface(QOR_CSS) ComponentValues
    {
    public:

        ComponentValues() = default;

        explicit ComponentValues(const std::u32string& text)
            : m_text(text)
        {
        }

        //the value text of a declaration
        explicit ComponentValues(const Declaration& declaration)
            : m_text(declaration.m_value)
        {
        }

        //the selector prelude text of a qualified rule
        explicit ComponentValues(const QualifiedRule& rule)
            : m_text(rule.m_selector)
        {
        }

        //the prelude text of an at-rule
        explicit ComponentValues(const AtRule& rule)
            : m_text(rule.m_prelude)
        {
        }

        //Materializes via parseComponentValues on first call (defined in
        //model/componentvalue.cpp so the header stays parser-free).
        const std::vector<ComponentValue>& get();

        const std::u32string& Text() const
        {
            return m_text;
        }

    private:

        std::u32string m_text;
        std::vector<ComponentValue> m_values;
        bool m_materialized = false;
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_COMPONENTVALUE
