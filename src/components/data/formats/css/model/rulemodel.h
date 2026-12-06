// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/rulemodel.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_RULEMODEL
#define QOR_PP_H_DATA_CSS_MODEL_RULEMODEL

#include <cstdint>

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

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_RULEMODEL
