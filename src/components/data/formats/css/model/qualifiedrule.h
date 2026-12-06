// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/qualifiedrule.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_QUALIFIEDRULE
#define QOR_PP_H_DATA_CSS_MODEL_QUALIFIEDRULE

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "src/qor/flyers/error/error.h"
#include "src/components/data/formats/css/model/declaration.h"
#include "src/components/data/formats/css/model/rulemodel.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //qualified rule = selector prelude text + declarations + nested rules (D142)
    class QualifiedRule : public Rule
    {
    public:

        QualifiedRule() = default;
        virtual ~QualifiedRule() = default;

        QualifiedRule(QualifiedRule&&) = default;
        QualifiedRule& operator=(QualifiedRule&&) = default;

        virtual RuleType GetType() const override
        {
            return RuleType::qualified;
        }

        std::u32string m_selector;
        std::vector<Declaration> m_declarations;
        std::vector<std::unique_ptr<Rule>> m_rules;
        std::u32string m_trailingComment;

        //D145 mutation API over the nested rule vector (D120/D142), shared
        //through the rulemodel detail helpers.
        void insertRule(std::unique_ptr<Rule> rule, std::size_t index)
        {
            detail::insertRule(m_rules, std::move(rule), index);
        }

        void appendRule(std::unique_ptr<Rule> rule)
        {
            insertRule(std::move(rule), m_rules.size());
        }

        void deleteRule(std::size_t index)
        {
            detail::deleteRule(m_rules, index);
        }

        void clearRules()
        {
            m_rules.clear();
        }

    protected:

        virtual bool equals(const Rule& other) const override
        {
            const QualifiedRule& o = static_cast<const QualifiedRule&>(other);
            if(m_selector != o.m_selector) return false;
            if(m_declarations != o.m_declarations) return false;
            if(m_trailingComment != o.m_trailingComment) return false;
            if(!detail::rulesEqual(m_rules, o.m_rules)) return false;
            return true;
        }
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_QUALIFIEDRULE
