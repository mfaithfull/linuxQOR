// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/selectors/matcher.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <initializer_list>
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

        bool matchComplexAt(const Element& element, const ComplexSelector& selector, std::size_t index, const Element* subject);

        bool matchDescendants(const Element& root, const ComplexSelector& selector, std::size_t index, const Element& subject)
        {
            for(Node* child : root.childNodesSnapshot())
            {
                if(child->nodeType() != NodeType::Element) continue;
                Element* element = static_cast<Element*>(child);
                if(matchComplexAt(*element, selector, index, &subject)) return true;
                if(matchDescendants(*element, selector, index, subject)) return true;
            }
            return false;
        }

        bool matchHas(const Element& element, const SimpleSelector& simple)
        {
            for(const SelectorList& argument : simple.m_arguments)
            {
                for(const ComplexSelector& selector : argument.m_selectors)
                {
                    if(selector.m_compounds.empty()) continue;
                    const std::size_t last = selector.m_compounds.size() - 1;
                    if(selector.m_hasLeading && (selector.m_leading == SelectorCombinator::NextSibling
                        || selector.m_leading == SelectorCombinator::SubsequentSibling))
                    {
                        //candidate space: subsequent siblings and their descendants.
                        for(Element* sibling = nextElementSibling(element); sibling != nullptr; sibling = nextElementSibling(*sibling))
                        {
                            if(matchComplexAt(*sibling, selector, last, &element)) return true;
                            if(matchDescendants(*sibling, selector, last, element)) return true;
                        }
                    }
                    else
                    {
                        if(matchDescendants(element, selector, last, element)) return true;
                    }
                }
            }
            return false;
        }

        std::size_t countElementSiblingsMatching(const Element& element, const SelectorList& selectors, bool backwards)
        {
            std::size_t count = 0;
            for(Node* sibling = backwards ? element.previousSibling() : element.nextSibling();
                sibling != nullptr;
                sibling = backwards ? sibling->previousSibling() : sibling->nextSibling())
            {
                if(sibling->nodeType() != NodeType::Element) continue;
                if(matches(*static_cast<Element*>(sibling), selectors)) ++count;
            }
            return count;
        }

        bool hasAttribute(const Element& element, const char32_t* name)
        {
            return element.getAttribute(name).has_value();
        }

        bool nodeNameIs(const Element& element, std::initializer_list<const char32_t*> names)
        {
            const std::u32string node = lowerAscii(element.nodeName());
            for(const char32_t* name : names)
            {
                if(node == std::u32string(name)) return true;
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
            if(name == U"nth-child" || name == U"nth-last-child"
                || name == U"nth-of-type" || name == U"nth-last-of-type")
            {
                const bool last = name == U"nth-last-child" || name == U"nth-last-of-type";
                const bool ofType = name == U"nth-of-type" || name == U"nth-last-of-type";
                if(!simple.m_arguments.empty())
                {
                    //D144: :nth-*(an+b of S) indexes among the siblings
                    //matching S; an element outside S never matches.
                    const SelectorList& of = simple.m_arguments[0];
                    if(!matches(element, of)) return false;
                    return nthMatches(countElementSiblingsMatching(element, of, !last) + 1, simple.m_nth);
                }
                return nthMatches(countElementSiblings(element, ofType, !last) + 1, simple.m_nth);
            }
            if(name == U"not")
            {
                for(const SelectorList& argument : simple.m_arguments)
                {
                    if(matches(element, argument)) return false;
                }
                return true;
            }
            if(name == U"is" || name == U"where" || name == U"matches")
            {
                //D144: :where/:matches match like :is; specificity is not
                //modeled, so the distinction is unobservable here.
                for(const SelectorList& argument : simple.m_arguments)
                {
                    if(matches(element, argument)) return true;
                }
                return false;
            }
            if(name == U"has")
            {
                return matchHas(element, simple);
            }
            if(name == U"any-link" || name == U"link")
            {
                return nodeNameIs(element, {U"a", U"area", U"link"}) && hasAttribute(element, U"href");
            }
            if(name == U"checked")
            {
                if(nodeNameIs(element, {U"option"})) return hasAttribute(element, U"selected");
                if(nodeNameIs(element, {U"input"})) return hasAttribute(element, U"checked");
                return false;
            }
            if(name == U"default")
            {
                if(nodeNameIs(element, {U"option"})) return hasAttribute(element, U"selected");
                if(nodeNameIs(element, {U"input"}))
                {
                    const auto type = element.getAttribute(U"type");
                    if(!type.has_value()) return false;
                    const std::u32string t = lowerAscii(*type);
                    return (t == U"checkbox" || t == U"radio") && hasAttribute(element, U"checked");
                }
                return false;
            }
            if(name == U"disabled")
            {
                return nodeNameIs(element, {U"button", U"input", U"select", U"textarea", U"optgroup", U"option", U"fieldset"})
                    && hasAttribute(element, U"disabled");
            }
            if(name == U"enabled")
            {
                return nodeNameIs(element, {U"button", U"input", U"select", U"textarea", U"optgroup", U"option", U"fieldset"})
                    && !hasAttribute(element, U"disabled");
            }
            if(name == U"required")
            {
                return nodeNameIs(element, {U"input", U"select", U"textarea"}) && hasAttribute(element, U"required");
            }
            if(name == U"optional")
            {
                return nodeNameIs(element, {U"input", U"select", U"textarea"}) && !hasAttribute(element, U"required");
            }
            if(name == U"read-only")
            {
                return nodeNameIs(element, {U"input", U"textarea"}) && hasAttribute(element, U"readonly");
            }
            if(name == U"read-write")
            {
                return nodeNameIs(element, {U"input", U"textarea"}) && !hasAttribute(element, U"readonly");
            }
            //D144: the remaining accepted named pseudo-classes (:visited,
            //:focus, :focus-visible, :focus-within, :hover, :active,
            //:target, :valid, :invalid, :in-range, :out-of-range,
            //:placeholder-shown, :current, :past, :future) have no state in
            //this model and never match.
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

        //subject != nullptr marks a relative selector match (:has): compound 0
        //must stand in the leading-combinator relation to subject instead of
        //matching unconditionally.
        bool matchComplexAt(const Element& element, const ComplexSelector& selector, std::size_t index, const Element* subject)
        {
            if(!matchCompound(element, selector.m_compounds[index])) return false;
            if(index == 0)
            {
                if(subject == nullptr) return true;
                if(!selector.m_hasLeading || selector.m_leading == SelectorCombinator::Descendant)
                {
                    for(Node* ancestor = element.parentNode(); ancestor != nullptr; ancestor = ancestor->parentNode())
                    {
                        if(ancestor == subject) return true;
                    }
                    return false;
                }
                switch(selector.m_leading)
                {
                case SelectorCombinator::Child:
                    return element.parentElement() == subject;
                case SelectorCombinator::NextSibling:
                    return previousElementSibling(element) == subject;
                case SelectorCombinator::SubsequentSibling:
                    for(Element* sibling = previousElementSibling(element); sibling != nullptr; sibling = previousElementSibling(*sibling))
                    {
                        if(sibling == subject) return true;
                    }
                    return false;
                default:
                    return false;
                }
            }
            switch(selector.m_combinators[index - 1])
            {
            case SelectorCombinator::Descendant:
                for(Node* ancestor = element.parentNode(); ancestor != nullptr; ancestor = ancestor->parentNode())
                {
                    if(ancestor->nodeType() == NodeType::Element &&
                        matchComplexAt(static_cast<Element&>(*ancestor), selector, index - 1, subject)) return true;
                }
                return false;
            case SelectorCombinator::Child:
            {
                Element* parent = element.parentElement();
                return parent != nullptr && matchComplexAt(*parent, selector, index - 1, subject);
            }
            case SelectorCombinator::NextSibling:
            {
                Element* sibling = previousElementSibling(element);
                return sibling != nullptr && matchComplexAt(*sibling, selector, index - 1, subject);
            }
            case SelectorCombinator::SubsequentSibling:
                for(Element* sibling = previousElementSibling(element); sibling != nullptr; sibling = previousElementSibling(*sibling))
                {
                    if(matchComplexAt(*sibling, selector, index - 1, subject)) return true;
                }
                return false;
            }
            return false;
        }

    }

    bool matches(const Element& element, const ComplexSelector& selector)
    {
        if(selector.m_compounds.empty()) return false;
        return matchComplexAt(element, selector, selector.m_compounds.size() - 1, nullptr);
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
