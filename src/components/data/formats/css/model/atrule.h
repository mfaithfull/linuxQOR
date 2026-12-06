// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/atrule.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_ATRULE
#define QOR_PP_H_DATA_CSS_MODEL_ATRULE

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "src/qor/flyers/error/error.h"
#include "src/components/data/formats/css/model/declaration.h"
#include "src/components/data/formats/css/model/rulemodel.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //at-rule = name + prelude text + block of nested rules and declarations
    class AtRule : public Rule
    {
    public:

        AtRule() = default;
        virtual ~AtRule() = default;

        AtRule(AtRule&&) = default;
        AtRule& operator=(AtRule&&) = default;

        virtual RuleType GetType() const override
        {
            return RuleType::at;
        }

        std::u32string m_name;
        std::u32string m_prelude;
        std::vector<std::unique_ptr<Rule>> m_rules;
        std::vector<Declaration> m_declarations;
        std::u32string m_trailingComment;
        AtRuleKind m_kind = AtRuleKind::Generic;

        //D145 mutation API over the nested rule vector (D120/D141). Out-of-range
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
            const AtRule& o = static_cast<const AtRule&>(other);
            if(m_kind != o.m_kind) return false;
            if(m_name != o.m_name || m_prelude != o.m_prelude) return false;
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

#endif//QOR_PP_H_DATA_CSS_MODEL_ATRULE
