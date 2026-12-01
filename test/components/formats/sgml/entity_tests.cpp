// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/components/data/formats/sgml/config/profiles.h"
#include "src/components/data/formats/sgml/entities/contentexpand.h"
#include "src/components/data/formats/sgml/entities/entitymodel.h"
#include "src/components/data/formats/sgml/entities/paramexpand.h"
#include "src/components/data/formats/sgml/model/document.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"
#include "src/components/data/formats/sgml/scanner/tagmode.h"
#include "src/components/data/formats/sgml/scanner/refmode.h"
#include "src/components/data/formats/sgml/scanner/mdmode.h"
#include "src/components/data/formats/sgml/structure/builder.h"

using namespace qor::data::sgml;

namespace
{
    bool ParseWithEntities(const std::u32string& text, const ConcreteSyntax& config,
        const GeneralEntityTable& entities, Document& doc, Diagnostic& diag)
    {
        StructureBuilder p(config, nullptr, nullptr, &entities);
        Scanner sc(config, &p.Hook());
        sc.PushSource(text);
        const bool ok = p.Parse(sc, doc);
        diag = p.GetDiagnostic();
        return ok;
    }

    std::u32string AllText(const Element& element)
    {
        std::u32string out;
        for(const Node& node : element.Children)
        {
            if(node.Kind == NodeKind::Text) out += node.Text;
        }
        return out;
    }

    const Element* FirstChildElement(const Element& parent)
    {
        for(const Node& node : parent.Children)
        {
            if(node.Kind == NodeKind::Element) return node.Element.get();
        }
        return nullptr;
    }

    EntityRecord MakeEntity(const std::u32string& name, const std::u32string& text,
        EntityForm form = EntityForm::LiteralText)
    {
        EntityRecord record;
        record.Name = name;
        record.Kind = EntityKind::General;
        record.Form = form;
        record.Text = text;
        return record;
    }
}

qor_pp_test_case(entityGeneralWithMarkup)
{
    GeneralEntityTable entities;
    entities.Add(MakeEntity(U"bold", U"<b>hi</b>"));
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseWithEntities(U"<p>&bold;</p>", XML_PROFILE, entities, doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        const Element* b = FirstChildElement(*root);
        qor_pp_assert_that(b != nullptr).isTrue();
        if(b != nullptr)
        {
            qor_pp_assert_that(b->GI == U"b").isTrue();
            qor_pp_assert_that(AllText(*b) == U"hi").isTrue();
        }
    }
}

qor_pp_test_case(entityCdataStaysText)
{
    GeneralEntityTable entities;
    entities.Add(MakeEntity(U"amp", U"&", EntityForm::LiteralText));
    entities.Add(MakeEntity(U"lt", U"<", EntityForm::CData));
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseWithEntities(U"<p>&amp;</p>", XML_PROFILE, entities, doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->Children.size() == 1).isTrue();
        if(!root->Children.empty())
        {
            qor_pp_assert_that(root->Children[0].Kind == NodeKind::Text).isTrue();
            qor_pp_assert_that(root->Children[0].Text == U"&").isTrue();
        }
    }
}

qor_pp_test_case(entitySdataMarkupStaysText)
{
    GeneralEntityTable entities;
    entities.Add(MakeEntity(U"tag", U"<b>", EntityForm::SData));
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseWithEntities(U"<p>&tag;</p>", XML_PROFILE, entities, doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->Children.size() == 1).isTrue();
        if(!root->Children.empty())
        {
            qor_pp_assert_that(root->Children[0].Kind == NodeKind::Text).isTrue();
            qor_pp_assert_that(root->Children[0].Text == U"<b>").isTrue();
        }
    }
}

qor_pp_test_case(entityDefaultReference)
{
    GeneralEntityTable entities;
    entities.Add(MakeEntity(U"#DEFAULT", U"DEF"));
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseWithEntities(U"<p>&;</p>", XML_PROFILE, entities, doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(AllText(*root) == U"DEF").isTrue();
    }
}

qor_pp_test_case(entityCharacterReferences)
{
    GeneralEntityTable entities;
    ConcreteSyntax config = XML_PROFILE;
    config.Quantities.Values[static_cast<std::size_t>(Quantity::NAMELEN)] = 16;
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseWithEntities(U"<p>&#65;&#x42;&#RE;</p>", config, entities, doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(AllText(*root) == U"AB\r").isTrue();
    }
}

qor_pp_test_case(entityDeclaredBeforeUse)
{
    GeneralEntityTable entities;
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseWithEntities(U"<p>&nope;</p>", XML_PROFILE, entities, doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "undefined entity reference").isTrue();
}

qor_pp_test_case(entityRedefinitionIgnored)
{
    GeneralEntityTable entities;
    entities.Add(MakeEntity(U"x", U"first"));
    entities.Add(MakeEntity(U"x", U"second"));
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseWithEntities(U"<p>&x;</p>", XML_PROFILE, entities, doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(AllText(*root) == U"first").isTrue();
    }
}

qor_pp_test_case(entityNestingLimit)
{
    ConcreteSyntax config = XML_PROFILE;
    config.Quantities.Values[static_cast<std::size_t>(Quantity::ENTLVL)] = 8;
    GeneralEntityTable entities;
    entities.Add(MakeEntity(U"a", U"&a;"));
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseWithEntities(U"<p>&a;</p>", config, entities, doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "entity nesting limit exceeded").isTrue();
}

