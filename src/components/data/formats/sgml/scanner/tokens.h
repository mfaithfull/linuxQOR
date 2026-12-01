// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/scanner/tokens.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_TOKENS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_TOKENS

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/delimiters.h"

namespace qor { namespace data { namespace sgml {

    enum class TokenKind
    {
        Text, TagOpen, TagClose, EmptyTag, NetTag, Ref, DeclOpen, DeclClose,
        Comment, PI, LitOpen, LitClose, Grp, MarkedSectionOpen, MarkedSectionClose,
        DataTagOpen, DataTagClose, ShunnedChar, EndOfInput
    };

    enum class AttributeSpec
    {
        Omitted, Default, Literal, Name
    };

    struct Attribute
    {
        std::u32string Name;
        AttributeSpec Spec{ AttributeSpec::Omitted };
        std::u32string Value;
    };

    enum class RefKind
    {
        GeneralEntity, ParameterEntity, CharacterReference, ShortRef
    };

    enum class CharRefSyntax
    {
        Decimal, Hexadecimal, Function
    };

    struct Token
    {
        TokenKind Kind{ TokenKind::EndOfInput };
        DelimiterRole Role{ DelimiterRole::STAGO };
        std::u32string Text;
        std::vector<Attribute> Attributes;
        RefKind RefType{ RefKind::GeneralEntity };
        CharRefSyntax RefSyntax{ CharRefSyntax::Decimal };
        std::uint32_t CharNumber{ 0 };
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_TOKENS
