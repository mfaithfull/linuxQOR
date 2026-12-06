// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/stylesheet.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_STYLESHEET
#define QOR_PP_H_DATA_CSS_MODEL_STYLESHEET

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "src/configuration/configuration.h"
#include "src/qor/flyers/error/error.h"
#include "src/components/data/formats/css/model/rulemodel.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //stylesheet = list of top-level rules. Carries the module export marker
    //because insertRule(const std::u32string&) is defined out of line in
    //model/stylesheet.cpp (unlike the header-only model types).
    class qor_pp_module_interface(QOR_CSS) Stylesheet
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

        //D145 mutation API over the rule vector (D120 ownership). Out-of-range
        //index and a null rule throw qor::Serious (caller error).
        void insertRule(std::unique_ptr<Rule> rule, std::size_t index)
        {
            if(rule == nullptr) throw qor::Serious("css mutation: null rule");
            if(index > m_rules.size()) throw qor::Serious("css mutation: rule index out of range");
            m_rules.insert(m_rules.begin() + index, std::move(rule));
        }

        void appendRule(std::unique_ptr<Rule> rule)
        {
            insertRule(std::move(rule), m_rules.size());
        }

        void deleteRule(std::size_t index)
        {
            if(index >= m_rules.size()) throw qor::Serious("css mutation: rule index out of range");
            m_rules.erase(m_rules.begin() + index);
        }

        void clearRules()
        {
            m_rules.clear();
        }

        //D145 text convenience: parses the text as a stylesheet that must hold
        //exactly one rule (else qor::Serious) and inserts it at index.
        void insertRule(const std::u32string& ruleText, std::size_t index);

        std::vector<std::unique_ptr<Rule>> m_rules;
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_STYLESHEET
