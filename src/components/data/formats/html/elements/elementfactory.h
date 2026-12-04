// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/elements/elementfactory.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_ELEMENTFACTORY
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_ELEMENTFACTORY

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <unordered_map>

#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    class Document;
    class Node;

    class ElementFactory
    {
    public:
        static std::unique_ptr<Element> create(
            const std::shared_ptr<sgml::Element>& element,
            Document* owner,
            Node* parent);

    private:
        ElementFactory() = delete;

        using Creator = std::unique_ptr<Element> (*)(Document*, const std::shared_ptr<sgml::Element>&, Node*);

        template<typename T>
        static std::unique_ptr<Element> makeWrapper(
            Document* owner,
            const std::shared_ptr<sgml::Element>& element,
            Node* parent);

        static const std::unordered_map<std::string, Creator>& table();
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_ELEMENTS_ELEMENTFACTORY
