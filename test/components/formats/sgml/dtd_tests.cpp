// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/components/data/formats/sgml/config/profiles.h"
#include "src/components/data/formats/sgml/dtd/prolog.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"
#include "src/components/data/formats/sgml/scanner/tagmode.h"
#include "src/components/data/formats/sgml/scanner/refmode.h"
#include "src/components/data/formats/sgml/scanner/mdmode.h"

using namespace qor::data::sgml;

namespace
{
    bool ParseDtd(const std::u32string& text, const ConcreteSyntax& config, bool xmlSubset, Dtd& dtd, std::string& error)
    {
        Scanner sc(config);
        sc.PushSource(text);
        PrologParser prolog(config, xmlSubset, dtd);
        return prolog.Parse(sc, error);
    }

    const ElementDecl* FindElementDecl(const Dtd& dtd, const char32_t* gi)
    {
        return dtd.FindElement(gi);
    }
}

qor_pp_test_case(dtdElementMixedContentWithExceptions)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE book [ <!ELEMENT body ((#PCDATA | p)*) - (note) + (ref)> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(ok).isTrue();
    const ElementDecl* body = FindElementDecl(dtd, U"body");
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body == nullptr) return;
    qor_pp_assert_that(body->Content == ElementDecl::DeclContent::Model).isTrue();
    qor_pp_assert_that(body->Model.Kind == ModelNode::Kind::Group).isTrue();
    qor_pp_assert_that(body->Model.Children.size() == 1).isTrue();
    if(body->Model.Children.empty()) return;
    const ModelNode& inner = body->Model.Children[0];
    qor_pp_assert_that(inner.Kind == ModelNode::Kind::Group).isTrue();
    qor_pp_assert_that(inner.Conn == Connector::Or).isTrue();
    qor_pp_assert_that(inner.Occ == Occurrence::Rep).isTrue();
    qor_pp_assert_that(body->HasExclusions).isTrue();
    qor_pp_assert_that(body->Exclusions.Names.size() == 1 && body->Exclusions.Names[0] == U"note").isTrue();
    qor_pp_assert_that(body->HasInclusions).isTrue();
    qor_pp_assert_that(body->Inclusions.Names.size() == 1 && body->Inclusions.Names[0] == U"ref").isTrue();
    qor_pp_assert_that(dtd.DocType.Name == U"book").isTrue();
}

qor_pp_test_case(dtdRankedNameGroup)
{
    ConcreteSyntax config = SGMLREF;
    config.Features.Rank = true;
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!ELEMENT (x|y) 1 (#PCDATA)> ]>", config, false, dtd, error);
    qor_pp_assert_that(ok).isTrue();
    const ElementDecl* x = FindElementDecl(dtd, U"x");
    qor_pp_assert_that(x != nullptr).isTrue();
    if(x == nullptr) return;
    qor_pp_assert_that(x->IsRanked).isTrue();
    qor_pp_assert_that(x->Rank == 1).isTrue();
}

qor_pp_test_case(dtdAttlistDefaultsAndNotation)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!NOTATION gif SYSTEM \"gif\"> "
        U"<!ATTLIST book title CDATA #REQUIRED author CDATA #IMPLIED> "
        U"<!ATTLIST fig format NOTATION (gif) #FIXED \"gif\"> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(ok).isTrue();
    const std::vector<AttributeDecl>* book = dtd.FindAttributes(U"book");
    qor_pp_assert_that(book != nullptr).isTrue();
    if(book != nullptr)
    {
        qor_pp_assert_that(book->size() == 2).isTrue();
        if(book->size() == 2)
        {
            qor_pp_assert_that((*book)[0].Name == U"title" && (*book)[0].Default == AttrDefault::Required).isTrue();
            qor_pp_assert_that((*book)[1].Name == U"author" && (*book)[1].Default == AttrDefault::Implied).isTrue();
        }
    }
    const std::vector<AttributeDecl>* fig = dtd.FindAttributes(U"fig");
    qor_pp_assert_that(fig != nullptr).isTrue();
    if(fig != nullptr && !fig->empty())
    {
        const AttributeDecl& format = fig->at(0);
        qor_pp_assert_that(format.Type == DeclValueType::Notation).isTrue();
        qor_pp_assert_that(format.Default == AttrDefault::Fixed).isTrue();
        qor_pp_assert_that(format.FixedValue == U"gif").isTrue();
        qor_pp_assert_that(format.Notations.Names.size() == 1 && format.Notations.Names[0] == U"gif").isTrue();
    }
    qor_pp_assert_that(dtd.FindNotation(U"gif") != nullptr).isTrue();
}

qor_pp_test_case(dtdAttlistNameTokenGroupAndBareDefault)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!ATTLIST para align (left|right|center) \"left\"> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(ok).isTrue();
    const std::vector<AttributeDecl>* para = dtd.FindAttributes(U"para");
    qor_pp_assert_that(para != nullptr).isTrue();
    if(para == nullptr || para->empty()) return;
    const AttributeDecl& align = para->at(0);
    qor_pp_assert_that(align.Type == DeclValueType::NameTokenGroup).isTrue();
    qor_pp_assert_that(align.Tokens.Names.size() == 3).isTrue();
    qor_pp_assert_that(align.Default == AttrDefault::Value).isTrue();
    qor_pp_assert_that(align.FixedValue == U"left").isTrue();
}

