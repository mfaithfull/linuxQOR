// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/keyframesrule.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_KEYFRAMESRULE
#define QOR_PP_H_DATA_CSS_MODEL_KEYFRAMESRULE

#include <string>

#include "src/components/data/formats/css/model/atrule.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //@keyframes = name prelude + block of keyframe rules; the keyframe rules
    //stay nested QualifiedRules with key-list selector text (no KeyframeRule
    //subclass - over-modeling). m_name is the prelude ident, or the string
    //text for the quoted form; canonical prelude text stays (D114).
    class KeyframesRule : public AtRule
    {
    public:

        KeyframesRule()
        {
            m_kind = AtRuleKind::Keyframes;
        }

        KeyframesRule(KeyframesRule&&) = default;
        KeyframesRule& operator=(KeyframesRule&&) = default;

        std::u32string m_name;

    protected:

        virtual bool equals(const Rule& other) const override
        {
            if(!AtRule::equals(other)) return false;
            const KeyframesRule& o = static_cast<const KeyframesRule&>(other);
            return m_name == o.m_name;
        }
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_KEYFRAMESRULE
