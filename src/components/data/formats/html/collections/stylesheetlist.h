// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/stylesheetlist.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_STYLESHEETLIST
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_STYLESHEETLIST

#include "src/configuration/configuration.h"

#include <cstddef>

namespace qor { namespace data { namespace html {

    class CSSStyleSheet;
    class Document;
    class Element;
    class Node;

    //D145: live (D135) collection over the <style> elements in document order
    //(the HTMLCollection traversal precedent), each mapped to the Document's
    //per-element cached CSSStyleSheet wrapper (identity-cache precedent).
    //<link> sheets are out of scope (no fetching).
    class qor_pp_module_interface(QOR_HTML) StyleSheetList
    {
    public:
        StyleSheetList();
        explicit StyleSheetList(Document* owner);

        std::size_t length() const;
        CSSStyleSheet* item(std::size_t index) const;
        CSSStyleSheet* operator[] (std::size_t index) const;

    private:
        bool isStyleElement(const Element* element) const;
        std::size_t countIn(Node* container) const;
        CSSStyleSheet* findNth(Node* container, std::size_t& remaining) const;

        Document* d_owner;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_STYLESHEETLIST
