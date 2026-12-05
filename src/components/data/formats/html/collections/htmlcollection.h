// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/collections/htmlcollection.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_HTMLCOLLECTION
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_HTMLCOLLECTION

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class Document;
    class Element;

    enum class HTMLCollectionKind
    {
        All,
        ByTag,
        ByClass
    };

    class qor_pp_module_interface(QOR_HTML) HTMLCollection
    {
    public:
        HTMLCollection();
        HTMLCollection(Document* owner, Node* root, HTMLCollectionKind kind, const std::u32string& name);

        std::size_t length() const;
        Element* item(std::size_t index) const;
        Element* operator[] (std::size_t index) const;

    private:
        bool matches(const Element* element) const;
        std::size_t countIn(Node* container) const;
        Element* findNth(Node* container, std::size_t& remaining) const;

        Document* d_owner;
        Node* d_root;
        HTMLCollectionKind d_kind;
        std::u32string d_name;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_COLLECTIONS_HTMLCOLLECTION
