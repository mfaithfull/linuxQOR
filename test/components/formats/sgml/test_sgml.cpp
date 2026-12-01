// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string_view>

#include "src/qor/tdd/tdd.h"
#include "src/components/data/formats/sgml/config/profiles.h"

using namespace qor::data::sgml;

namespace
{
    const Delimiter* FindDelimiter(const ConcreteSyntax& cs, DelimiterRole role)
    {
        for(std::size_t i = 0; i < cs.GeneralDelimiters.Count; ++i)
        {
            if(cs.GeneralDelimiters.Entries[i].Role == role) return &cs.GeneralDelimiters.Entries[i];
        }
        return nullptr;
    }

    void CheckDelimiter(const ConcreteSyntax& cs, DelimiterRole role, std::string_view text,
        RecognitionMode mode, ContextConstraint constraint)
    {
        const Delimiter* found = FindDelimiter(cs, role);
        qor_pp_assert_that(found != nullptr).isTrue();
        if(found != nullptr)
        {
            qor_pp_assert_that(found->String == text).isTrue();
            qor_pp_assert_that(found->Mode == mode).isTrue();
            qor_pp_assert_that(found->Constraint == constraint).isTrue();
        }
    }

    bool HasShortRef(const ShortRefSet& refs, std::string_view text)
    {
        for(std::size_t i = 0; i < refs.Count; ++i)
        {
            if(refs.Strings[i] == text) return true;
        }
        return false;
    }
}

qor_pp_test_case(sgmlRefAbstractClasses)
{
    const CharacterSetMap& map = SGMLREF.SyntaxReference;
    qor_pp_assert_that(map.IsClass('A', CharClass::UCLetter)).isTrue();
    qor_pp_assert_that(map.IsClass('E', CharClass::E)).isTrue();
    qor_pp_assert_that(map.IsClass('A', CharClass::E)).isFalse();
    qor_pp_assert_that(map.IsClass('a', CharClass::LCLetter)).isTrue();
    qor_pp_assert_that(map.IsClass('e', CharClass::E)).isTrue();
    qor_pp_assert_that(map.IsClass('a', CharClass::E)).isFalse();
    qor_pp_assert_that(map.IsClass('0', CharClass::Digit)).isTrue();
    qor_pp_assert_that(map.IsClass('/', CharClass::Special)).isTrue();
    qor_pp_assert_that(map.IsClass(' ', CharClass::SPACE)).isTrue();
    qor_pp_assert_that(map.IsClass('\t', CharClass::SEPCHAR)).isTrue();
    qor_pp_assert_that(map.IsClass('\r', CharClass::RE)).isTrue();
    qor_pp_assert_that(map.IsClass('\n', CharClass::RS)).isTrue();
    qor_pp_assert_that(map.ClassOf(128) == CharClass::UNUSED).isTrue();
    qor_pp_assert_that(map.ClassOf(255) == CharClass::UNUSED).isTrue();
    qor_pp_assert_that(map.ClassOf(0x10FFFF) == CharClass::UNUSED).isTrue();
    qor_pp_assert_that(SGMLREF.Shunned.Count == 34).isTrue();
    qor_pp_assert_that(SGMLREF.Shunned.IsShunned(0)).isTrue();
    qor_pp_assert_that(SGMLREF.Shunned.IsShunned(31)).isTrue();
    qor_pp_assert_that(SGMLREF.Shunned.IsShunned(127)).isTrue();
    qor_pp_assert_that(SGMLREF.Shunned.IsShunned(255)).isTrue();
    qor_pp_assert_that(SGMLREF.Shunned.IsShunned(32)).isFalse();
}

qor_pp_test_case(sgmlRefFunctionCharacters)
{
    const CharacterSetMap& map = SGMLREF.SyntaxReference;
    qor_pp_assert_that(map.IsClass(13, CharClass::RE)).isTrue();
    qor_pp_assert_that(map.IsClass(10, CharClass::RS)).isTrue();
    qor_pp_assert_that(map.IsClass(32, CharClass::SPACE)).isTrue();
    qor_pp_assert_that(map.IsClass(9, CharClass::SEPCHAR)).isTrue();
    qor_pp_assert_that(map.IsClass(13, CharClass::FUNCHAR)).isFalse();
    qor_pp_assert_that(map.IsClass(38, CharClass::FUNCHAR)).isFalse();
    qor_pp_assert_that(map.IsClass(38, CharClass::DELMCHAR)).isFalse();
}

