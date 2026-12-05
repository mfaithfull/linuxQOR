// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/css/cssstyledeclaration.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/css/cssparse.h"
#include "src/components/data/formats/html/css/cssstyledeclaration.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    namespace {

        char32_t asciiLower(char32_t c)
        {
            if(c >= U'A' && c <= U'Z') return c + (U'a' - U'A');
            return c;
        }

        bool asciiEquals(const std::u32string& left, const std::u32string& right)
        {
            if(left.size() != right.size()) return false;
            for(std::size_t i = 0; i < left.size(); ++i)
            {
                if(asciiLower(left[i]) != asciiLower(right[i])) return false;
            }
            return true;
        }

        bool isAsciiSpace(char32_t c)
        {
            return c == U' ' || c == U'\t' || c == U'\n' || c == U'\r' || c == U'\f';
        }

        std::u32string dashedName(const std::u32string& name)
        {
            if(name == U"cssFloat") return U"float";
            std::u32string result;
            for(char32_t c : name)
            {
                if(c >= U'A' && c <= U'Z')
                {
                    if(!result.empty()) result.push_back(U'-');
                    result.push_back(asciiLower(c));
                }
                else
                {
                    result.push_back(c);
                }
            }
            return result;
        }

        void validateName(const std::u32string& name)
        {
            if(name.empty()) throw Serious("html DOM: CSS property name must not be empty");
            for(char32_t c : name)
            {
                if(isAsciiSpace(c) || c == U':' || c == U'!')
                {
                    throw Serious("html DOM: CSS property name must not contain ASCII whitespace, ':' or '!'");
                }
            }
        }

    }

    CSSStyleDeclaration::CSSStyleDeclaration()
        : d_element(nullptr)
    {
    }

    CSSStyleDeclaration::CSSStyleDeclaration(Element* element)
        : d_element(element)
    {
    }

    void CSSStyleDeclaration::sync() const
    {
        if(d_element == nullptr) return;
        const std::u32string text = d_element->getAttribute(U"style").value_or(std::u32string{});
        if(text == d_source) return;
        d_source = text;
        d_declarations = css::parseDeclarationList(text);
    }

    void CSSStyleDeclaration::writeBack() const
    {
        if(d_declarations.empty())
        {
            d_element->removeAttribute(U"style");
            d_source.clear();
        }
        else
        {
            d_source = css::serializeDeclarationList(d_declarations);
            d_element->setAttribute(U"style", d_source);
        }
    }

    std::u32string CSSStyleDeclaration::cssText() const
    {
        if(d_element == nullptr) return std::u32string{};
        sync();
        return css::serializeDeclarationList(d_declarations);
    }

    void CSSStyleDeclaration::cssText(const std::u32string& text)
    {
        if(d_element == nullptr) throw Serious("html DOM: CSSStyleDeclaration has no element");
        d_declarations = css::parseDeclarationList(text);
        writeBack();
    }

    std::u32string CSSStyleDeclaration::getPropertyValue(const std::u32string& name) const
    {
        validateName(name);
        if(d_element == nullptr) return std::u32string{};
        sync();
        const std::u32string dashed = dashedName(name);
        for(const model::css::Declaration& declaration : d_declarations)
        {
            if(asciiEquals(declaration.m_name, dashed)) return declaration.m_value;
        }
        return std::u32string{};
    }

    std::u32string CSSStyleDeclaration::getPropertyPriority(const std::u32string& name) const
    {
        validateName(name);
        if(d_element == nullptr) return std::u32string{};
        sync();
        const std::u32string dashed = dashedName(name);
        for(const model::css::Declaration& declaration : d_declarations)
        {
            if(asciiEquals(declaration.m_name, dashed))
            {
                return declaration.m_important ? std::u32string(U"important") : std::u32string{};
            }
        }
        return std::u32string{};
    }

    void CSSStyleDeclaration::setProperty(const std::u32string& name, const std::u32string& value, const std::u32string& priority)
    {
        validateName(name);
        if(d_element == nullptr) throw Serious("html DOM: CSSStyleDeclaration has no element");
        sync();
        const std::u32string dashed = dashedName(name);
        const bool important = asciiEquals(priority, U"important");
        if(value.empty())
        {
            for(std::size_t i = 0; i < d_declarations.size(); ++i)
            {
                if(asciiEquals(d_declarations[i].m_name, dashed))
                {
                    d_declarations.erase(d_declarations.begin() + static_cast<std::ptrdiff_t>(i));
                    writeBack();
                    break;
                }
            }
            return;
        }
        for(model::css::Declaration& declaration : d_declarations)
        {
            if(asciiEquals(declaration.m_name, dashed))
            {
                declaration.m_value = value;
                declaration.m_important = important;
                writeBack();
                return;
            }
        }
        d_declarations.emplace_back(dashed, value, important);
        writeBack();
    }

    std::u32string CSSStyleDeclaration::removeProperty(const std::u32string& name)
    {
        validateName(name);
        if(d_element == nullptr) throw Serious("html DOM: CSSStyleDeclaration has no element");
        sync();
        const std::u32string dashed = dashedName(name);
        for(std::size_t i = 0; i < d_declarations.size(); ++i)
        {
            if(asciiEquals(d_declarations[i].m_name, dashed))
            {
                const std::u32string old = d_declarations[i].m_value;
                d_declarations.erase(d_declarations.begin() + static_cast<std::ptrdiff_t>(i));
                writeBack();
                return old;
            }
        }
        return std::u32string{};
    }

    std::size_t CSSStyleDeclaration::length() const
    {
        if(d_element == nullptr) return 0;
        sync();
        return d_declarations.size();
    }

    std::u32string CSSStyleDeclaration::item(std::size_t index) const
    {
        if(d_element == nullptr) return std::u32string{};
        sync();
        if(index >= d_declarations.size()) return std::u32string{};
        return d_declarations[index].m_name;
    }

}}} //qor::data::html
