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

        //D145 mutation API over the nested rule vector (D120/D142). Out-of-range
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

    protected:

        virtual bool equals(const Rule& other) const override
        {
            const QualifiedRule& o = static_cast<const QualifiedRule&>(other);
            if(m_selector != o.m_selector) return false;
            if(m_declarations != o.m_declarations) return false;
            if(m_trailingComment != o.m_trailingComment) return false;
            if(m_rules.size() != o.m_rules.size()) return false;
            for(std::size_t index = 0; index < m_rules.size(); ++index)
            {
                if(!(*m_rules[index] == *o.m_rules[index])) return false;
            }
            return true;
        }
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_QUALIFIEDRULE
