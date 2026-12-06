// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/rulemodel.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_RULEMODEL
#define QOR_PP_H_DATA_CSS_MODEL_RULEMODEL

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "src/qor/flyers/error/error.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //rule = qualified rule / at-rule
    enum class RuleType
    {
        qualified,
        at,
        comment
    };

    //D141 at-rule discrimination: Generic for every at-keyword without a
    //typed subclass; the five named kinds carry typed preludes (D140 view).
    enum class AtRuleKind : uint8_t
    {
        Generic,
        Media,
        Import,
        FontFace,
        Keyframes,
        Supports
    };

    class Rule
    {
    public:

        virtual ~Rule() = default;

        virtual RuleType GetType() const = 0;

        friend bool operator==(const Rule& a, const Rule& b);

    protected:

        virtual bool equals(const Rule& other) const = 0;
    };

    inline bool operator==(const Rule& a, const Rule& b)
    {
        return a.GetType() == b.GetType() && a.equals(b);
    }

    inline bool operator!=(const Rule& a, const Rule& b)
    {
        return !(a == b);
    }

    namespace detail {

        //D145 shared mutation helpers over the nested rule vector, used by the
        //at-rule, qualified-rule and stylesheet model types. Out-of-range
        //index and a null rule throw qor::Serious (caller error).
        inline void insertRule(std::vector<std::unique_ptr<Rule>>& rules, std::unique_ptr<Rule> rule, std::size_t index)
        {
            if(rule == nullptr) throw qor::Serious("css mutation: null rule");
            if(index > rules.size()) throw qor::Serious("css mutation: rule index out of range");
            rules.insert(rules.begin() + index, std::move(rule));
        }

        inline void deleteRule(std::vector<std::unique_ptr<Rule>>& rules, std::size_t index)
        {
            if(index >= rules.size()) throw qor::Serious("css mutation: rule index out of range");
            rules.erase(rules.begin() + index);
        }

        //Element-wise Rule equality over two nested rule vectors.
        inline bool rulesEqual(const std::vector<std::unique_ptr<Rule>>& a, const std::vector<std::unique_ptr<Rule>>& b)
        {
            if(a.size() != b.size()) return false;
            for(std::size_t index = 0; index < a.size(); ++index)
            {
                if(!(*a[index] == *b[index])) return false;
            }
            return true;
        }

    }

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_RULEMODEL
