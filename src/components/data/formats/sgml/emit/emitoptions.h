// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/emit/emitoptions.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_EMITOPTIONS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_EMITOPTIONS

#include "src/configuration/configuration.h"

#include <string>

namespace qor { namespace data { namespace sgml {

    enum class MinimizeLevel
    {
        None, ShortTag, OmitTag
    };

    enum class EscapePreference
    {
        Entity, CharRef, CData
    };

    struct EmitOptions
    {
        MinimizeLevel Minimize{ MinimizeLevel::None };
        EscapePreference Escape{ EscapePreference::Entity };
        bool EmitXmlDeclaration{ true };
        bool PreferRawSpans{ true };
        std::u32string AttributeQuote;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_EMITOPTIONS