qor_pp_test_case(sgmlRefNamingRules)
{
    qor_pp_assert_that(SGMLREF.Naming.LCNMSTRT.Count == 0).isTrue();
    qor_pp_assert_that(SGMLREF.Naming.UCNMSTRT.Count == 0).isTrue();
    qor_pp_assert_that(SGMLREF.Naming.LCNMCHAR.Count == 2).isTrue();
    qor_pp_assert_that(SGMLREF.Naming.LCNMCHAR.Contains(45)).isTrue();
    qor_pp_assert_that(SGMLREF.Naming.LCNMCHAR.Contains(46)).isTrue();
    qor_pp_assert_that(SGMLREF.Naming.LCNMCHAR.Contains(47)).isFalse();
    qor_pp_assert_that(SGMLREF.Naming.UCNMCHAR.Contains(45)).isTrue();
    qor_pp_assert_that(SGMLREF.Naming.UCNMCHAR.Contains(46)).isTrue();
    qor_pp_assert_that(SGMLREF.Naming.NameCaseGeneral).isTrue();
    qor_pp_assert_that(SGMLREF.Naming.NameCaseEntity).isFalse();
}

qor_pp_test_case(sgmlRefGeneralDelimiters)
{
    qor_pp_assert_that(SGMLREF.GeneralDelimiters.Count == 31).isTrue();
    CheckDelimiter(SGMLREF, DelimiterRole::AND, "&", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::COM, "--", RecognitionMode::CXT, ContextConstraint::CREF);
    CheckDelimiter(SGMLREF, DelimiterRole::CRO, "&" "#", RecognitionMode::REF, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::DSC, "]", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::DSO, "[", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::DTGC, "]", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::DTGO, "[", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::ERO, "&", RecognitionMode::REF, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::ETAGO, "</", RecognitionMode::TAG, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::GRPC, ")", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::GRPO, "(", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::LIT, "\"", RecognitionMode::LIT, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::LITA, "'", RecognitionMode::LIT, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::MDC, ">", RecognitionMode::MD, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::MDO, "<!", RecognitionMode::MD, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::MINUS, "-", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::MSC, "]]", RecognitionMode::CXT, ContextConstraint::MSE);
    CheckDelimiter(SGMLREF, DelimiterRole::NET, "/", RecognitionMode::TAG, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::OPT, "?", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::OR, "|", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::PERO, "%", RecognitionMode::REF, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::PIC, ">", RecognitionMode::PI, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::PIO, "<?", RecognitionMode::PI, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::PLUS, "+", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::REFC, ";", RecognitionMode::REF, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::REP, "*", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::RNI, "#", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::SEQ, ",", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::STAGO, "<", RecognitionMode::TAG, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::TAGC, ">", RecognitionMode::TAG, ContextConstraint::None);
    CheckDelimiter(SGMLREF, DelimiterRole::VI, "=", RecognitionMode::TAG, ContextConstraint::None);
}

qor_pp_test_case(sgmlRefShortRefs)
{
    qor_pp_assert_that(SGMLREF.ShortRefs.Count == 32).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "\t")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "\r")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "\n")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "\nB")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "\n\r")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "\nB\r")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "B\r")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, " ")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "BB")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "\"")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "#")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "%")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "'")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "(")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, ")")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "*")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "+")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, ",")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "-")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "--")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, ":")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, ";")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "=")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "@")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "[")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "]")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "^")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "_")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "{")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "|")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "}")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "~")).isTrue();
    qor_pp_assert_that(HasShortRef(SGMLREF.ShortRefs, "^^")).isFalse();
}

