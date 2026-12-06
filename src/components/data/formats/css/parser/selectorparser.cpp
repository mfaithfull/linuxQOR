// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/selectorparser.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "src/qor/flyers/error/error.h"
#include "selectorparser.h"

namespace qor { namespace data { namespace parser { namespace css {

    //namespace-scope aliases so the return types of the out-of-class member
    //definitions resolve (the class-scope using aliases are not visible there).
    using SelectorList = model::css::SelectorList;
    using ComplexSelector = model::css::ComplexSelector;
    using CompoundSelector = model::css::CompoundSelector;
    using SimpleSelector = model::css::SimpleSelector;
    using SimpleSelectorKind = model::css::SimpleSelectorKind;
    using AttributeMatch = model::css::AttributeMatch;
    using SelectorCombinator = model::css::SelectorCombinator;
    using Nth = model::css::Nth;

    const cssTokenValue* SelectorParser::Peek(size_t ahead) const
    {
        size_t index = m_pos + ahead;
        return index < m_tokens.size() ? &m_tokens[index] : nullptr;
    }

    uint32_t SelectorParser::Kind(size_t ahead) const
    {
        const cssTokenValue* token = Peek(ahead);
        return token ? token->m_kind : 0u;
    }

    bool SelectorParser::IsDelim(char32_t ch, size_t ahead) const
    {
        const cssTokenValue* token = Peek(ahead);
        return token
            && token->m_kind == static_cast<uint32_t>(cssToken::delim)
            && token->m_textLength == 1
            && m_arena[token->m_textOffset] == ch;
    }

    std::u32string SelectorParser::Text(size_t index) const
    {
        const cssTokenValue& token = m_tokens[index];
        return m_arena.substr(token.m_textOffset, token.m_textLength);
    }

    size_t SelectorParser::SkipWhitespace()
    {
        size_t skipped = 0;
        while(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::whitespace))
        {
            ++m_pos;
            ++skipped;
        }
        return skipped;
    }

    bool SelectorParser::AtEnd() const
    {
        return m_pos >= m_tokens.size();
    }

    void SelectorParser::Fail(const char* message) const
    {
        throw qor::Serious(std::string("css selector: ") + message);
    }

    std::u32string SelectorParser::ToLower(const std::u32string& text)
    {
        std::u32string lower = text;
        for(char32_t& ch : lower)
        {
            if(ch >= U'A' && ch <= U'Z')
            {
                ch = static_cast<char32_t>(ch + 32);
            }
        }
        return lower;
    }

    //D144 acceptance set: the D136 structural pseudos plus the remaining
    //Level 4 named pseudo-classes. :lang()/:dir() and :nth-col/:nth-last-col
    //stay out of scope.
    bool SelectorParser::IsNamedPseudoClass(const std::u32string& lower)
    {
        static const std::u32string names[] = {
            U"root", U"empty", U"first-child", U"last-child", U"only-child",
            U"first-of-type", U"last-of-type", U"only-of-type",
            U"any-link", U"link", U"visited", U"focus", U"focus-visible",
            U"focus-within", U"hover", U"active", U"target", U"checked",
            U"disabled", U"enabled", U"read-only", U"read-write",
            U"placeholder-shown", U"default", U"valid", U"invalid",
            U"in-range", U"out-of-range", U"required", U"optional",
            U"current", U"past", U"future"
        };
        for(const std::u32string& name : names)
        {
            if(lower == name)
            {
                return true;
            }
        }
        return false;
    }

    int32_t SelectorParser::ParseSignedInteger(const std::u32string& text)
    {
        size_t index = 0;
        int32_t sign = 1;
        if(index < text.size() && (text[index] == U'+' || text[index] == U'-'))
        {
            sign = text[index] == U'-' ? -1 : 1;
            ++index;
        }
        if(index >= text.size())
        {
            throw qor::Serious("css selector: expected an integer");
        }
        int32_t value = 0;
        for(; index < text.size(); ++index)
        {
            if(text[index] < U'0' || text[index] > U'9')
            {
                throw qor::Serious("css selector: expected an integer");
            }
            value = value * 10 + static_cast<int32_t>(text[index] - U'0');
        }
        return sign * value;
    }

