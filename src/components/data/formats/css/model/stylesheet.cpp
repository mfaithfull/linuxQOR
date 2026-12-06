// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/stylesheet.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <memory>
#include <string>
#include <utility>

#include "src/qor/flyers/error/error.h"
#include "src/components/data/formats/css/cssparse.h"
#include "src/components/data/formats/css/model/stylesheet.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //D145: the text convenience parses through the exported stylesheet entry;
    //the result must hold exactly one rule or the text is not a single rule.
    void Stylesheet::insertRule(const std::u32string& ruleText, std::size_t index)
    {
        Stylesheet parsed = qor::data::css::parseStylesheet(ruleText);
        if(parsed.m_rules.size() != 1)
        {
            throw qor::Serious("css mutation: rule text must parse to exactly one rule");
        }
        insertRule(std::move(parsed.m_rules[0]), index);
    }

}}}}//qor::data::model::css
