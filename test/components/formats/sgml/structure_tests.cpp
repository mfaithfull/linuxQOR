// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "src/qor/tdd/tdd.h"
#include "src/components/data/formats/sgml/config/profiles.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/model/document.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"
#include "src/components/data/formats/sgml/scanner/tagmode.h"
#include "src/components/data/formats/sgml/scanner/refmode.h"
#include "src/components/data/formats/sgml/scanner/mdmode.h"
#include "src/components/data/formats/sgml/structure/builder.h"
#include "src/components/data/formats/sgml/structure/inference.h"
#include "src/components/data/formats/sgml/validate/contentmodel.h"
#include "src/components/data/formats/sgml/validate/validity.h"

using namespace qor::data::sgml;

namespace
{
    ConcreteSyntax MinimizedConfig()
    {
        ConcreteSyntax cfg = SGMLREF;
        cfg.Features.OmitTag = true;
        cfg.Features.ShortTag = true;
        return cfg;
    }

    ModelNode Pcdata()
    {
        ModelNode n;
        n.Kind = ModelNode::Kind::Pcdata;
        return n;
    }

    ModelNode Elem(const std::u32string& name, Occurrence occ = Occurrence::None)
    {
        ModelNode n;
        n.Kind = ModelNode::Kind::Element;
        n.Name = name;
        n.Occ = occ;
        return n;
    }

    ModelNode Group(Connector conn, std::vector<ModelNode> kids, Occurrence occ = Occurrence::None)
    {
        ModelNode n;
        n.Kind = ModelNode::Kind::Group;
        n.Conn = conn;
        n.Children = std::move(kids);
        n.Occ = occ;
        return n;
    }

    ElementDecl Decl(const std::u32string& gi, ModelNode model)
    {
        ElementDecl d;
        d.Gi = gi;
        d.Content = ElementDecl::DeclContent::Model;
        d.Model = std::move(model);
        return d;
    }

    bool ParseInstance(const ConcreteSyntax& cfg, const Dtd& dtd, const std::u32string& text,
        Document& doc, Diagnostic& diag)
    {
        OmitTagInference inference(cfg);
        StructureBuilder b(cfg, &dtd, &inference);
        Scanner sc(cfg, &b.Hook());
        sc.PushSource(text);
        const bool ok = b.Parse(sc, doc);
        diag = b.GetDiagnostic();
        return ok;
    }

    bool ParseNoDtd(const ConcreteSyntax& cfg, const std::u32string& text, Document& doc, Diagnostic& diag)
    {
        StructureBuilder b(cfg, nullptr, nullptr);
        Scanner sc(cfg, &b.Hook());
        sc.PushSource(text);
        const bool ok = b.Parse(sc, doc);
        diag = b.GetDiagnostic();
        return ok;
    }

    std::shared_ptr<Element> MakeElem(const std::u32string& gi,
        std::vector<std::pair<std::u32string, std::u32string>> attrs = {},
        std::vector<std::shared_ptr<Element>> kids = {})
    {
        auto el = std::make_shared<Element>();
        el->GI = gi;
        for(const auto& a : attrs)
        {
            DocumentAttribute da;
            da.Name = a.first;
            da.Value = a.second;
            el->Attributes.push_back(std::move(da));
        }
        for(auto& k : kids)
        {
            Node n;
            n.Kind = NodeKind::Element;
            n.Element = std::move(k);
            el->Children.push_back(std::move(n));
        }
        return el;
    }

    Document MakeDoc(std::shared_ptr<Element> root)
    {
        Document doc;
        Node n;
        n.Kind = NodeKind::Element;
        n.Element = std::move(root);
        doc.Children.push_back(std::move(n));
        return doc;
    }
}

qor_pp_test_case(structOmitTagImplicitEnd)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    ElementDecl p = Decl(U"p", Pcdata());
    p.HasOmit = true;
    p.EndOmissible = true;
    dtd.Elements.push_back(p);

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseInstance(MinimizedConfig(), dtd, U"<body><p>one<p>two</body>", doc, diag)).isTrue();
    const Element* body = doc.Root();
    qor_pp_assert_that(body != nullptr && body->GI == U"body").isTrue();
    if(body != nullptr)
    {
        std::size_t pCount = 0;
        for(const Node& n : body->Children) if(n.Kind == NodeKind::Element) ++pCount;
        qor_pp_assert_that(pCount == 2).isTrue();
    }
}

