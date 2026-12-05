// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/css/cssstyledeclaration.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_CSS_CSSSTYLEDECLARATION
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_CSS_CSSSTYLEDECLARATION

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>
#include <vector>

#include "src/components/data/formats/css/model/declaration.h"

namespace qor { namespace data { namespace html {

    class Element;

    class qor_pp_module_interface(QOR_HTML) CSSStyleDeclaration
    {
    public:
        CSSStyleDeclaration();
        explicit CSSStyleDeclaration(Element* element);

        std::u32string cssText() const;
        void cssText(const std::u32string& text);

        std::u32string getPropertyValue(const std::u32string& name) const;
        std::u32string getPropertyPriority(const std::u32string& name) const;
        void setProperty(const std::u32string& name, const std::u32string& value, const std::u32string& priority = std::u32string{});
        std::u32string removeProperty(const std::u32string& name);
        std::size_t length() const;
        std::u32string item(std::size_t index) const;

    private:
        void sync() const;
        void writeBack() const;

        Element* d_element;
        mutable std::vector<model::css::Declaration> d_declarations;
        mutable std::u32string d_source;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_CSS_CSSSTYLEDECLARATION
