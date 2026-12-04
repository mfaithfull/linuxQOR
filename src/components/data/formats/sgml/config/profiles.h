// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/config/profiles.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_PROFILES
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_PROFILES

#include "src/configuration/configuration.h"

#include <cstdint>

#include "src/components/data/formats/sgml/config/concretesyntax.h"

namespace qor { namespace data { namespace sgml {

    inline constexpr std::uint32_t SGMLREF_SHUNCHAR_CODES[] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
        20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 127, 255
    };

    constexpr CharacterSetMap SgmlRefMap()
    {
        CharacterSetMap map{};
        const DescSetRun runs[] = { { 0, 128, 0 } };
        ApplyDescSet(map, runs, 1);
        AddFunction(map, CharClass::RE, 13);
        AddFunction(map, CharClass::RS, 10);
        AddFunction(map, CharClass::SPACE, 32);
        AddFunction(map, CharClass::SEPCHAR, 9);
        for(std::uint32_t code = 128; code < CharacterSetMap::TableSize; ++code)
        {
            map.Table[code] = CharClass::UNUSED;
        }
        map.Above = CharClass::UNUSED;
        return map;
    }

    constexpr CharacterSetMap XmlMap()
    {
        CharacterSetMap map = SgmlRefMap();
        for(std::uint32_t code = 128; code < CharacterSetMap::TableSize; ++code)
        {
            map.Table[code] = CharClass::DATACHAR;
        }
        map.Above = CharClass::DATACHAR;
        return map;
    }

    inline constexpr GeneralDelimiterSet SGMLREF_GENERAL_DELIMITERS = MakeGeneralDelimiterSet({
        { DelimiterRole::AND,   "&",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::COM,   "--", RecognitionMode::CXT, ContextConstraint::CREF },
        { DelimiterRole::CRO,   "&" "#", RecognitionMode::REF, ContextConstraint::None },
        { DelimiterRole::DSC,   "]",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::DSO,   "[",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::DTGC,  "]",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::DTGO,  "[",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::ERO,   "&",  RecognitionMode::REF, ContextConstraint::None },
        { DelimiterRole::ETAGO, "</", RecognitionMode::TAG, ContextConstraint::None },
        { DelimiterRole::GRPC,  ")",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::GRPO,  "(",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::LIT,   "\"", RecognitionMode::LIT, ContextConstraint::None },
        { DelimiterRole::LITA,  "'",  RecognitionMode::LIT, ContextConstraint::None },
        { DelimiterRole::MDC,   ">",  RecognitionMode::MD,  ContextConstraint::None },
        { DelimiterRole::MDO,   "<!", RecognitionMode::MD,  ContextConstraint::None },
        { DelimiterRole::MINUS, "-",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::MSC,   "]]", RecognitionMode::CXT, ContextConstraint::MSE },
        { DelimiterRole::NET,   "/",  RecognitionMode::TAG, ContextConstraint::None },
        { DelimiterRole::OPT,   "?",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::OR,    "|",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::PERO,  "%",  RecognitionMode::REF, ContextConstraint::None },
        { DelimiterRole::PIC,   ">",  RecognitionMode::PI,  ContextConstraint::None },
        { DelimiterRole::PIO,   "<?", RecognitionMode::PI,  ContextConstraint::None },
        { DelimiterRole::PLUS,  "+",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::REFC,  ";",  RecognitionMode::REF, ContextConstraint::None },
        { DelimiterRole::REP,   "*",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::RNI,   "#",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::SEQ,   ",",  RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::STAGO, "<",  RecognitionMode::TAG, ContextConstraint::None },
        { DelimiterRole::TAGC,  ">",  RecognitionMode::TAG, ContextConstraint::None },
        { DelimiterRole::VI,    "=",  RecognitionMode::TAG, ContextConstraint::None }
    });

    inline constexpr ShortRefSet SGMLREF_SHORTREFS = MakeShortRefSet({
        "\t", "\r", "\n", "\nB", "\n\r", "\nB\r", "B\r", " ", "BB",
        "\"", "#", "%", "'", "(", ")", "*", "+", ",", "-", "--", ":", ";",
        "=", "@", "[", "]", "^", "_", "{", "|", "}", "~"
    });

    inline constexpr ReservedNameSet SGMLREF_RESERVED_NAMES = MakeReservedNameSet({
        "ANY", "APPINFO", "ATTLIST", "BASESET", "CAPACITY", "CDATA", "CHANGES",
        "CHARSET", "CONCUR", "CONREF", "CONTROLS", "CURRENT", "DATATAG", "DELIM",
        "DELIMLEN", "DESCSET", "DOCUMENT", "ELEMENT", "EMPTY", "ENDTAG", "ENTITY",
        "EXCLUDE", "EXPLICIT", "FEATURES", "FIXED", "FORMAL", "FUNCTION", "FUNCHAR",
        "GENERAL", "ID", "IDREF", "IDREFS", "IGNORE", "IMPLICIT", "INCLUDE",
        "INSTANCE", "LINK", "LINKTYPE", "LCNMCHAR", "LCNMSTRT", "MD", "MINIMIZE",
        "MODEL", "MS", "MSICHAR", "MSOCHAR", "MSSCHAR", "NAME", "NAMING",
        "NAMECASE", "NAMES", "NDATA", "NONSGML", "NOTATION", "NMTOKEN",
        "NMTOKENS", "NO", "NONE", "NUTOKEN", "NUTOKENS", "NUMBER", "NUMBERS",
        "O", "OMITTAG", "OTHER", "PI", "PUBLIC", "QUANTITY", "RANK", "RCDATA",
        "RE", "REQUIRED", "RS", "SCOPE", "SDATA", "SEQUENCE", "SEPCHAR", "SGML",
        "SGMLREF", "SHORTREF", "SHORTTAG", "SHUNCHAR", "SIMPLE", "SPACE", "SRCNT",
        "STARTTAG", "SUBDOC", "SWITCHES", "SYNTAX", "SYSTEM", "TAB", "UCNMCHAR",
        "UCNMSTRT", "UNUSED", "USELINK", "USEMAP", "VALIDATE", "YES",
        "#CONREF", "#CURRENT", "#DEFAULT", "#EMPTY", "#FIXED", "#IMPLIED",
        "#PCDATA", "#REQUIRED", "#SIMPLE"
    });

