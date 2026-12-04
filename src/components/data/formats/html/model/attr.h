// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/model/attr.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ATTR
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ATTR

#include "src/configuration/configuration.h"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class Element;

    class qor_pp_module_interface(QOR_HTML) Attr : public Node
    {
    public:
        Attr(Element* element, std::size_t index);

        Attr(const Attr& other);
        Attr(Attr&& other) noexcept;
        Attr& operator = (const Attr& other);
        Attr& operator = (Attr&& other) noexcept;

        NodeType nodeType() const override;
        std::u32string nodeName() const override;
        std::optional<std::u32string> nodeValue() const override;
        void nodeValue(const std::u32string& value) override;

        std::u32string name() const;
        std::u32string value() const;
        void value(const std::u32string& value);
        bool specified() const;
        Element* ownerElement() const;

    protected:
        std::vector<sgml::Node>* childStorage() override;
        const std::vector<sgml::Node>* childStorage() const override;

    private:
        sgml::DocumentAttribute* attribute() const;

        Element* d_element;
        std::size_t d_index;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_MODEL_ATTR