qor_pp_test_case(sgmlRefQuantitiesAndCapacities)
{
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::ATTCNT) == 40).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::ATTSPLEN) == 960).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::BSEQLEN) == 960).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::DTAGLEN) == 16).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::DTEMPLEN) == 16).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::ENTLVL) == 16).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::GRPCNT) == 32).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::GRPGTCNT) == 96).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::GRPLVL) == 16).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::LITLEN) == 240).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::NAMELEN) == 8).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::NORMSEP) == 2).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::PILEN) == 240).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::TAGLEN) == 960).isTrue();
    qor_pp_assert_that(SGMLREF.Quantities.Get(Quantity::TAGLVL) == 24).isTrue();
    qor_pp_assert_that(SGMLREF.Capacities.Get(Capacity::TOTALCAP) == 35000).isTrue();
    qor_pp_assert_that(SGMLREF.Capacities.Get(Capacity::ENTCAP) == 35000).isTrue();
    qor_pp_assert_that(SGMLREF.Capacities.Get(Capacity::LKNMCAP) == 35000).isTrue();
}

qor_pp_test_case(sgmlRefReservedNames)
{
    qor_pp_assert_that(SGMLREF.ReservedNames.Count == 107).isTrue();
    qor_pp_assert_that(SGMLREF.ReservedNames.IsReserved("ATTLIST")).isTrue();
    qor_pp_assert_that(SGMLREF.ReservedNames.IsReserved("#PCDATA")).isTrue();
    qor_pp_assert_that(SGMLREF.ReservedNames.IsReserved("SGMLREF")).isTrue();
    qor_pp_assert_that(SGMLREF.ReservedNames.IsReserved("YES")).isTrue();
    qor_pp_assert_that(SGMLREF.ReservedNames.IsReserved("FOO")).isFalse();
    qor_pp_assert_that(SGMLREF.ReservedNames.IsReserved("attlist")).isFalse();
}

qor_pp_test_case(sgmlRefFeaturesScopeAndValidation)
{
    qor_pp_assert_that(SGMLREF.Validate()).isTrue();
    qor_pp_assert_that(SGMLREF.Features.DataTag).isFalse();
    qor_pp_assert_that(SGMLREF.Features.OmitTag).isFalse();
    qor_pp_assert_that(SGMLREF.Features.Rank).isFalse();
    qor_pp_assert_that(SGMLREF.Features.ShortTag).isTrue();
    qor_pp_assert_that(SGMLREF.Features.LinkSimple).isFalse();
    qor_pp_assert_that(SGMLREF.Features.LinkImplicit).isFalse();
    qor_pp_assert_that(SGMLREF.Features.LinkExplicit).isFalse();
    qor_pp_assert_that(SGMLREF.Features.LinkMax == 0).isTrue();
    qor_pp_assert_that(SGMLREF.Features.Concur).isFalse();
    qor_pp_assert_that(SGMLREF.Features.SubDoc).isFalse();
    qor_pp_assert_that(SGMLREF.Features.Formal).isFalse();
    qor_pp_assert_that(SGMLREF.Scope == SyntaxScope::Document).isTrue();
    qor_pp_assert_that(SGMLREF.AppInfo == "NONE").isTrue();
}