qor_pp_test_case(structOmitTagImplicitStart)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Plus) })));
    ElementDecl p = Decl(U"p", Pcdata());
    p.HasOmit = true;
    p.StartOmissible = true;
    p.EndOmissible = true;
    dtd.Elements.push_back(p);

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseInstance(MinimizedConfig(), dtd, U"<body>hello</body>", doc, diag)).isTrue();
    const Element* body = doc.Root();
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body != nullptr)
    {
        const Element* first = nullptr;
        for(const Node& n : body->Children) if(n.Kind == NodeKind::Element) { first = n.Element.get(); break; }
        qor_pp_assert_that(first != nullptr && first->GI == U"p").isTrue();
    }
}

qor_pp_test_case(structNetEnablingNullEnd)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    ElementDecl p = Decl(U"p", Pcdata());
    p.HasOmit = true;
    p.EndOmissible = true;
    dtd.Elements.push_back(p);

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseInstance(MinimizedConfig(), dtd, U"<body><p/hi/</body>", doc, diag)).isTrue();
    const Element* body = doc.Root();
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body != nullptr)
    {
        std::size_t pCount = 0;
        for(const Node& n : body->Children) if(n.Kind == NodeKind::Element) ++pCount;
        qor_pp_assert_that(pCount == 1).isTrue();
    }
}

qor_pp_test_case(structEmptyStartTag)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    dtd.Elements.push_back(Decl(U"p", Group(Connector::Seq, { Elem(U"p", Occurrence::Opt), Pcdata() })));

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseInstance(MinimizedConfig(), dtd, U"<body><p>a<>b</p></p></body>", doc, diag)).isTrue();
    const Element* body = doc.Root();
    qor_pp_assert_that(body != nullptr).isTrue();
    if(body != nullptr)
    {
        const Element* outer = nullptr;
        for(const Node& n : body->Children) if(n.Kind == NodeKind::Element) { outer = n.Element.get(); break; }
        qor_pp_assert_that(outer != nullptr && outer->GI == U"p").isTrue();
        if(outer != nullptr)
        {
            const Element* inner = nullptr;
            for(const Node& n : outer->Children) if(n.Kind == NodeKind::Element) { inner = n.Element.get(); break; }
            qor_pp_assert_that(inner != nullptr && inner->GI == U"p").isTrue();
        }
    }
}

qor_pp_test_case(structCdataDeclaredContent)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"x", Occurrence::Opt), Pcdata() })));
    ElementDecl x;
    x.Gi = U"x";
    x.Content = ElementDecl::DeclContent::CData;
    dtd.Elements.push_back(x);

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseInstance(MinimizedConfig(), dtd, U"<body><x>a<b>c</x></body>", doc, diag)).isTrue();
    const Element* body = doc.Root();
    if(body != nullptr)
    {
        const Element* xEl = nullptr;
        for(const Node& n : body->Children) if(n.Kind == NodeKind::Element) { xEl = n.Element.get(); break; }
        qor_pp_assert_that(xEl != nullptr).isTrue();
        if(xEl != nullptr)
        {
            std::u32string text;
            for(const Node& n : xEl->Children) if(n.Kind == NodeKind::Text) text += n.Text;
            qor_pp_assert_that(text == U"a<b>c").isTrue();
        }
    }
}

qor_pp_test_case(structEmptyDeclaredContentRejectsText)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"z", Occurrence::Opt), Pcdata() })));
    ElementDecl z;
    z.Gi = U"z";
    z.Content = ElementDecl::DeclContent::Empty;
    dtd.Elements.push_back(z);

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseInstance(MinimizedConfig(), dtd, U"<body><z>t</z></body>", doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "content in EMPTY element").isTrue();
}