qor_pp_test_case(entityShortrefExpansion)
{
    ConcreteSyntax config = SGMLREF;
    config.ShortRefs = MakeShortRefSet({ "%", "&" });
    GeneralEntityTable entities;
    entities.Add(MakeEntity(U"amp", U"&"));
    entities.Add(MakeEntity(U"entity", U"ENT"));
    ShortrefMap map;
    map.Name = U"m";
    map.Mappings.push_back(ShortrefMapping{ U"&", U"amp" });
    map.Mappings.push_back(ShortrefMapping{ U"%", U"entity" });
    ShortrefMapSet maps;
    maps.Add(map);
    UseMapTable useMaps;
        useMaps.Add(U"p", U"m");

        StructureBuilder p(config, nullptr, nullptr, &entities, &useMaps, &maps);
        Scanner sc(config, &p.Hook());
        sc.PushSource(U"<p>a%b</p>");
        sc.SetShortRefsEnabled(true);
    Document doc;
    const bool ok = p.Parse(sc, doc);
    qor_pp_assert_that(ok).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(AllText(*root) == U"aENTb").isTrue();
    }
}

qor_pp_test_case(entityShortrefSrscReset)
{
    ConcreteSyntax config = SGMLREF;
    config.ShortRefs = MakeShortRefSet({ "%", "&" });
    GeneralEntityTable entities;
    entities.Add(MakeEntity(U"amp", U"&"));
    entities.Add(MakeEntity(U"entity", U"X%Y"));
    ShortrefMap map;
    map.Name = U"m";
    map.Mappings.push_back(ShortrefMapping{ U"&", U"amp" });
    map.Mappings.push_back(ShortrefMapping{ U"%", U"entity" });
    ShortrefMapSet maps;
    maps.Add(map);
    UseMapTable useMaps;
        useMaps.Add(U"p", U"m");

        StructureBuilder p(config, nullptr, nullptr, &entities, &useMaps, &maps);
        Scanner sc(config, &p.Hook());
        sc.PushSource(U"<p>%</p>");
        sc.SetShortRefsEnabled(true);
    Document doc;
    const bool ok = p.Parse(sc, doc);
    qor_pp_assert_that(ok).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(AllText(*root) == U"X%Y").isTrue();
    }
}

qor_pp_test_case(entityParameterSplice)
{
    ParameterEntityTable entities;
    EntityRecord record;
    record.Name = U"att";
    record.Kind = EntityKind::Parameter;
    record.Form = EntityForm::LiteralText;
    record.Text = U"ATTLIST el x CDATA #REQUIRED";
    entities.Add(record);

    std::vector<Token> tokens;
    Token ref;
    ref.Kind = TokenKind::Ref;
    ref.Role = DelimiterRole::PERO;
    ref.RefType = RefKind::ParameterEntity;
    ref.Text = U"att";
    tokens.push_back(ref);
    ParameterExpander expander(SGMLREF, entities);
    std::string error;
    qor_pp_assert_that(expander.Expand(tokens, error)).isTrue();

    bool sawText = false;
    for(const Token& token : tokens)
    {
        if(token.Kind == TokenKind::Text && token.Text.find(U"ATTLIST") != std::u32string::npos) sawText = true;
        qor_pp_assert_that(token.Kind != TokenKind::Ref || token.RefType != RefKind::ParameterEntity).isTrue();
    }
    qor_pp_assert_that(sawText).isTrue();
}

qor_pp_test_case(entityParameterConstraint3)
{
    ParameterEntityTable entities;
    EntityRecord record;
    record.Name = U"bad";
    record.Kind = EntityKind::Parameter;
    record.Form = EntityForm::LiteralText;
    record.Text = U"<!ENTITY foo \"bar\">";
    entities.Add(record);

    std::vector<Token> tokens;
    Token ref;
    ref.Kind = TokenKind::Ref;
    ref.Role = DelimiterRole::PERO;
    ref.RefType = RefKind::ParameterEntity;
    ref.Text = U"bad";
    tokens.push_back(ref);
    ParameterExpander expander(SGMLREF, entities);
    std::string error;
    qor_pp_assert_that(expander.Expand(tokens, error)).isTrue();
    qor_pp_assert_that(tokens.size() > 1).isTrue();
    std::size_t declOpen = 0;
    std::size_t declClose = 0;
    for(const Token& token : tokens)
    {
        if(token.Kind == TokenKind::DeclOpen) ++declOpen;
        if(token.Kind == TokenKind::DeclClose) ++declClose;
    }
    qor_pp_assert_that(declOpen == 1).isTrue();
    qor_pp_assert_that(declClose == 1).isTrue();
}

qor_pp_test_case(entityParameterConstraint3Violation)
{
    ParameterEntityTable entities;
    EntityRecord record;
    record.Name = U"tail";
    record.Kind = EntityKind::Parameter;
    record.Form = EntityForm::LiteralText;
    record.Text = U">";
    entities.Add(record);

    std::vector<Token> tokens;
    Token ref;
    ref.Kind = TokenKind::Ref;
    ref.Role = DelimiterRole::PERO;
    ref.RefType = RefKind::ParameterEntity;
    ref.Text = U"tail";
    tokens.push_back(ref);
    ParameterExpander expander(SGMLREF, entities);
    std::string error;
    qor_pp_assert_that(expander.Expand(tokens, error)).isFalse();
    qor_pp_assert_that(error == "parameter entity expansion crosses declaration boundary").isTrue();
}

qor_pp_test_case(entityParameterUndefined)
{
    ParameterEntityTable entities;
    std::vector<Token> tokens;
    Token ref;
    ref.Kind = TokenKind::Ref;
    ref.Role = DelimiterRole::PERO;
    ref.RefType = RefKind::ParameterEntity;
    ref.Text = U"missing";
    tokens.push_back(ref);
    ParameterExpander expander(SGMLREF, entities);
    std::string error;
    qor_pp_assert_that(expander.Expand(tokens, error)).isFalse();
    qor_pp_assert_that(error == "undefined parameter entity reference").isTrue();
}