qor_pp_test_case(xmlProfileInvariants)
{
    qor_pp_assert_that(XML_PROFILE.Validate()).isTrue();
    qor_pp_assert_that(XML_PROFILE.GeneralDelimiters.Count == 31).isTrue();
    CheckDelimiter(XML_PROFILE, DelimiterRole::DSO, "<![CDATA[", RecognitionMode::GRP, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::COM, "--", RecognitionMode::CXT, ContextConstraint::CREF);
    CheckDelimiter(XML_PROFILE, DelimiterRole::MSC, "]]", RecognitionMode::CXT, ContextConstraint::MSE);
    CheckDelimiter(XML_PROFILE, DelimiterRole::MDO, "<!", RecognitionMode::MD, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::MDC, ">", RecognitionMode::MD, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::STAGO, "<", RecognitionMode::TAG, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::ETAGO, "</", RecognitionMode::TAG, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::PIO, "<?", RecognitionMode::PI, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::PIC, "?>", RecognitionMode::PI, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::LIT, "\"", RecognitionMode::LIT, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::LITA, "'", RecognitionMode::LIT, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::CRO, "&" "#", RecognitionMode::REF, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::ERO, "&", RecognitionMode::REF, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::REFC, ";", RecognitionMode::REF, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::NET, "/", RecognitionMode::TAG, ContextConstraint::None);
    CheckDelimiter(XML_PROFILE, DelimiterRole::VI, "=", RecognitionMode::TAG, ContextConstraint::None);
    const DelimiterRole disabled[] = {
        DelimiterRole::AND, DelimiterRole::GRPO, DelimiterRole::GRPC, DelimiterRole::OPT,
        DelimiterRole::PLUS, DelimiterRole::REP, DelimiterRole::MINUS, DelimiterRole::SEQ,
        DelimiterRole::OR, DelimiterRole::RNI, DelimiterRole::PERO, DelimiterRole::DTGO,
        DelimiterRole::DTGC
    };
    for(DelimiterRole role : disabled)
    {
        const Delimiter* found = FindDelimiter(XML_PROFILE, role);
        qor_pp_assert_that(found != nullptr).isTrue();
        if(found != nullptr)
        {
            qor_pp_assert_that(found->String.empty()).isTrue();
        }
    }
    qor_pp_assert_that(XML_PROFILE.SyntaxReference.ClassOf(128) == CharClass::DATACHAR).isTrue();
    qor_pp_assert_that(XML_PROFILE.SyntaxReference.ClassOf(255) == CharClass::DATACHAR).isTrue();
    qor_pp_assert_that(XML_PROFILE.SyntaxReference.ClassOf(0x10FFFF) == CharClass::DATACHAR).isTrue();
    qor_pp_assert_that(XML_PROFILE.ShortRefs.Count == 0).isTrue();
    qor_pp_assert_that(XML_PROFILE.ReservedNames.Count == 0).isTrue();
    qor_pp_assert_that(XML_PROFILE.Shunned.IsShunned(0)).isFalse();
    qor_pp_assert_that(XML_PROFILE.Quantities.Get(Quantity::ATTCNT) == INT32_MAX).isTrue();
    qor_pp_assert_that(XML_PROFILE.Capacities.Get(Capacity::TOTALCAP) == INT32_MAX).isTrue();
    qor_pp_assert_that(XML_PROFILE.Features.DataTag).isFalse();
    qor_pp_assert_that(XML_PROFILE.Features.OmitTag).isFalse();
    qor_pp_assert_that(XML_PROFILE.Features.Rank).isFalse();
    qor_pp_assert_that(XML_PROFILE.Features.ShortTag).isFalse();
    qor_pp_assert_that(XML_PROFILE.Naming.NameCaseGeneral).isFalse();
    qor_pp_assert_that(XML_PROFILE.Scope == SyntaxScope::Document).isTrue();
}

qor_pp_test_case(htmlProfileInvariants)
{
    qor_pp_assert_that(HTML_PROFILE.Validate()).isTrue();
    qor_pp_assert_that(HTML_PROFILE.Features.OmitTag).isTrue();
    qor_pp_assert_that(HTML_PROFILE.Features.ShortTag).isTrue();
    qor_pp_assert_that(HTML_PROFILE.Features.DataTag).isFalse();
    qor_pp_assert_that(HTML_PROFILE.Features.Rank).isFalse();
    qor_pp_assert_that(HTML_PROFILE.GeneralDelimiters.Count == SGMLREF.GeneralDelimiters.Count).isTrue();
    for(std::size_t i = 0; i < SGMLREF.GeneralDelimiters.Count; ++i)
    {
        const Delimiter& base = SGMLREF.GeneralDelimiters.Entries[i];
        const Delimiter& html = HTML_PROFILE.GeneralDelimiters.Entries[i];
        qor_pp_assert_that(html.Role == base.Role).isTrue();
        qor_pp_assert_that(html.String == base.String).isTrue();
        qor_pp_assert_that(html.Mode == base.Mode).isTrue();
        qor_pp_assert_that(html.Constraint == base.Constraint).isTrue();
    }
    qor_pp_assert_that(HTML_PROFILE.ShortRefs.Count == SGMLREF.ShortRefs.Count).isTrue();
    qor_pp_assert_that(HTML_PROFILE.ReservedNames.Count == SGMLREF.ReservedNames.Count).isTrue();
    qor_pp_assert_that(HTML_PROFILE.SyntaxReference.ClassOf(128) == CharClass::UNUSED).isTrue();
}