    inline constexpr NamingRules SGMLREF_NAMING{
        CharacterRangeSet{}, CharacterRangeSet{},
        MakeRangeSet({ { 45, 45 }, { 46, 46 } }), MakeRangeSet({ { 45, 45 }, { 46, 46 } }),
        true, false
    };

    inline constexpr ConcreteSyntax SGMLREF = []
    {
        ConcreteSyntax cs{};
        cs.Shunned = MakeShunSet(SGMLREF_SHUNCHAR_CODES, sizeof(SGMLREF_SHUNCHAR_CODES) / sizeof(std::uint32_t));
        cs.SyntaxReference = SgmlRefMap();
        cs.Naming = SGMLREF_NAMING;
        cs.GeneralDelimiters = SGMLREF_GENERAL_DELIMITERS;
        cs.ShortRefs = SGMLREF_SHORTREFS;
        cs.ReservedNames = SGMLREF_RESERVED_NAMES;
        cs.Quantities = SGMLREF_QUANTITIES;
        cs.Capacities = SGMLREF_CAPACITIES;
        cs.Features = FeatureUse{};
        cs.Scope = SyntaxScope::Document;
        cs.AppInfo = "NONE";
        return cs;
    }();

    inline constexpr GeneralDelimiterSet XML_GENERAL_DELIMITERS = MakeGeneralDelimiterSet({
        { DelimiterRole::AND,   "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::COM,   "--",        RecognitionMode::CXT, ContextConstraint::CREF },
        { DelimiterRole::CRO,   "&" "#",     RecognitionMode::REF, ContextConstraint::None },
        { DelimiterRole::DSC,   "]",         RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::DSO,   "<![CDATA[", RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::DTGC,  "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::DTGO,  "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::ERO,   "&",         RecognitionMode::REF, ContextConstraint::None },
        { DelimiterRole::ETAGO, "</",        RecognitionMode::TAG, ContextConstraint::None },
        { DelimiterRole::GRPC,  "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::GRPO,  "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::LIT,   "\"",        RecognitionMode::LIT, ContextConstraint::None },
        { DelimiterRole::LITA,  "'",         RecognitionMode::LIT, ContextConstraint::None },
        { DelimiterRole::MDC,   ">",         RecognitionMode::MD,  ContextConstraint::None },
        { DelimiterRole::MDO,   "<!",        RecognitionMode::MD,  ContextConstraint::None },
        { DelimiterRole::MINUS, "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::MSC,   "]]",        RecognitionMode::CXT, ContextConstraint::MSE },
        { DelimiterRole::NET,   "/",         RecognitionMode::TAG, ContextConstraint::None },
        { DelimiterRole::OPT,   "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::OR,    "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::PERO,  "",          RecognitionMode::REF, ContextConstraint::None },
        { DelimiterRole::PIC,   "?>",        RecognitionMode::PI,  ContextConstraint::None },
        { DelimiterRole::PIO,   "<?",        RecognitionMode::PI,  ContextConstraint::None },
        { DelimiterRole::PLUS,  "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::REFC,  ";",         RecognitionMode::REF, ContextConstraint::None },
        { DelimiterRole::REP,   "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::RNI,   "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::SEQ,   "",          RecognitionMode::GRP, ContextConstraint::None },
        { DelimiterRole::STAGO, "<",         RecognitionMode::TAG, ContextConstraint::None },
        { DelimiterRole::TAGC,  ">",         RecognitionMode::TAG, ContextConstraint::None },
        { DelimiterRole::VI,    "=",         RecognitionMode::TAG, ContextConstraint::None }
    });

    inline constexpr ConcreteSyntax XML_PROFILE = []
    {
        ConcreteSyntax cs{};
        cs.Shunned = ShunSet{};
        cs.SyntaxReference = XmlMap();
        cs.Naming = SGMLREF_NAMING;
        cs.Naming.NameCaseGeneral = false;
        cs.GeneralDelimiters = XML_GENERAL_DELIMITERS;
        cs.ShortRefs = ShortRefSet{};
        cs.ReservedNames = ReservedNameSet{};
        cs.Quantities = MakeQuantitySet(INT32_MAX);
        cs.Capacities = MakeCapacitySet(INT32_MAX);
        cs.Features = FeatureUse{};
        cs.Features.ShortTag = false;
        cs.Scope = SyntaxScope::Document;
        cs.AppInfo = "NONE";
        return cs;
    }();

    inline constexpr ConcreteSyntax HTML_PROFILE = []
    {
        ConcreteSyntax cs = SGMLREF;
        cs.Features.OmitTag = true;
        cs.Features.ShortTag = true;
        cs.Features.DataTag = false;
        cs.Features.Rank = false;
        cs.HtmlRawText = true;
        return cs;
    }();

    static_assert(SGMLREF.Validate());
    static_assert(XML_PROFILE.Validate());
    static_assert(HTML_PROFILE.Validate());

}}}//qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_CONFIG_PROFILES
