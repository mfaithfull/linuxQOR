// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/css/cssstylesheet.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_CSS_CSSSTYLESHEET
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_CSS_CSSSTYLESHEET

#include "src/configuration/configuration.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "src/components/data/formats/css/model/rulemodel.h"
#include "src/components/data/formats/css/model/stylesheet.h"

namespace qor { namespace data { namespace html {

    class Element;

    //D145: live (D135) handle over a <style> element's rules. The cached
    //Stylesheet re-parses when the element's text changes (the
    //CSSStyleDeclaration invalidation precedent); insertRule/deleteRule mutate
    //the model and write back through serializeStylesheet into the element
    //text. <link> sheets are out of scope (no fetching).
    class qor_pp_module_interface(QOR_HTML) CSSStyleSheet
    {
    public:
        explicit CSSStyleSheet(Element* styleElement);

        Element* ownerNode() const;

        //live view over the cached model's rule vector; syncs first.
        const std::vector<std::unique_ptr<model::css::Rule>>& cssRules() const;

        void insertRule(const std::u32string& ruleText, std::size_t index = 0);
        void deleteRule(std::size_t index);

    private:
        void sync() const;
        void writeBack() const;

        Element* d_element;
        mutable model::css::Stylesheet d_sheet;
        mutable std::u32string d_source;
    };

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_CSS_CSSSTYLESHEET
