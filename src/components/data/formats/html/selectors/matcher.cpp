// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/selectors/matcher.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include <vector>

#include "src/components/data/formats/css/model/selector.h"
#include "src/components/data/formats/html/model/element.h"
#include "src/components/data/formats/html/model/node.h"
#include "src/components/data/formats/html/selectors/matcher.h"

namespace qor { namespace data { namespace html {

    namespace {

        using namespace qor::data::model::css;

        char32_t asciiLower(char32_t c)
        {
            if(c >= U'A' && c <= U'Z') return c + (U'a' - U'A');
            return c;
        }

        std::u32string lowerAscii(const std::u32string& text)
        {
            std::u32string result = text;
            for(char32_t& c : result) c = asciiLower(c);
            return result;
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

        bool startsWith(const std::u32string& text, const std::u32string& prefix)
        {
            return text.size() >= prefix.size() && text.compare(0, prefix.size(), prefix) == 0;
        }

        bool endsWith(const std::u32string& text, const std::u32string& suffix)
        {
            return text.size() >= suffix.size() && text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
        }

        bool contains(const std::u32string& text, const std::u32string& needle)
        {
            return text.find(needle) != std::u32string::npos;
        }

        bool compareText(const std::u32string& left, const std::u32string& right, bool caseSensitive)
        {
            return caseSensitive ? left == right : asciiEquals(left, right);
        }

        bool isAsciiSpace(char32_t c)
        {
            return c == U' ' || c == U'\t' || c == U'\n' || c == U'\r' || c == U'\f';
        }

        bool hasToken(const std::u32string& text, const std::u32string& token, bool caseSensitive)
        {
            std::size_t pos = 0;
            while(pos < text.size())
            {
                while(pos < text.size() && isAsciiSpace(text[pos])) ++pos;
                const std::size_t start = pos;
                while(pos < text.size() && !isAsciiSpace(text[pos])) ++pos;
                if(pos > start && compareText(text.substr(start, pos - start), token, caseSensitive)) return true;
            }
            return false;
        }

        Element* previousElementSibling(const Element& element)
        {
            for(Node* sibling = element.previousSibling(); sibling != nullptr; sibling = sibling->previousSibling())
            {
                if(sibling->nodeType() == NodeType::Element) return static_cast<Element*>(sibling);
            }
            return nullptr;
        }

        Element* nextElementSibling(const Element& element)
        {
            for(Node* sibling = element.nextSibling(); sibling != nullptr; sibling = sibling->nextSibling())
            {
                if(sibling->nodeType() == NodeType::Element) return static_cast<Element*>(sibling);
            }
            return nullptr;
        }

        Element* previousElementSiblingOfType(const Element& element)
        {
            for(Node* sibling = element.previousSibling(); sibling != nullptr; sibling = sibling->previousSibling())
            {
                if(sibling->nodeType() == NodeType::Element &&
                    asciiEquals(static_cast<Element*>(sibling)->nodeName(), element.nodeName())) return static_cast<Element*>(sibling);
            }
            return nullptr;
        }

        Element* nextElementSiblingOfType(const Element& element)
        {
            for(Node* sibling = element.nextSibling(); sibling != nullptr; sibling = sibling->nextSibling())
            {
                if(sibling->nodeType() == NodeType::Element &&
                    asciiEquals(static_cast<Element*>(sibling)->nodeName(), element.nodeName())) return static_cast<Element*>(sibling);
            }
            return nullptr;
        }

        std::size_t countElementSiblings(const Element& element, bool ofType, bool backwards)
        {
            std::size_t count = 0;
            for(Node* sibling = backwards ? element.previousSibling() : element.nextSibling();
                sibling != nullptr;
                sibling = backwards ? sibling->previousSibling() : sibling->nextSibling())
            {
                if(sibling->nodeType() != NodeType::Element) continue;
                if(ofType && !asciiEquals(static_cast<Element*>(sibling)->nodeName(), element.nodeName())) continue;
                ++count;
            }
            return count;
        }

        bool nthMatches(std::size_t index, const Nth& nth)
        {
            const int32_t position = static_cast<int32_t>(index);
            if(nth.m_a == 0) return position == nth.m_b;
            const int32_t diff = position - nth.m_b;
            if(nth.m_a > 0) return diff >= 0 && diff % nth.m_a == 0;
            return diff <= 0 && diff % nth.m_a == 0;
        }

        bool matchAttribute(const Element& element, const AttributeSelector& selector)
        {
            const auto attribute = element.getAttribute(selector.m_name);
            if(!attribute.has_value()) return selector.m_match == AttributeMatch::Exists;
            const std::u32string& value = *attribute;
            const bool caseSensitive = selector.m_caseSensitive;
            switch(selector.m_match)
            {
            case AttributeMatch::Exists:
                return true;
            case AttributeMatch::Equals:
                return compareText(value, selector.m_value, caseSensitive);
            case AttributeMatch::Includes:
                return hasToken(value, selector.m_value, caseSensitive);
            case AttributeMatch::DashPrefix:
                if(compareText(value, selector.m_value, caseSensitive)) return true;
                if(selector.m_value.empty()) return false;
                if(value.size() <= selector.m_value.size()) return false;
                if(!startsWith(value, selector.m_value)) return false;
                return value[selector.m_value.size()] == U'-';
            case AttributeMatch::Prefix:
                if(selector.m_value.empty()) return false;
                return caseSensitive ? startsWith(value, selector.m_value) : startsWith(lowerAscii(value), lowerAscii(selector.m_value));
            case AttributeMatch::Suffix:
                if(selector.m_value.empty()) return false;
                return caseSensitive ? endsWith(value, selector.m_value) : endsWith(lowerAscii(value), lowerAscii(selector.m_value));
            case AttributeMatch::Substring:
                if(selector.m_value.empty()) return false;
                return caseSensitive ? contains(value, selector.m_value) : contains(lowerAscii(value), lowerAscii(selector.m_value));
            }
            return false;
        }

        bool matchPseudoClass(const Element& element, const SimpleSelector& simple)
        {
            const std::u32string name = lowerAscii(simple.m_name);
            if(name == U"root") return element.parentElement() == nullptr;
            if(name == U"empty") return element.childNodes().length() == 0;
            if(name == U"first-child") return previousElementSibling(element) == nullptr;
            if(name == U"last-child") return nextElementSibling(element) == nullptr;
            if(name == U"only-child") return previousElementSibling(element) == nullptr && nextElementSibling(element) == nullptr;
            if(name == U"first-of-type") return previousElementSiblingOfType(element) == nullptr;
            if(name == U"last-of-type") return nextElementSiblingOfType(element) == nullptr;
            if(name == U"only-of-type") return previousElementSiblingOfType(element) == nullptr && nextElementSiblingOfType(element) == nullptr;
            if(name == U"nth-child") return nthMatches(countElementSiblings(element, false, true) + 1, simple.m_nth);
            if(name == U"nth-last-child") return nthMatches(countElementSiblings(element, false, false) + 1, simple.m_nth);
            if(name == U"nth-of-type") return nthMatches(countElementSiblings(element, true, true) + 1, simple.m_nth);
            if(name == U"nth-last-of-type") return nthMatches(countElementSiblings(element, true, false) + 1, simple.m_nth);
            if(name == U"not")
            {
                for(const SelectorList& argument : simple.m_arguments)
                {
                    if(matches(element, argument)) return false;
                }
                return true;
            }
            if(name == U"is")
            {
                for(const SelectorList& argument : simple.m_arguments)
                {
                    if(matches(element, argument)) return true;
                }
                return false;
            }
            return false;
        }

        bool matchSimple(const Element& element, const SimpleSelector& simple)
        {
            switch(simple.m_kind)
            {
            case SimpleSelectorKind::Universal:
                return true;
            case SimpleSelectorKind::Type:
                return asciiEquals(element.nodeName(), simple.m_name);
            case SimpleSelectorKind::Id:
            {
                const auto id = element.getAttribute(U"id");
                return id.has_value() && id.value() == simple.m_name;
            }
            case SimpleSelectorKind::Class:
            {
                const auto classes = element.getAttribute(U"class");
                if(!classes.has_value()) return false;
                return hasToken(*classes, simple.m_name, true);
            }
            case SimpleSelectorKind::Attribute:
                return matchAttribute(element, simple.m_attribute);
            case SimpleSelectorKind::PseudoClass:
                return matchPseudoClass(element, simple);
            case SimpleSelectorKind::PseudoElement:
                return false;
            }
            return false;
        }

        bool matchCompound(const Element& element, const CompoundSelector& compound)
        {
            for(const SimpleSelector& simple : compound.m_simple)
            {
                if(!matchSimple(element, simple)) return false;
            }
            return true;
        }

        bool matchComplexAt(const Element& element, const ComplexSelector& selector, std::size_t index)
        {
            if(!matchCompound(element, selector.m_compounds[index])) return false;
            if(index == 0) return true;
            switch(selector.m_combinators[index - 1])
            {
            case SelectorCombinator::Descendant:
                for(Node* ancestor = element.parentNode(); ancestor != nullptr; ancestor = ancestor->parentNode())
                {
                    if(ancestor->nodeType() == NodeType::Element &&
                        matchComplexAt(static_cast<Element&>(*ancestor), selector, index - 1)) return true;
                }
                return false;
            case SelectorCombinator::Child:
            {
                Element* parent = element.parentElement();
                return parent != nullptr && matchComplexAt(*parent, selector, index - 1);
            }
            case SelectorCombinator::NextSibling:
            {
                Element* sibling = previousElementSibling(element);
                return sibling != nullptr && matchComplexAt(*sibling, selector, index - 1);
            }
            case SelectorCombinator::SubsequentSibling:
                for(Element* sibling = previousElementSibling(element); sibling != nullptr; sibling = previousElementSibling(*sibling))
                {
                    if(matchComplexAt(*sibling, selector, index - 1)) return true;
                }
                return false;
            }
            return false;
        }

    }

    bool matches(const Element& element, const ComplexSelector& selector)
    {
        if(selector.m_compounds.empty()) return false;
        return matchComplexAt(element, selector, selector.m_compounds.size() - 1);
    }

    bool matches(const Element& element, const SelectorList& selectors)
    {
        for(const ComplexSelector& selector : selectors.m_selectors)
        {
            if(matches(element, selector)) return true;
        }
        return false;
    }

    namespace detail {

        void collectMatches(const Node& root, const SelectorList& selectors, std::vector<Node*>& found)
        {
            for(Node* child : root.childNodesSnapshot())
            {
                if(child->nodeType() != NodeType::Element) continue;
                Element* element = static_cast<Element*>(child);
                if(matches(*element, selectors)) found.push_back(element);
                collectMatches(*element, selectors, found);
            }
        }

    }

}}} //qor::data::html
