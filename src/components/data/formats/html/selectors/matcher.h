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

    //D144: selector matching; see the doc for the accepted pseudo-class set.

    qor_pp_module_interface(QOR_HTML) bool matches(const Element& element, const model::css::ComplexSelector& selector);
    qor_pp_module_interface(QOR_HTML) bool matches(const Element& element, const model::css::SelectorList& selectors);

    namespace detail {

        //descendants of root in document order matching any selector in the
        //list; the root itself is never included.

        qor_pp_module_interface(QOR_HTML) void collectMatches(const Node& root, const model::css::SelectorList& selectors, std::vector<Node*>& found);

    }

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_SELECTORS_MATCHER
