// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/components/data/formats/sgml/config/profiles.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"
#include "src/components/data/formats/sgml/scanner/tagmode.h"
#include "src/components/data/formats/sgml/scanner/refmode.h"
#include "src/components/data/formats/sgml/scanner/mdmode.h"

using namespace qor::data::sgml;

namespace
{
    std::vector<Token> ScanAll(Scanner& sc)
    {
        std::vector<Token> tokens;
        for(;;)
        {
            Token token = sc.Next();
            const bool end = token.Kind == TokenKind::EndOfInput;
            tokens.push_back(std::move(token));
            if(end) break;
        }
        return tokens;
    }

    struct NetEnablingHook : ConstraintHook
    {
        bool Accept(DelimiterRole role, ContextConstraint constraint) const override
        {
            static_cast<void>(role); static_cast<void>(constraint);
            return true;
        }
    };
}

qor_pp_test_case(scannerXmlTagWithAttributes)
{
    Scanner sc(XML_PROFILE);
    sc.PushSource(U"<root att=\"v\" flag>x/y</root>");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 4).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::TagOpen).isTrue();
    qor_pp_assert_that(t[0].Text == U"root").isTrue();
    qor_pp_assert_that(t[0].Attributes.size() == 2).isTrue();
    if(t[0].Attributes.size() == 2)
    {
        qor_pp_assert_that(t[0].Attributes[0].Name == U"att").isTrue();
        qor_pp_assert_that(t[0].Attributes[0].Spec == AttributeSpec::Literal).isTrue();
        qor_pp_assert_that(t[0].Attributes[0].Value == U"v").isTrue();
        qor_pp_assert_that(t[0].Attributes[1].Name == U"flag").isTrue();
        qor_pp_assert_that(t[0].Attributes[1].Spec == AttributeSpec::Omitted).isTrue();
    }
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"x/y").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::TagClose).isTrue();
    qor_pp_assert_that(t[2].Text == U"root").isTrue();
    qor_pp_assert_that(t[3].Kind == TokenKind::EndOfInput).isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerXmlEmptyTagAndNameCasePreserved)
{
    Scanner sc(XML_PROFILE);
    sc.PushSource(U"<BR/><br />");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 3).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::EmptyTag).isTrue();
    qor_pp_assert_that(t[0].Text == U"BR").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::EmptyTag).isTrue();
    qor_pp_assert_that(t[1].Text == U"br").isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerXmlCharacterReferences)
{
    Scanner sc(XML_PROFILE);
    sc.PushSource(U"&#65;&#x41;");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 3).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::Ref).isTrue();
    qor_pp_assert_that(t[0].RefType == RefKind::CharacterReference).isTrue();
    qor_pp_assert_that(t[0].RefSyntax == CharRefSyntax::Decimal).isTrue();
    qor_pp_assert_that(t[0].CharNumber == 65).isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Ref).isTrue();
    qor_pp_assert_that(t[1].RefType == RefKind::CharacterReference).isTrue();
    qor_pp_assert_that(t[1].RefSyntax == CharRefSyntax::Hexadecimal).isTrue();
    qor_pp_assert_that(t[1].CharNumber == 65).isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerXmlGeneralReference)
{
    Scanner sc(XML_PROFILE);
    sc.PushSource(U"&amp;x");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 3).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::Ref).isTrue();
    qor_pp_assert_that(t[0].RefType == RefKind::GeneralEntity).isTrue();
    qor_pp_assert_that(t[0].Text == U"amp").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"x").isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerXmlProcessingInstructionAndComment)
{
    Scanner sc(XML_PROFILE);
    sc.PushSource(U"<?pi d?><!-- c -->");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 3).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::PI).isTrue();
    qor_pp_assert_that(t[0].Text == U"pi d").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Comment).isTrue();
    qor_pp_assert_that(t[1].Text == U" c ").isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerXmlCdataMarkedSection)
{
    Scanner sc(XML_PROFILE);
    sc.PushSource(U"<![CDATA[a < b]]>");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 4).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::MarkedSectionOpen).isTrue();
    qor_pp_assert_that(t[0].Text == U"CDATA").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"a < b").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::MarkedSectionClose).isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerXmlDeclarationPassThrough)
{
    Scanner sc(XML_PROFILE);
    sc.PushSource(U"<!DOCTYPE html>");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 5).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::DeclOpen).isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"DOCTYPE").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[2].Text == U"html").isTrue();
    qor_pp_assert_that(t[3].Kind == TokenKind::DeclClose).isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefNameCaseAndAttributes)
{
    Scanner sc(SGMLREF);
    sc.PushSource(U"<BR CLASS=X HI>");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 2).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::TagOpen).isTrue();
    qor_pp_assert_that(t[0].Text == U"br").isTrue();
    qor_pp_assert_that(t[0].Attributes.size() == 2).isTrue();
    if(t[0].Attributes.size() == 2)
    {
        qor_pp_assert_that(t[0].Attributes[0].Name == U"class").isTrue();
        qor_pp_assert_that(t[0].Attributes[0].Spec == AttributeSpec::Name).isTrue();
        qor_pp_assert_that(t[0].Attributes[0].Value == U"X").isTrue();
        qor_pp_assert_that(t[0].Attributes[1].Name == U"hi").isTrue();
        qor_pp_assert_that(t[0].Attributes[1].Spec == AttributeSpec::Omitted).isTrue();
    }
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefDefaultAttribute)
{
    Scanner sc(SGMLREF);
    sc.PushSource(U"<a w=#FIXED \"v\">");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 2).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::TagOpen).isTrue();
    qor_pp_assert_that(t[0].Attributes.size() == 1).isTrue();
    if(t[0].Attributes.size() == 1)
    {
        qor_pp_assert_that(t[0].Attributes[0].Name == U"w").isTrue();
        qor_pp_assert_that(t[0].Attributes[0].Spec == AttributeSpec::Default).isTrue();
        qor_pp_assert_that(t[0].Attributes[0].Value == U"v").isTrue();
    }
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefEntityReferences)
{
    Scanner sc(SGMLREF);
    sc.PushSource(U"&foo;%bar");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 3).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::Ref).isTrue();
    qor_pp_assert_that(t[0].RefType == RefKind::GeneralEntity).isTrue();
    qor_pp_assert_that(t[0].Text == U"foo").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"%bar").isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefShortRefs)
{
    Scanner sc(SGMLREF);
    sc.SetShortRefsEnabled(true);
    sc.PushSource(U"a@b");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 4).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[0].Text == U"a").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Ref).isTrue();
    qor_pp_assert_that(t[1].RefType == RefKind::ShortRef).isTrue();
    qor_pp_assert_that(t[1].Text == U"@").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[2].Text == U"b").isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefMarkedSection)
{
    Scanner sc(SGMLREF);
    sc.PushSource(U"<![CDATA[cdata <x>]]>");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 4).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::MarkedSectionOpen).isTrue();
    qor_pp_assert_that(t[0].Text == U"CDATA").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"cdata <x>").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::MarkedSectionClose).isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefDeclarationPassThrough)
{
    Scanner sc(SGMLREF);
    sc.PushSource(U"<!ELEMENT a (#PCDATA)>");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 9).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::DeclOpen).isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"ELEMENT").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[2].Text == U"a").isTrue();
    qor_pp_assert_that(t[3].Kind == TokenKind::Grp).isTrue();
    qor_pp_assert_that(t[3].Role == DelimiterRole::GRPO).isTrue();
    qor_pp_assert_that(t[4].Kind == TokenKind::Grp).isTrue();
    qor_pp_assert_that(t[4].Role == DelimiterRole::RNI).isTrue();
    qor_pp_assert_that(t[5].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[5].Text == U"PCDATA").isTrue();
    qor_pp_assert_that(t[6].Kind == TokenKind::Grp).isTrue();
    qor_pp_assert_that(t[6].Role == DelimiterRole::GRPC).isTrue();
    qor_pp_assert_that(t[7].Kind == TokenKind::DeclClose).isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefDeclarationWithCommentAndLiteral)
{
    Scanner sc(SGMLREF);
    sc.PushSource(U"<!ENTITY a \"b\" -- cmt -->");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 8).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::DeclOpen).isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"ENTITY").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[2].Text == U"a").isTrue();
    qor_pp_assert_that(t[3].Kind == TokenKind::LitOpen).isTrue();
    qor_pp_assert_that(t[4].Kind == TokenKind::LitClose).isTrue();
    qor_pp_assert_that(t[4].Text == U"b").isTrue();
    qor_pp_assert_that(t[5].Kind == TokenKind::Comment).isTrue();
    qor_pp_assert_that(t[5].Text == U" cmt ").isTrue();
    qor_pp_assert_that(t[6].Kind == TokenKind::DeclClose).isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefShunnedCharacters)
{
    Scanner sc(SGMLREF);
    sc.PushSource(U"a\x01" U"b");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 4).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[0].Text == U"a").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::ShunnedChar).isTrue();
    qor_pp_assert_that(t[1].Text == U"\x01").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[2].Text == U"b").isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerSgmlRefNetTag)
{
    NetEnablingHook hook;
    Scanner sc(SGMLREF, &hook);
    sc.PushSource(U"<p>a/b");
    const std::vector<Token> t = ScanAll(sc);
    qor_pp_assert_that(t.size() == 5).isTrue();
    qor_pp_assert_that(t[0].Kind == TokenKind::TagOpen).isTrue();
    qor_pp_assert_that(t[0].Text == U"p").isTrue();
    qor_pp_assert_that(t[1].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[1].Text == U"a").isTrue();
    qor_pp_assert_that(t[2].Kind == TokenKind::NetTag).isTrue();
    qor_pp_assert_that(t[3].Kind == TokenKind::Text).isTrue();
    qor_pp_assert_that(t[3].Text == U"b").isTrue();
    qor_pp_assert_that(sc.HadError()).isFalse();
}

qor_pp_test_case(scannerMalformedTagSetsError)
{
    Scanner sc(SGMLREF);
    sc.PushSource(U"<a<b>");
    ScanAll(sc);
    qor_pp_assert_that(sc.HadError()).isTrue();
}

qor_pp_test_case(scannerUnterminatedTagSetsError)
{
    Scanner sc(XML_PROFILE);
    sc.PushSource(U"<a");
    ScanAll(sc);
    qor_pp_assert_that(sc.HadError()).isTrue();
}
