// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/stylesheet.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_STYLESHEET
#define QOR_PP_H_DATA_CSS_MODEL_STYLESHEET

#include <cstddef>
#include <memory>
#include <vector>

#include "src/components/data/formats/css/model/rulemodel.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //stylesheet = list of top-level rules
    class Stylesheet
    {
    public:

        Stylesheet() = default;

        Stylesheet(Stylesheet&&) = default;
        Stylesheet& operator=(Stylesheet&&) = default;

        bool operator==(const Stylesheet& other) const
        {
            if(m_rules.size() != other.m_rules.size()) return false;
            for(std::size_t index = 0; index < m_rules.size(); ++index)
            {
                if(!(*m_rules[index] == *other.m_rules[index])) return false;
            }
            return true;
        }

        std::vector<std::unique_ptr<Rule>> m_rules;
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_STYLESHEET