qor_pp_test_case(structContentModelSeqOrAndOccurrence)
{
    ContentModelMatcher seq(Group(Connector::Seq, {
        Elem(U"a"),
        Group(Connector::Or, { Elem(U"b"), Elem(U"c") }),
        Elem(U"d", Occurrence::Opt)
    }));
    qor_pp_assert_that(seq.Accept(U"a")).isTrue();
    qor_pp_assert_that(seq.Accept(U"c")).isTrue();
    qor_pp_assert_that(!seq.Accept(U"b")).isTrue();
    qor_pp_assert_that(seq.CanAccept(U"d")).isTrue();
    qor_pp_assert_that(seq.CanFinish()).isTrue();
    qor_pp_assert_that(!seq.Accept(U"z")).isTrue();

    ContentModelMatcher rep(Group(Connector::Seq, { Elem(U"a", Occurrence::Rep), Elem(U"b") }));
    qor_pp_assert_that(rep.Accept(U"a")).isTrue();
    qor_pp_assert_that(rep.Accept(U"a")).isTrue();
    qor_pp_assert_that(rep.Accept(U"b")).isTrue();
    qor_pp_assert_that(rep.CanFinish()).isTrue();

    ContentModelMatcher andg(Group(Connector::And, { Elem(U"a"), Elem(U"b"), Elem(U"c") }));
    qor_pp_assert_that(andg.Accept(U"b")).isTrue();
    qor_pp_assert_that(andg.Accept(U"a")).isTrue();
    qor_pp_assert_that(andg.CanFinish()).isFalse();
    qor_pp_assert_that(andg.Accept(U"c")).isTrue();
    qor_pp_assert_that(andg.CanFinish()).isTrue();
}

