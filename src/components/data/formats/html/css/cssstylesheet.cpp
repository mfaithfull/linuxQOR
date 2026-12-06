// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/css/cssstylesheet.md

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "src/components/data/formats/css/cssparse.h"
#include "src/components/data/formats/html/css/cssstylesheet.h"
#include "src/components/data/formats/html/model/element.h"

namespace qor { namespace data { namespace html {

    CSSStyleSheet::CSSStyleSheet(Element* styleElement)
        : d_element(styleElement)
    {
    }

    Element* CSSStyleSheet::ownerNode() const
    {
        return d_element;
    }

    void CSSStyleSheet::sync() const
    {
        if(d_element == nullptr) return;
        const std::u32string text = d_element->textContent();
        if(text == d_source) return;
        d_source = text;
        d_sheet = css::parseStylesheet(text);
    }

    void CSSStyleSheet::writeBack() const
    {
        d_source = css::serializeStylesheet(d_sheet);
        d_element->textContent(d_source);
    }

    const std::vector<std::unique_ptr<model::css::Rule>>& CSSStyleSheet::cssRules() const
    {
        if(d_element == nullptr) return d_sheet.m_rules;
        sync();
        return d_sheet.m_rules;
    }

    void CSSStyleSheet::insertRule(const std::u32string& ruleText, std::size_t index)
    {
        if(d_element == nullptr) throw Serious("html DOM: CSSStyleSheet has no element");
        sync();
        d_sheet.insertRule(ruleText, index);
        writeBack();
    }

    void CSSStyleSheet::deleteRule(std::size_t index)
    {
        if(d_element == nullptr) throw Serious("html DOM: CSSStyleSheet has no element");
        sync();
        d_sheet.deleteRule(index);
        writeBack();
    }

}}} //qor::data::html
