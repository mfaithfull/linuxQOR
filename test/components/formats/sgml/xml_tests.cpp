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
#include "src/components/data/formats/sgml/structure/builder.h"

using namespace qor::data::sgml;

namespace
{
    bool ParseXml(const std::u32string& text, Document& doc, Diagnostic& diag)
    {
        StructureBuilder p(XML_PROFILE);
        Scanner sc(XML_PROFILE, &p.Hook());
        sc.PushSource(text);
        const bool ok = p.Parse(sc, doc);
        diag = p.GetDiagnostic();
        return ok;
    }

    const Element* ChildElement(const Element& parent, std::size_t index)
    {
        std::size_t seen = 0;
        for(const Node& node : parent.Children)
        {
            if(node.Kind == NodeKind::Element)
            {
                if(seen == index) return node.Element.get();
                ++seen;
            }
        }
        return nullptr;
    }
}

qor_pp_test_case(xmlNestedElements)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a x=\"1\"><b>hello</b></a>", doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->GI == U"a").isTrue();
        qor_pp_assert_that(root->Attributes.size() == 1).isTrue();
        if(!root->Attributes.empty())
        {
            qor_pp_assert_that(root->Attributes[0].Name == U"x").isTrue();
            qor_pp_assert_that(root->Attributes[0].Value == U"1").isTrue();
        }
        const Element* b = ChildElement(*root, 0);
        qor_pp_assert_that(b != nullptr).isTrue();
        if(b != nullptr)
        {
            qor_pp_assert_that(b->GI == U"b").isTrue();
            qor_pp_assert_that(b->Children.size() == 1).isTrue();
            if(!b->Children.empty())
            {
                qor_pp_assert_that(b->Children[0].Kind == NodeKind::Text).isTrue();
                qor_pp_assert_that(b->Children[0].Text == U"hello").isTrue();
            }
        }
    }
}

qor_pp_test_case(xmlAttributeValuesNormalized)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a q=\"&amp;\" s='it&apos;s'/>", doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->Attributes.size() == 2).isTrue();
        if(root->Attributes.size() == 2)
        {
            qor_pp_assert_that(root->Attributes[0].Name == U"q").isTrue();
            qor_pp_assert_that(root->Attributes[0].Value == U"&").isTrue();
            qor_pp_assert_that(root->Attributes[0].RawSpan == U"&amp;").isTrue();
            qor_pp_assert_that(root->Attributes[1].Name == U"s").isTrue();
            qor_pp_assert_that(root->Attributes[1].Value == U"it's").isTrue();
        }
    }
}

qor_pp_test_case(xmlCdataSection)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a><![CDATA[<b>&not</b>]]></a>", doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->Children.size() == 1).isTrue();
        if(!root->Children.empty())
        {
            qor_pp_assert_that(root->Children[0].Kind == NodeKind::Text).isTrue();
            qor_pp_assert_that(root->Children[0].Text == U"<b>&not</b>").isTrue();
        }
    }
}

qor_pp_test_case(xmlCommentAndProcessingInstruction)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a><!-- c --><?pi d?></a>", doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->Children.size() == 2).isTrue();
        if(root->Children.size() == 2)
        {
            qor_pp_assert_that(root->Children[0].Kind == NodeKind::Comment).isTrue();
            qor_pp_assert_that(root->Children[0].Text == U" c ").isTrue();
            qor_pp_assert_that(root->Children[1].Kind == NodeKind::PI).isTrue();
            qor_pp_assert_that(root->Children[1].Text == U"pi d").isTrue();
        }
    }
}

qor_pp_test_case(xmlPredefinedEntities)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a>&amp;&lt;&gt;&quot;&apos;</a>", doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->Children.size() == 1).isTrue();
        if(!root->Children.empty())
        {
            qor_pp_assert_that(root->Children[0].Kind == NodeKind::Text).isTrue();
            qor_pp_assert_that(root->Children[0].Text == U"&<>\"'").isTrue();
        }
    }
}

qor_pp_test_case(xmlCharacterReferences)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a>&#65;&#x41;&#x263A;</a>", doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        qor_pp_assert_that(root->Children.size() == 1).isTrue();
        if(!root->Children.empty())
        {
            qor_pp_assert_that(root->Children[0].Kind == NodeKind::Text).isTrue();
            qor_pp_assert_that(root->Children[0].Text == U"AA\x263A").isTrue();
        }
    }
}

qor_pp_test_case(xmlDeclarationRecorded)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?><a/>", doc, diag)).isTrue();
    qor_pp_assert_that(doc.HasDeclaration).isTrue();
    qor_pp_assert_that(doc.Declaration.Version == U"1.0").isTrue();
    qor_pp_assert_that(doc.Declaration.Encoding == U"UTF-8").isTrue();
    qor_pp_assert_that(doc.Declaration.Standalone == U"yes").isTrue();
    qor_pp_assert_that(doc.Children.size() == 1).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr) qor_pp_assert_that(root->GI == U"a").isTrue();
}

qor_pp_test_case(xmlEmptyElementTags)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a><b/><c x=\"1\"/></a>", doc, diag)).isTrue();
    const Element* root = doc.Root();
    qor_pp_assert_that(root != nullptr).isTrue();
    if(root != nullptr)
    {
        const Element* b = ChildElement(*root, 0);
        const Element* c = ChildElement(*root, 1);
        qor_pp_assert_that(b != nullptr && b->GI == U"b" && b->Children.empty()).isTrue();
        qor_pp_assert_that(c != nullptr && c->GI == U"c" && c->Attributes.size() == 1).isTrue();
    }
}

qor_pp_test_case(xmlPrologNodesBeforeRoot)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<?xml version=\"1.0\"?><!-- c --><?pi?><a/>", doc, diag)).isTrue();
    qor_pp_assert_that(doc.HasDeclaration).isTrue();
    qor_pp_assert_that(doc.Children.size() == 3).isTrue();
    if(doc.Children.size() == 3)
    {
        qor_pp_assert_that(doc.Children[0].Kind == NodeKind::Comment).isTrue();
        qor_pp_assert_that(doc.Children[1].Kind == NodeKind::PI).isTrue();
        qor_pp_assert_that(doc.Children[2].Kind == NodeKind::Element).isTrue();
    }
}

qor_pp_test_case(xmlMismatchedEndTagFails)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a></b></a>", doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "mismatched end tag").isTrue();
}

qor_pp_test_case(xmlMultipleRootsFail)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a/><b/>", doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "content after root element").isTrue();
}

qor_pp_test_case(xmlDuplicateAttributesFail)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a x=\"1\" x=\"2\"/>", doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "duplicate attribute name").isTrue();
}

qor_pp_test_case(xmlUndefinedEntityFails)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a>&foo;</a>", doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "undefined entity reference").isTrue();
}

qor_pp_test_case(xmlUnterminatedConstructFails)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a>", doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "unclosed element").isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseXml(U"<a", doc2, diag2)).isFalse();
}

qor_pp_test_case(xmlTextAfterRootFails)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseXml(U"<a/>oops", doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "content after root element").isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseXml(U"<a/> ", doc2, diag2)).isTrue();
}
