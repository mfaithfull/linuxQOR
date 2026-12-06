// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/mediarule.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_MEDIARULE
#define QOR_PP_H_DATA_CSS_MODEL_MEDIARULE

#include <string>
#include <vector>

#include "src/components/data/formats/css/model/atrule.h"
#include "src/components/data/formats/css/model/componentvalue.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //D141 one media query: optional modifier, media type text ('*' allowed,
    //empty for a bare '(feature)' query), condition as component values
    //(D140 view; empty for a type-only query).
    struct MediaQuery
    {
        enum class Modifier : uint8_t
        {
            None,
            Not,
            Only
        };

        bool operator==(const MediaQuery&) const = default;

        Modifier m_modifier = Modifier::None;
        std::u32string m_type;
        std::vector<ComponentValue> m_condition;
    };

    using MediaQueryList = std::vector<MediaQuery>;

    //@media = media query list prelude + block of nested rules (D121/D142);
    //canonical prelude text stays (D114), m_queries is the derived typed view.
    class MediaRule : public AtRule
    {
    public:

        MediaRule()
        {
            m_kind = AtRuleKind::Media;
        }

        MediaRule(MediaRule&&) = default;
        MediaRule& operator=(MediaRule&&) = default;

        MediaQueryList m_queries;

    protected:

        virtual bool equals(const Rule& other) const override
        {
            if(!AtRule::equals(other)) return false;
            const MediaRule& o = static_cast<const MediaRule&>(other);
            return m_queries == o.m_queries;
        }
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_MEDIARULE