    //dimension token text for the an form: signed digits then a lone n/N.
    int32_t SelectorParser::ParseANumber(const std::u32string& dimensionText)
    {
        size_t index = 0;
        int32_t sign = 1;
        if(index < dimensionText.size() && (dimensionText[index] == U'+' || dimensionText[index] == U'-'))
        {
            sign = dimensionText[index] == U'-' ? -1 : 1;
            ++index;
        }
        size_t digitsStart = index;
        while(index < dimensionText.size() && dimensionText[index] >= U'0' && dimensionText[index] <= U'9')
        {
            ++index;
        }
        if(index == digitsStart || index + 1 != dimensionText.size()
            || (dimensionText[index] != U'n' && dimensionText[index] != U'N'))
        {
            throw qor::Serious("css selector: expected an n-dimension");
        }
        int32_t value = 0;
        for(size_t digit = digitsStart; digit < index; ++digit)
        {
            value = value * 10 + static_cast<int32_t>(dimensionText[digit] - U'0');
        }
        return sign * value;
    }

    SelectorList SelectorParser::Parse()
    {
        SkipWhitespace();
        if(AtEnd())
        {
            Fail("empty selector list");
        }
        SelectorList list = ParseSelectorList();
        SkipWhitespace();
        if(!AtEnd())
        {
            Fail("trailing input after selector");
        }
        return list;
    }

    SelectorList SelectorParser::ParseSelectorList()
    {
        SelectorList list;
        list.m_selectors.push_back(ParseComplexSelector());
        while(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::comma))
        {
            ++m_pos;
            SkipWhitespace();
            list.m_selectors.push_back(ParseComplexSelector());
        }
        return list;
    }

    SelectorList SelectorParser::ParseRelativeSelectorList()
    {
        //D144: the :has() argument list - each entry may start with a
        //combinator, recorded on the ComplexSelector.
        SelectorList list;
        list.m_selectors.push_back(ParseComplexSelector(true));
        while(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::comma))
        {
            ++m_pos;
            SkipWhitespace();
            list.m_selectors.push_back(ParseComplexSelector(true));
        }
        return list;
    }

    ComplexSelector SelectorParser::ParseComplexSelector()
    {
        return ParseComplexSelector(false);
    }

    ComplexSelector SelectorParser::ParseComplexSelector(bool allowLeading)
    {
        ComplexSelector complex;
        if(allowLeading)
        {
            SkipWhitespace();
            if(IsDelim(U'>'))
            {
                complex.m_hasLeading = true;
                complex.m_leading = SelectorCombinator::Child;
            }
            else if(IsDelim(U'+'))
            {
                complex.m_hasLeading = true;
                complex.m_leading = SelectorCombinator::NextSibling;
            }
            else if(IsDelim(U'~'))
            {
                complex.m_hasLeading = true;
                complex.m_leading = SelectorCombinator::SubsequentSibling;
            }
            if(complex.m_hasLeading)
            {
                ++m_pos;
                SkipWhitespace();
            }
        }
        complex.m_compounds.push_back(ParseCompound());
        for(;;)
        {
            size_t saved = m_pos;
            bool hadWhitespace = SkipWhitespace() > 0;
            if(AtEnd() || Kind() == static_cast<uint32_t>(cssToken::comma)
                || Kind() == static_cast<uint32_t>(cssToken::paren_close))
            {
                m_pos = saved;
                break;
            }
            SelectorCombinator combinator = SelectorCombinator::Descendant;
            bool explicitCombinator = false;
            if(IsDelim(U'>'))
            {
                combinator = SelectorCombinator::Child;
                explicitCombinator = true;
            }
            else if(IsDelim(U'+'))
            {
                combinator = SelectorCombinator::NextSibling;
                explicitCombinator = true;
            }
            else if(IsDelim(U'~'))
            {
                combinator = SelectorCombinator::SubsequentSibling;
                explicitCombinator = true;
            }

            if(explicitCombinator)
            {
                ++m_pos;
                SkipWhitespace();
                if(AtEnd() || Kind() == static_cast<uint32_t>(cssToken::comma)
                    || Kind() == static_cast<uint32_t>(cssToken::paren_close))
                {
                    Fail("trailing combinator");
                }
                complex.m_combinators.push_back(combinator);
                complex.m_compounds.push_back(ParseCompound());
            }
            else if(hadWhitespace)
            {
                complex.m_combinators.push_back(SelectorCombinator::Descendant);
                complex.m_compounds.push_back(ParseCompound());
            }
            else
            {
                m_pos = saved;
                break;
            }
        }
        return complex;
    }

