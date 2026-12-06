// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/model/fontfacerule.md

#ifndef QOR_PP_H_DATA_CSS_MODEL_FONTFACERULE
#define QOR_PP_H_DATA_CSS_MODEL_FONTFACERULE

#include "src/components/data/formats/css/model/atrule.h"

namespace qor { namespace data{ namespace model{ namespace css {

    //@font-face marker subclass (D141): the descriptors already live in
    //m_declarations, so there are no new typed fields.
    class FontFaceRule : public AtRule
    {
    public:

        FontFaceRule()
        {
            m_kind = AtRuleKind::FontFace;
        }

        FontFaceRule(FontFaceRule&&) = default;
        FontFaceRule& operator=(FontFaceRule&&) = default;
    };

}}}}//qor::data::model::css

#endif//QOR_PP_H_DATA_CSS_MODEL_FONTFACERULE