qor_pp_test_case(dtdEntityForms)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!NOTATION gif SYSTEM \"gif\"> "
        U"<!ENTITY % pe \"replacement text\"> "
        U"<!ENTITY copy \"(c)\"> "
        U"<!ENTITY lt CDATA \"<\"> "
        U"<!ENTITY amp SDATA \"&amp;\"> "
        U"<!ENTITY logo SYSTEM \"logo.gif\" NDATA gif> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(ok).isTrue();
    const EntityRecord* pe = dtd.ParameterEntities.Find(U"pe");
    qor_pp_assert_that(pe != nullptr && pe->Text == U"replacement text").isTrue();
    const EntityRecord* copy = dtd.Entities.Find(U"copy");
    qor_pp_assert_that(copy != nullptr && copy->Form == EntityForm::LiteralText).isTrue();
    const EntityRecord* lt = dtd.Entities.Find(U"lt");
    qor_pp_assert_that(lt != nullptr && lt->Form == EntityForm::CData && lt->Text == U"<").isTrue();
    const EntityRecord* amp = dtd.Entities.Find(U"amp");
    qor_pp_assert_that(amp != nullptr && amp->Form == EntityForm::SData).isTrue();
    const EntityRecord* logo = dtd.Entities.Find(U"logo");
    qor_pp_assert_that(logo != nullptr).isTrue();
    if(logo != nullptr)
    {
        qor_pp_assert_that(logo->Form == EntityForm::External).isTrue();
        qor_pp_assert_that(logo->Type == EntityType::NData).isTrue();
        qor_pp_assert_that(logo->Notation == U"gif").isTrue();
        qor_pp_assert_that(logo->External.SystemId == U"logo.gif").isTrue();
    }
}

qor_pp_test_case(dtdParameterEntitySplice)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!ENTITY % elems \"ELEMENT p (#PCDATA)\"> <!%elems;> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(ok).isTrue();
    qor_pp_assert_that(FindElementDecl(dtd, U"p") != nullptr).isTrue();
}

qor_pp_test_case(dtdShortrefAndUsemap)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!SHORTREF m1 \"&\" amp \"(c)\" copy> <!USEMAP m1 p> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(ok).isTrue();
    const ShortrefMap* map = dtd.ShortrefMaps.Find(U"m1");
    qor_pp_assert_that(map != nullptr).isTrue();
    if(map != nullptr)
    {
        qor_pp_assert_that(map->Mappings.size() == 2).isTrue();
        if(map->Mappings.size() == 2)
        {
            qor_pp_assert_that(map->Mappings[0].Delimiter == U"&" && map->Mappings[0].EntityName == U"amp").isTrue();
        }
    }
    const std::u32string* use = dtd.UseMaps.Find(U"p");
    qor_pp_assert_that(use != nullptr && *use == U"m1").isTrue();
}

qor_pp_test_case(dtdMultipleAttlistsForOneElement)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!ATTLIST para x CDATA #IMPLIED> <!ATTLIST para y CDATA #REQUIRED> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(ok).isTrue();
    const std::vector<AttributeDecl>* para = dtd.FindAttributes(U"para");
    qor_pp_assert_that(para != nullptr && para->size() == 2).isTrue();
}

qor_pp_test_case(dtdUndeclaredNotationRejected)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!ATTLIST fig format NOTATION (gif) #IMPLIED> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(!ok).isTrue();
}

qor_pp_test_case(dtdCapacityOverflowRejected)
{
    ConcreteSyntax config = SGMLREF;
    config.Capacities.Values[static_cast<std::size_t>(Capacity::ELEMCAP)] = 1;
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!ELEMENT a (#PCDATA)> <!ELEMENT b (#PCDATA)> ]>",
        config, false, dtd, error);
    qor_pp_assert_that(!ok).isTrue();
}

qor_pp_test_case(dtdXmlSubsetRejectsNutoken)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!ATTLIST a b NUTOKEN #IMPLIED> ]>",
        XML_PROFILE, true, dtd, error);
    qor_pp_assert_that(!ok).isTrue();
}

qor_pp_test_case(dtdXmlSubsetRejectsShortref)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!SHORTREF m \"&\" amp> ]>",
        XML_PROFILE, true, dtd, error);
    qor_pp_assert_that(!ok).isTrue();
}

qor_pp_test_case(dtdDuplicateElementRejected)
{
    Dtd dtd;
    std::string error;
    const bool ok = ParseDtd(U"<!DOCTYPE doc [ <!ELEMENT a (#PCDATA)> <!ELEMENT a (#PCDATA)> ]>",
        SGMLREF, false, dtd, error);
    qor_pp_assert_that(!ok).isTrue();
}