qor_pp_test_case(structValidityUndeclaredAndAtts)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    dtd.Elements.push_back(Decl(U"p", Pcdata()));

    Document doc = MakeDoc(MakeElem(U"body", {}, { MakeElem(U"span") }));
    Diagnostic diag;
    qor_pp_assert_that(ValidateDocument(doc, dtd, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "undeclared element type").isTrue();

    Document doc2 = MakeDoc(MakeElem(U"body", {}, { MakeElem(U"p", { { U"x", U"1" } }) }));
    qor_pp_assert_that(ValidateDocument(doc2, dtd, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "attribute with no associated ATTLIST").isTrue();
}

qor_pp_test_case(structValidityRequiredFixedDuplicateId)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    dtd.Elements.push_back(Decl(U"p", Pcdata()));
    AttributeDecl req;
    req.Name = U"id";
    req.Type = DeclValueType::Id;
    req.Default = AttrDefault::Required;
    dtd.Attributes[U"p"].push_back(req);
    AttributeDecl fix;
    fix.Name = U"kind";
    fix.Type = DeclValueType::CData;
    fix.Default = AttrDefault::Fixed;
    fix.FixedValue = U"note";
    dtd.Attributes[U"p"].push_back(fix);

    Document missing = MakeDoc(MakeElem(U"body", {}, { MakeElem(U"p") }));
    Diagnostic diag;
    qor_pp_assert_that(ValidateDocument(missing, dtd, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "missing REQUIRED attribute").isTrue();

    Document badfix = MakeDoc(MakeElem(U"body", {}, { MakeElem(U"p", { { U"id", U"a1" }, { U"kind", U"other" } }) }));
    qor_pp_assert_that(ValidateDocument(badfix, dtd, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "FIXED attribute value mismatch").isTrue();

    Document dup = MakeDoc(MakeElem(U"body", {}, {
        MakeElem(U"p", { { U"id", U"a1" }, { U"kind", U"note" } }),
        MakeElem(U"p", { { U"id", U"a1" }, { U"kind", U"note" } })
    }));
    qor_pp_assert_that(ValidateDocument(dup, dtd, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "duplicate ID attribute value").isTrue();
}

qor_pp_test_case(structValidityNameTokenGroup)
{
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    dtd.Elements.push_back(Decl(U"p", Pcdata()));
    AttributeDecl kind;
    kind.Name = U"kind";
    kind.Type = DeclValueType::NameTokenGroup;
    kind.Tokens.Conn = Connector::Or;
    kind.Tokens.Names = { U"note", U"warn" };
    dtd.Attributes[U"p"].push_back(kind);

    Document good = MakeDoc(MakeElem(U"body", {}, { MakeElem(U"p", { { U"kind", U"note" } }) }));
    Diagnostic diag;
    qor_pp_assert_that(ValidateDocument(good, dtd, diag)).isTrue();

    Document bad = MakeDoc(MakeElem(U"body", {}, { MakeElem(U"p", { { U"kind", U"other" } }) }));
    qor_pp_assert_that(ValidateDocument(bad, dtd, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "attribute value not in declared token group").isTrue();
}

qor_pp_test_case(structValidityExclusion)
{
    Dtd dtd;
    ElementDecl body = Decl(U"body", Group(Connector::Seq, { Elem(U"div", Occurrence::Rep) }));
    body.HasExclusions = true;
    body.Exclusions.Conn = Connector::Or;
    body.Exclusions.Names.push_back(U"span");
    dtd.Elements.push_back(body);
    dtd.Elements.push_back(Decl(U"div", Group(Connector::Seq, { Elem(U"span", Occurrence::Opt), Pcdata() })));
    dtd.Elements.push_back(Decl(U"span", Pcdata()));

    Document doc = MakeDoc(MakeElem(U"body", {}, { MakeElem(U"div", {}, { MakeElem(U"span") }) }));
    Diagnostic diag;
    qor_pp_assert_that(ValidateDocument(doc, dtd, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "element type in exclusion").isTrue();
}

qor_pp_test_case(structTaglvlOverflow)
{
    ConcreteSyntax cfg = MinimizedConfig();
    cfg.Quantities.Values[static_cast<std::size_t>(Quantity::TAGLVL)] = 2;
    Dtd dtd;
    dtd.Elements.push_back(Decl(U"a", Group(Connector::Seq, { Elem(U"b", Occurrence::Opt), Pcdata() })));
    dtd.Elements.push_back(Decl(U"b", Group(Connector::Seq, { Elem(U"c", Occurrence::Opt), Pcdata() })));
    dtd.Elements.push_back(Decl(U"c", Pcdata()));

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseInstance(cfg, dtd, U"<a><b><c>x</c></b></a>", doc, diag)).isFalse();
    qor_pp_assert_that(diag.Message == "TAGLVL exceeded").isTrue();
}

qor_pp_test_case(structDoctypeCapturedAsChild)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(HTML_PROFILE, U"<!DOCTYPE html><html><p>x</p></html>", doc, diag)).isTrue();
    qor_pp_assert_that(doc.Children.size() == 2).isTrue();
    if(doc.Children.size() == 2)
    {
        qor_pp_assert_that(doc.Children[0].Kind == NodeKind::Doctype).isTrue();
        qor_pp_assert_that(doc.Children[0].Doctype != nullptr).isTrue();
        if(doc.Children[0].Doctype != nullptr)
        {
            qor_pp_assert_that(doc.Children[0].Doctype->Name == U"html").isTrue();
            qor_pp_assert_that(doc.Children[0].Doctype->External.IsPublic).isFalse();
        }
        qor_pp_assert_that(doc.Children[1].Kind == NodeKind::Element).isTrue();
    }
}

qor_pp_test_case(structDoctypePublicExternalId)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(HTML_PROFILE,
        U"<!DOCTYPE html PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\"><html>x</html>",
        doc, diag)).isTrue();
    qor_pp_assert_that(!doc.Children.empty() && doc.Children[0].Kind == NodeKind::Doctype).isTrue();
    if(!doc.Children.empty() && doc.Children[0].Doctype != nullptr)
    {
        const DoctypeDecl& dt = *doc.Children[0].Doctype;
        qor_pp_assert_that(dt.Name == U"html").isTrue();
        qor_pp_assert_that(dt.External.IsPublic).isTrue();
        qor_pp_assert_that(dt.External.PublicId == U"-//W3C//DTD HTML 4.01//EN").isTrue();
        qor_pp_assert_that(dt.External.SystemId == U"http://www.w3.org/TR/html4/strict.dtd").isTrue();
    }
}

