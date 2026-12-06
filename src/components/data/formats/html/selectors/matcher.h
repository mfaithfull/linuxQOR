// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/selectors/matcher.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_SELECTORS_MATCHER
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_SELECTORS_MATCHER

#include "src/configuration/configuration.h"

#include <vector>

#include "src/components/data/formats/css/model/selector.h"

namespace qor { namespace data { namespace html {

    class Element;
    class Node;

    //D144: matches the D136 subset plus :where/:matches (like :is), :has
    //(relative selector lists), :nth-*(an+b of S), and the state-backed
    //named pseudo-classes (:checked/:default via the checked/selected
    //attributes on input/option, :disabled/:enabled/:required/:optional/
    //:read-only/:read-write via the disabled/readonly/required attributes
    //and control element kinds, :any-link/:link via href on a/area/link).
    //Pseudo-classes with no state in this model (:visited, :focus*, :hover,
    //:active, :target, :valid/:invalid/:in-range/:out-of-range,
    //:placeholder-shown, :current/:past/:future) parse but never match.

    qor_pp_module_interface(QOR_HTML) bool matches(const Element& element, const model::css::ComplexSelector& selector);
    qor_pp_module_interface(QOR_HTML) bool matches(const Element& element, const model::css::SelectorList& selectors);

    namespace detail {

        //descendants of root in document order matching any selector in the
        //list; the root itself is never included.

        qor_pp_module_interface(QOR_HTML) void collectMatches(const Node& root, const model::css::SelectorList& selectors, std::vector<Node*>& found);

    }

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_SELECTORS_MATCHER
