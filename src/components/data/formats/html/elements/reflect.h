// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/reflect.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_REFLECT
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_REFLECT

#include "src/configuration/configuration.h"

#include <initializer_list>
#include <optional>
#include <sstream>
#include <string>

#include "src/components/data/formats/html/model/document.h"
#include "src/components/data/formats/html/model/element.h"
#include "src/components/data/formats/html/model/node.h"
#include "src/components/data/formats/html/model/text.h"

namespace qor { namespace data { namespace html {

    namespace detail {

        inline std::u32string ascii(const char* text)
        {
            std::u32string result;
            for(const char* p = text; *p != '\0'; ++p) result.push_back(static_cast<char32_t>(static_cast<unsigned char>(*p)));
            return result;
        }

        inline std::u32string lowerAscii(const std::u32string& text)
        {
            std::u32string result = text;
            for(char32_t& c : result)
            {
                if(c >= U'A' && c <= U'Z') c += 32;
            }
            return result;
        }

        inline std::u32string reflectString(const Element& element, const char* name)
        {
            return element.getAttribute(ascii(name)).value_or(std::u32string{});
        }

        inline void setReflectString(Element& element, const char* name, const std::u32string& value)
        {
            element.setAttribute(ascii(name), value);
        }

        inline bool reflectBool(const Element& element, const char* name)
        {
            return element.hasAttribute(ascii(name));
        }

        inline void setReflectBool(Element& element, const char* name, bool value)
        {
            if(value) element.setAttribute(ascii(name), std::u32string{});
            else element.removeAttribute(ascii(name));
        }

        inline long long reflectInt(const Element& element, const char* name, long long fallback)
        {
            const auto value = element.getAttribute(ascii(name));
            if(!value.has_value()) return fallback;
            const std::u32string& text = *value;
            std::size_t pos = 0;
            while(pos < text.size() && (text[pos] == U' ' || text[pos] == U'\t' || text[pos] == U'\n' || text[pos] == U'\r' || text[pos] == U'\f')) ++pos;
            bool negative = false;
            if(pos < text.size() && (text[pos] == U'+' || text[pos] == U'-'))
            {
                negative = text[pos] == U'-';
                ++pos;
            }
            unsigned long long magnitude = 0;
            bool any = false;
            while(pos < text.size() && text[pos] >= U'0' && text[pos] <= U'9')
            {
                magnitude = magnitude * 10ull + static_cast<unsigned long long>(text[pos] - U'0');
                any = true;
                ++pos;
            }
            if(!any) return fallback;
            return negative ? -static_cast<long long>(magnitude) : static_cast<long long>(magnitude);
        }

        inline void setReflectInt(Element& element, const char* name, long long value)
        {
            std::u32string text;
            unsigned long long magnitude;
            if(value < 0)
            {
                text.push_back(U'-');
                magnitude = 0ull - static_cast<unsigned long long>(value);
            }
            else
            {
                magnitude = static_cast<unsigned long long>(value);
            }
            std::u32string digits;
            do
            {
                digits.push_back(static_cast<char32_t>(U'0' + (magnitude % 10ull)));
                magnitude /= 10ull;
            } while(magnitude != 0ull);
            text.append(digits.rbegin(), digits.rend());
            element.setAttribute(ascii(name), text);
        }

        inline double reflectDouble(const Element& element, const char* name, double fallback)
        {
            const auto value = element.getAttribute(ascii(name));
            if(!value.has_value()) return fallback;
            std::string narrow;
            for(const char32_t c : *value)
            {
                if(c > static_cast<char32_t>(127)) return fallback;
                narrow.push_back(static_cast<char>(c));
            }
            try
            {
                return std::stod(narrow);
            }
            catch(...)
            {
                return fallback;
            }
        }

        inline void setReflectDouble(Element& element, const char* name, double value)
        {
            std::ostringstream stream;
            stream << value;
            element.setAttribute(ascii(name), ascii(stream.str().c_str()));
        }

        inline std::u32string reflectEnum(const Element& element, const char* name,
            std::initializer_list<const char*> allowed, const char* fallback)
        {
            const auto value = element.getAttribute(ascii(name));
            if(value.has_value())
            {
                const std::u32string lowered = lowerAscii(*value);
                for(const char* candidate : allowed)
                {
                    if(lowered == ascii(candidate)) return lowered;
                }
            }
            return ascii(fallback);
        }

        inline std::u32string textOf(const Element& element)
        {
            std::u32string result;
            for(Node* child : element.childNodesSnapshot())
            {
                if(child->nodeType() == NodeType::Text)
                {
                    const auto value = child->nodeValue();
                    if(value.has_value()) result += *value;
                }
            }
            return result;
        }

        inline void setText(Element& element, const std::u32string& text)
        {
            Document* owner = element.ownerDocument();
            for(Node* child : element.childNodesSnapshot()) element.removeChild(child);
            if(owner != nullptr) element.appendChild(owner->createTextNode(text));
        }

    } //detail

}}} //qor::data::html

#define QOR_HTML_REFLECT_STRING(Name, Attr) \
    std::u32string Name() const { return detail::reflectString(*this, Attr); } \
    void Name(const std::u32string& value) { detail::setReflectString(*this, Attr, value); }

#define QOR_HTML_REFLECT_BOOL(Name, Attr) \
    bool Name() const { return detail::reflectBool(*this, Attr); } \
    void Name(bool value) { detail::setReflectBool(*this, Attr, value); }

#define QOR_HTML_REFLECT_INT(Name, Attr, Default) \
    long long Name() const { return detail::reflectInt(*this, Attr, Default); } \
    void Name(long long value) { detail::setReflectInt(*this, Attr, value); }

#define QOR_HTML_REFLECT_DOUBLE(Name, Attr, Default) \
    double Name() const { return detail::reflectDouble(*this, Attr, Default); } \
    void Name(double value) { detail::setReflectDouble(*this, Attr, value); }

#define QOR_HTML_REFLECT_ENUM(Name, Attr, Default, ...) \
    std::u32string Name() const { return detail::reflectEnum(*this, Attr, { __VA_ARGS__ }, Default); } \
    void Name(const std::u32string& value) { detail::setReflectString(*this, Attr, value); }

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_REFLECT
