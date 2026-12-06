// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/importrule.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_IMPORTRULE
#define QOR_PP_H_DATA_CSS_MODEL_IMPORTRULE

#include <string>

#include "src/components/data/formats/css/model/atrule.h"
#include "src/components/data/formats/css/model/mediarule.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //@import = url prelude + optional media query list tail; no block.
    //m_url is the string/url text with quotes stripped, m_media the media
    //tail (empty when the tail carries layer/supports flags - out of scope,
    //the canonical prelude text still round-trips, D114).
    class ImportRule : public AtRule
    {
    public:

        ImportRule()
        {
            m_kind = AtRuleKind::Import;
        }

        ImportRule(ImportRule&&) = default;
        ImportRule& operator=(ImportRule&&) = default;

        std::u32string m_url;
        MediaQueryList m_media;

    protected:

        virtual bool equals(const Rule& other) const override
        {
            if(!AtRule::equals(other)) return false;
            const ImportRule& o = static_cast<const ImportRule&>(other);
            return m_url == o.m_url && m_media == o.m_media;
        }
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_IMPORTRULE
