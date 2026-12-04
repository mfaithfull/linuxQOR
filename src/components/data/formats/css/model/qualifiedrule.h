// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/qualifiedrule.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_QUALIFIEDRULE
#define QOR_PP_H_DATA_CSS_MODEL_QUALIFIEDRULE

#include <string>
#include <vector>

#include "src/components/data/formats/css/model/declaration.h"
#include "src/components/data/formats/css/model/rulemodel.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //qualified rule = selector prelude text + declarations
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

    protected:

        virtual bool equals(const Rule& other) const override
        {
            const QualifiedRule& o = static_cast<const QualifiedRule&>(other);
            return m_selector == o.m_selector && m_declarations == o.m_declarations;
        }
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_QUALIFIEDRULE