qor_pp_test_case(structDoctypeSystemExternalId)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(HTML_PROFILE, U"<!DOCTYPE note SYSTEM \"Note.dtd\"><note>x</note>", doc, diag)).isTrue();
    qor_pp_assert_that(!doc.Children.empty() && doc.Children[0].Kind == NodeKind::Doctype).isTrue();
    if(!doc.Children.empty() && doc.Children[0].Doctype != nullptr)
    {
        const DoctypeDecl& dt = *doc.Children[0].Doctype;
        qor_pp_assert_that(dt.Name == U"note").isTrue();
        qor_pp_assert_that(dt.External.IsPublic).isFalse();
        qor_pp_assert_that(dt.External.SystemId == U"Note.dtd").isTrue();
    }
}

qor_pp_test_case(structSgmlDeclarationStillDiscarded)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(SGMLREF, U"<!SGML \"ISO 9070:1991\"><html>x</html>", doc, diag)).isTrue();
    qor_pp_assert_that(doc.Children.size() == 1).isTrue();
    if(!doc.Children.empty())
    {
        qor_pp_assert_that(doc.Children[0].Kind == NodeKind::Element).isTrue();
    }
}

qor_pp_test_case(structPostRootDoctypeDiscarded)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(HTML_PROFILE, U"<html>x</html><!DOCTYPE html>", doc, diag)).isTrue();
    qor_pp_assert_that(doc.Children.size() == 1).isTrue();
    if(!doc.Children.empty())
    {
        qor_pp_assert_that(doc.Children[0].Kind == NodeKind::Element).isTrue();
    }
}

qor_pp_test_case(structHtmlRawTextScriptBody)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(HTML_PROFILE, U"<div><script>if (a < b && c) {}</script></div>", doc, diag)).isTrue();
    const Element* div = doc.Root();
    qor_pp_assert_that(div != nullptr && div->GI == U"div").isTrue();
    if(div != nullptr)
    {
        const Element* script = nullptr;
        for(const Node& n : div->Children) if(n.Kind == NodeKind::Element) { script = n.Element.get(); break; }
        qor_pp_assert_that(script != nullptr && script->GI == U"script").isTrue();
        if(script != nullptr)
        {
            qor_pp_assert_that(script->Children.size() == 1).isTrue();
            if(!script->Children.empty())
            {
                qor_pp_assert_that(script->Children[0].Kind == NodeKind::Text).isTrue();
                qor_pp_assert_that(script->Children[0].Text == U"if (a < b && c) {}").isTrue();
            }
        }
    }
}

qor_pp_test_case(structHtmlRawTextCaseInsensitiveEndTag)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(HTML_PROFILE, U"<div><script>p { a < b }</SCRIPT></div>", doc, diag)).isTrue();
    const Element* div = doc.Root();
    if(div != nullptr)
    {
        const Element* script = nullptr;
        for(const Node& n : div->Children) if(n.Kind == NodeKind::Element) { script = n.Element.get(); break; }
        qor_pp_assert_that(script != nullptr && script->GI == U"script").isTrue();
        if(script != nullptr)
        {
            std::u32string text;
            for(const Node& n : script->Children) if(n.Kind == NodeKind::Text) text += n.Text;
            qor_pp_assert_that(text == U"p { a < b }").isTrue();
        }
    }
}

qor_pp_test_case(structHtmlRawTextTitleEntitiesLiteral)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(HTML_PROFILE, U"<title>a &amp; b</title>", doc, diag)).isTrue();
    const Element* title = doc.Root();
    qor_pp_assert_that(title != nullptr && title->GI == U"title").isTrue();
    if(title != nullptr)
    {
        std::u32string text;
        for(const Node& n : title->Children) if(n.Kind == NodeKind::Text) text += n.Text;
        qor_pp_assert_that(text == U"a &amp; b").isTrue();
    }
}

qor_pp_test_case(structXmlTitleNotRawText)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseNoDtd(XML_PROFILE, U"<title>a<b>c</b></title>", doc, diag)).isTrue();
    const Element* title = doc.Root();
    qor_pp_assert_that(title != nullptr).isTrue();
    if(title != nullptr)
    {
        std::size_t elementKids = 0;
        for(const Node& n : title->Children) if(n.Kind == NodeKind::Element) ++elementKids;
        qor_pp_assert_that(elementKids == 1).isTrue();
    }
}