    CompoundSelector SelectorParser::ParseCompound()
    {
        CompoundSelector compound;
        for(;;)
        {
            if(AtEnd())
            {
                break;
            }
            uint32_t kind = Kind();
            if(kind == static_cast<uint32_t>(cssToken::ident))
            {
                if(!compound.m_simple.empty())
                {
                    break;
                }
                SimpleSelector simple(SimpleSelectorKind::Type);
                simple.m_name = Text(m_pos);
                ++m_pos;
                compound.m_simple.push_back(std::move(simple));
            }
            else if(IsDelim(U'*'))
            {
                compound.m_simple.push_back(SimpleSelector(SimpleSelectorKind::Universal));
                ++m_pos;
            }
            else if(IsDelim(U'.'))
            {
                ++m_pos;
                if(AtEnd() || Kind() != static_cast<uint32_t>(cssToken::ident))
                {
                    Fail("expected an ident after '.'");
                }
                SimpleSelector simple(SimpleSelectorKind::Class);
                simple.m_name = Text(m_pos);
                ++m_pos;
                compound.m_simple.push_back(std::move(simple));
            }
            else if(kind == static_cast<uint32_t>(cssToken::hash))
            {
                std::u32string name = Text(m_pos);
                name.erase(name.begin()); //the hash token span includes the '#'
                SimpleSelector simple(SimpleSelectorKind::Id);
                simple.m_name = std::move(name);
                ++m_pos;
                compound.m_simple.push_back(std::move(simple));
            }
            else if(kind == static_cast<uint32_t>(cssToken::colon))
            {
                compound.m_simple.push_back(ParsePseudo());
            }
            else if(kind == static_cast<uint32_t>(cssToken::bracket_open))
            {
                compound.m_simple.push_back(ParseAttribute());
            }
            else
            {
                break;
            }
        }
        if(compound.m_simple.empty())
        {
            Fail("expected a simple selector");
        }
        return compound;
    }

    SimpleSelector SelectorParser::ParseAttribute()
    {
        ++m_pos; //'['
        if(AtEnd() || Kind() != static_cast<uint32_t>(cssToken::ident))
        {
            Fail("expected an attribute name");
        }
        model::css::AttributeSelector attribute;
        attribute.m_name = Text(m_pos);
        ++m_pos;

        SkipWhitespace();
        if(!AtEnd())
        {
            if(IsDelim(U'='))
            {
                attribute.m_match = AttributeMatch::Equals;
                ++m_pos;
            }
            else if(IsDelim(U'~') || IsDelim(U'|') || IsDelim(U'^') || IsDelim(U'$') || IsDelim(U'*'))
            {
                //Invariant: the token at m_pos is a single-char delim, so
                //m_textOffset indexes exactly one arena code point.
                char32_t op = m_arena[m_tokens[m_pos].m_textOffset];
                ++m_pos;
                if(AtEnd() || !IsDelim(U'='))
                {
                    Fail("expected '=' in attribute selector");
                }
                ++m_pos;
                switch(op)
                {
                    case U'~': attribute.m_match = AttributeMatch::Includes; break;
                    case U'|': attribute.m_match = AttributeMatch::DashPrefix; break;
                    case U'^': attribute.m_match = AttributeMatch::Prefix; break;
                    case U'$': attribute.m_match = AttributeMatch::Suffix; break;
                    default: attribute.m_match = AttributeMatch::Substring; break;
                }
            }
        }

        if(attribute.m_match != AttributeMatch::Exists)
        {
            SkipWhitespace();
            //Spec allows ident, string or numeric values (e.g. [colspan=2]).
            if(AtEnd() || (Kind() != static_cast<uint32_t>(cssToken::ident)
                && Kind() != static_cast<uint32_t>(cssToken::string)
                && Kind() != static_cast<uint32_t>(cssToken::number)
                && Kind() != static_cast<uint32_t>(cssToken::dimension)
                && Kind() != static_cast<uint32_t>(cssToken::percentage)))
            {
                Fail("expected an attribute value");
            }
            attribute.m_value = Text(m_pos);
            ++m_pos;

            SkipWhitespace();
            if(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::ident))
            {
                std::u32string flag = ToLower(Text(m_pos));
                if(flag == U"i")
                {
                    attribute.m_caseSensitive = false;
                    ++m_pos;
                }
                else if(flag == U"s")
                {
                    attribute.m_caseSensitive = true;
                    ++m_pos;
                }
            }
        }

