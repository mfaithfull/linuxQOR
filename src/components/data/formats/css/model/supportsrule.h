// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/supportsrule.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_SUPPORTSRULE
#define QOR_PP_H_DATA_CSS_MODEL_SUPPORTSRULE

#include <vector>

#include "src/components/data/formats/css/model/atrule.h"
#include "src/components/data/formats/css/model/componentvalue.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //@supports = supports-condition prelude + block of nested rules
    //(D121/D142); the condition is the prelude's component values (D140),
    //canonical prelude text stays (D114).
    class SupportsRule : public AtRule
    {
    public:

        SupportsRule()
        {
            m_kind = AtRuleKind::Supports;
        }

        SupportsRule(SupportsRule&&) = default;
        SupportsRule& operator=(SupportsRule&&) = default;

        std::vector<ComponentValue> m_condition;

    protected:

        virtual bool equals(const Rule& other) const override
        {
            if(!AtRule::equals(other)) return false;
            const SupportsRule& o = static_cast<const SupportsRule&>(other);
            return m_condition == o.m_condition;
        }
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_SUPPORTSRULE
