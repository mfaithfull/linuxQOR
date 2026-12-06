// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/selector.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_SELECTOR
#define QOR_PP_H_DATA_CSS_MODEL_SELECTOR

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace qor { namespace data { namespace model { namespace css {

    //D136 Selectors Level 4 subset AST: immutable after parse, structural
    //operator== on every type (D118). Text is stored decoded as-is; case
    //folding is the DOM matcher's job, not the AST's.

    enum class SelectorCombinator : uint8_t
    {
        Descendant,
        Child,
        NextSibling,
        SubsequentSibling
    };

    enum class SimpleSelectorKind : uint8_t
    {
        Universal,
        Type,
        Id,
        Class,
        Attribute,
        PseudoClass,
        PseudoElement
    };

    enum class AttributeMatch : uint8_t
    {
        Exists,
        Equals,
        Includes,
        DashPrefix,
        Prefix,
        Suffix,
        Substring
    };

    //an+b argument of the :nth-* pseudo-classes; odd = {2,1}, even = {2,0}.
    class Nth
    {
    public:

        Nth() = default;

        Nth(int32_t a, int32_t b) : m_a(a), m_b(b)
        {
        }

        bool operator==(const Nth&) const = default;

        int32_t m_a = 0;
        int32_t m_b = 0;
    };

    class AttributeSelector
    {
    public:

        AttributeSelector() = default;

        AttributeSelector(std::u32string name, AttributeMatch match, std::u32string value, bool caseSensitive)
            : m_name(std::move(name)), m_match(match), m_value(std::move(value)), m_caseSensitive(caseSensitive)
        {
        }

        bool operator==(const AttributeSelector&) const = default;

        std::u32string m_name;
        AttributeMatch m_match = AttributeMatch::Exists;
        std::u32string m_value;
        bool m_caseSensitive = true;
    };

    class SelectorList;

    class SimpleSelector
    {
    public:

        SimpleSelector() = default;

        explicit SimpleSelector(SimpleSelectorKind kind) : m_kind(kind)
        {
        }

        bool operator==(const SimpleSelector&) const = default;

        SimpleSelectorKind m_kind = SimpleSelectorKind::Universal;
        std::u32string m_name;
        AttributeSelector m_attribute;
        Nth m_nth;
        //:not() holds one ComplexSelector wrapped in a SelectorList, :is()/
        //:where()/:matches() the full list; :has(S) the relative list
        //(D144, leading combinator on the ComplexSelector); :nth-*(an+b of S)
        //stores Nth plus m_arguments[0] = S; empty for every other kind.
        std::vector<SelectorList> m_arguments;
    };

    class CompoundSelector
    {
    public:

        bool operator==(const CompoundSelector&) const = default;

        std::vector<SimpleSelector> m_simple;
    };

    //m_combinators has m_compounds.size() - 1 entries, the k-th sitting
    //between compounds k and k+1. m_hasLeading/m_leading carry the leading
    //combinator of a relative selector (D144: :has('> .x') and friends);
    //unused outside relative selector lists.
    class ComplexSelector
    {
    public:

        bool operator==(const ComplexSelector&) const = default;

        std::vector<CompoundSelector> m_compounds;
        std::vector<SelectorCombinator> m_combinators;
        bool m_hasLeading = false;
        SelectorCombinator m_leading = SelectorCombinator::Descendant;
    };

    class SelectorList
    {
    public:

        bool operator==(const SelectorList&) const = default;

        std::vector<ComplexSelector> m_selectors;
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_SELECTOR
