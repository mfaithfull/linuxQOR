// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/comment.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_COMMENT
#define QOR_PP_H_DATA_CSS_MODEL_COMMENT

#include <string>
#include <utility>

#include "src/components/data/formats/css/model/rulemodel.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //comment = a preserved /*...*/ comment in a rule-list position
    class Comment : public Rule
    {
    public:

        Comment() = default;
        virtual ~Comment() = default;

        Comment(Comment&&) = default;
        Comment& operator=(Comment&&) = default;

        explicit Comment(std::u32string text)
            : m_text(std::move(text))
        {
        }

        virtual RuleType GetType() const override
        {
            return RuleType::comment;
        }

        std::u32string m_text;

    protected:

        virtual bool equals(const Rule& other) const override
        {
            const Comment& o = static_cast<const Comment&>(other);
            return m_text == o.m_text;
        }
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_COMMENT