        SkipWhitespace();
        if(AtEnd() || Kind() != static_cast<uint32_t>(cssToken::bracket_close))
        {
            Fail("expected ']'");
        }
        ++m_pos;

        SimpleSelector simple(SimpleSelectorKind::Attribute);
        simple.m_attribute = std::move(attribute);
        return simple;
    }

    SimpleSelector SelectorParser::ParsePseudo()
    {
        ++m_pos; //':'
        if(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::colon))
        {
            ++m_pos;
            if(AtEnd() || Kind() != static_cast<uint32_t>(cssToken::ident))
            {
                Fail("expected an ident after '::'");
            }
            //D136: pseudo-elements parse into the AST but the DOM matcher
            //never matches them.
            SimpleSelector simple(SimpleSelectorKind::PseudoElement);
            simple.m_name = Text(m_pos);
            ++m_pos;
            return simple;
        }

        if(AtEnd())
        {
            Fail("expected a pseudo-class name");
        }

        if(Kind() == static_cast<uint32_t>(cssToken::ident))
        {
            std::u32string name = Text(m_pos);
            std::u32string lower = ToLower(name);
            ++m_pos;
            if(IsNamedPseudoClass(lower))
            {
                SimpleSelector simple(SimpleSelectorKind::PseudoClass);
                simple.m_name = std::move(name);
                return simple;
            }
            Fail("unknown pseudo-class");
        }

        if(Kind() == static_cast<uint32_t>(cssToken::function))
        {
            std::u32string name = Text(m_pos);
            name.pop_back(); //the function token span includes the '('
            std::u32string lower = ToLower(name);
            ++m_pos;

            SimpleSelector simple(SimpleSelectorKind::PseudoClass);
            simple.m_name = std::move(name);

            if(lower == U"nth-child" || lower == U"nth-last-child"
                || lower == U"nth-of-type" || lower == U"nth-last-of-type")
            {
                simple.m_nth = ParseNth();
                SkipWhitespace();
                //D144: optional "of <S>" tail on the nth pseudos.
                if(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::ident)
                    && ToLower(Text(m_pos)) == U"of")
                {
                    ++m_pos;
                    SkipWhitespace();
                    SelectorList of;
                    of.m_selectors.push_back(ParseComplexSelector());
                    simple.m_arguments.push_back(std::move(of));
                    SkipWhitespace();
                }
                if(AtEnd() || Kind() != static_cast<uint32_t>(cssToken::paren_close))
                {
                    Fail("expected ')' after An+B argument");
                }
                ++m_pos;
            }
            else if(lower == U"not")
            {
                SelectorList argument;
                argument.m_selectors.push_back(ParseComplexSelector());
                SkipWhitespace();
                if(AtEnd() || Kind() != static_cast<uint32_t>(cssToken::paren_close))
                {
                    Fail("expected ')' after :not argument");
                }
                ++m_pos;
                simple.m_arguments.push_back(std::move(argument));
            }
            else if(lower == U"is" || lower == U"where" || lower == U"matches")
            {
                //D144: :where/:matches share the :is argument mechanism;
                //specificity is not modeled, so the distinction is only the
                //stored name.
                SelectorList argument = ParseSelectorList();
                SkipWhitespace();
                if(AtEnd() || Kind() != static_cast<uint32_t>(cssToken::paren_close))
                {
                    Fail("expected ')' after :is argument");
                }
                ++m_pos;
                simple.m_arguments.push_back(std::move(argument));
            }
            else if(lower == U"has")
            {
                //D144: relative selector list - leading combinators allowed.
                SelectorList argument = ParseRelativeSelectorList();
                SkipWhitespace();
                if(AtEnd() || Kind() != static_cast<uint32_t>(cssToken::paren_close))
                {
                    Fail("expected ')' after :has argument");
                }
                ++m_pos;
                simple.m_arguments.push_back(std::move(argument));
            }
            else
            {
                Fail("unknown functional pseudo-class");
            }
            return simple;
        }

        Fail("expected a pseudo-class name");
    }

    Nth SelectorParser::ParseNth()
    {
        SkipWhitespace();
        if(AtEnd())
        {
            Fail("expected an An+B argument");
        }

        uint32_t kind = Kind();
        if(kind == static_cast<uint32_t>(cssToken::ident))
        {
            std::u32string lower = ToLower(Text(m_pos));
            if(lower == U"odd")
            {
                ++m_pos;
                return Nth(2, 1);
            }
            if(lower == U"even")
            {
                ++m_pos;
                return Nth(2, 0);
            }
            if(lower == U"n")
            {
                ++m_pos;
                return Nth(1, ParseNthB());
            }
            if(lower == U"-n")
            {
                ++m_pos;
                return Nth(-1, ParseNthB());
            }
            Fail("expected an An+B argument");
        }

        if(IsDelim(U'+') || IsDelim(U'-'))
        {
            int32_t sign = IsDelim(U'+') ? 1 : -1;
            ++m_pos;
            SkipWhitespace();
            if(AtEnd())
            {
                Fail("expected an An+B argument");
            }
            uint32_t after = Kind();
            if(after == static_cast<uint32_t>(cssToken::ident))
            {
                if(ToLower(Text(m_pos)) != U"n")
                {
                    Fail("expected 'n' after the sign");
                }
                ++m_pos;
                return Nth(sign, ParseNthB());
            }
            if(after == static_cast<uint32_t>(cssToken::number))
            {
                int32_t b = sign * ParseSignedInteger(Text(m_pos));
                ++m_pos;
                return Nth(0, b);
            }
            if(after == static_cast<uint32_t>(cssToken::dimension))
            {
                int32_t a = sign * ParseANumber(Text(m_pos));
                ++m_pos;
                return Nth(a, ParseNthB());
            }
            Fail("expected an An+B argument");
        }

        if(kind == static_cast<uint32_t>(cssToken::number))
        {
            int32_t b = ParseSignedInteger(Text(m_pos));
            ++m_pos;
            size_t saved = m_pos;
            SkipWhitespace();
            if(!AtEnd() && (IsDelim(U'+') || IsDelim(U'-')))
            {
                int32_t sign = IsDelim(U'+') ? 1 : -1;
                ++m_pos;
                SkipWhitespace();
                if(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::ident)
                    && ToLower(Text(m_pos)) == U"n")
                {
                    ++m_pos;
                    return Nth(sign, b);
                }
                if(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::dimension))
                {
                    int32_t a = sign * ParseANumber(Text(m_pos));
                    ++m_pos;
                    return Nth(a, b);
                }
            }
            else if(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::dimension))
            {
                //the tokenizer folds the sign into the dimension ("3+4n" is
                //number "3" + dimension "+4n").
                std::u32string text = Text(m_pos);
                if(!text.empty() && (text[0] == U'+' || text[0] == U'-'))
                {
                    int32_t a = ParseANumber(text);
                    ++m_pos;
                    return Nth(a, b);
                }
            }
            m_pos = saved;
            return Nth(0, b);
        }

        if(kind == static_cast<uint32_t>(cssToken::dimension))
        {
            int32_t a = ParseANumber(Text(m_pos));
            ++m_pos;
            return Nth(a, ParseNthB());
        }

        Fail("expected an An+B argument");
    }

    //optional [whitespace] +|- [whitespace] number tail of an n form. The
    //tokenizer folds a sign into the number token when no whitespace
    //separates it ("2n+1" is dimension + number "+1"), so a signed number
    //token also closes the form.
    int32_t SelectorParser::ParseNthB()
    {
        size_t saved = m_pos;
        SkipWhitespace();
        if(!AtEnd())
        {
            if(Kind() == static_cast<uint32_t>(cssToken::number))
            {
                std::u32string text = Text(m_pos);
                if(!text.empty() && (text[0] == U'+' || text[0] == U'-'))
                {
                    ++m_pos;
                    return ParseSignedInteger(text);
                }
            }
            if(IsDelim(U'+') || IsDelim(U'-'))
            {
                int32_t sign = IsDelim(U'+') ? 1 : -1;
                ++m_pos;
                SkipWhitespace();
                if(!AtEnd() && Kind() == static_cast<uint32_t>(cssToken::number))
                {
                    int32_t b = sign * ParseSignedInteger(Text(m_pos));
                    ++m_pos;
                    return b;
                }
            }
        }
        m_pos = saved;
        return 0;
    }

}}}}//qor::data::parser::css
