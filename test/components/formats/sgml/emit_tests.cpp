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
#include "src/components/data/formats/sgml/emit/emitter.h"
#include "src/components/data/formats/sgml/entities/contentexpand.h"
#include "src/components/data/formats/sgml/model/document.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"
#include "src/components/data/formats/sgml/scanner/tagmode.h"
#include "src/components/data/formats/sgml/scanner/refmode.h"
#include "src/components/data/formats/sgml/scanner/mdmode.h"
#include "src/components/data/formats/sgml/structure/builder.h"
#include "src/components/data/formats/sgml/structure/inference.h"
#include "src/components/data/formats/sgml/text/utf8.h"

using namespace qor::data::sgml;

namespace
{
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

    bool ParseDoc(const ConcreteSyntax& cfg, const std::shared_ptr<Dtd>& dtd,
        const std::u32string& text, Document& doc, Diagnostic& diag)
    {
        OmitTagInference inference(cfg);
        StructureBuilder builder(cfg, dtd.get(), dtd != nullptr ? &inference : nullptr);
        Scanner scanner(cfg, &builder.Hook());
        scanner.PushSource(text);
        const bool ok = builder.Parse(scanner, doc);
        if(ok) doc.Dtd = dtd;
        diag = builder.GetDiagnostic();
        return ok;
    }

    std::string EmitDoc(const Document& doc, const ConcreteSyntax& cfg, const EmitOptions& opts)
    {
        Emitter emitter(cfg, opts, doc.Dtd.get(), doc.Dtd != nullptr ? &doc.Dtd->Entities : nullptr);
        return emitter.Emit(doc);
    }

    bool SameAttributes(const Element& a, const Element& b)
    {
        if(a.Attributes.size() != b.Attributes.size()) return false;
        for(std::size_t i = 0; i < a.Attributes.size(); ++i)
        {
            if(a.Attributes[i].Name != b.Attributes[i].Name) return false;
            if(a.Attributes[i].Value != b.Attributes[i].Value) return false;
        }
        return true;
    }

    bool SameNodes(const std::vector<Node>& a, const std::vector<Node>& b);

    bool SameElement(const Element& a, const Element& b)
    {
        return a.GI == b.GI && SameAttributes(a, b) && SameNodes(a.Children, b.Children);
    }

    bool SameNodes(const std::vector<Node>& a, const std::vector<Node>& b)
    {
        if(a.size() != b.size()) return false;
        for(std::size_t i = 0; i < a.size(); ++i)
        {
            if(a[i].Kind != b[i].Kind) return false;
            if(a[i].Kind == NodeKind::Text || a[i].Kind == NodeKind::Comment || a[i].Kind == NodeKind::PI)
            {
                if(a[i].Text != b[i].Text) return false;
            }
            else if(a[i].Kind == NodeKind::Doctype)
            {
                if(!a[i].Doctype || !b[i].Doctype) return false;
                if(a[i].Doctype->Name != b[i].Doctype->Name) return false;
                if(a[i].Doctype->External.IsPublic != b[i].Doctype->External.IsPublic) return false;
                if(a[i].Doctype->External.PublicId != b[i].Doctype->External.PublicId) return false;
                if(a[i].Doctype->External.SystemId != b[i].Doctype->External.SystemId) return false;
            }
            else
            {
                if(!a[i].Element || !b[i].Element) return false;
                if(!SameElement(*a[i].Element, *b[i].Element)) return false;
            }
        }
        return true;
    }

    bool SameDocument(const Document& a, const Document& b)
    {
        if(a.HasDeclaration != b.HasDeclaration) return false;
        if(a.HasDeclaration)
        {
            if(a.Declaration.Version != b.Declaration.Version) return false;
            if(a.Declaration.Encoding != b.Declaration.Encoding) return false;
            if(a.Declaration.Standalone != b.Declaration.Standalone) return false;
        }
        return SameNodes(a.Children, b.Children);
    }
}

qor_pp_test_case(emitXmlCanonicalRoundTrip)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(XML_PROFILE, nullptr,
        U"<?xml version=\"1.0\"?><root a=\"1\"><child>x&amp;y</child></root>", doc, diag)).isTrue();

    EmitOptions opts;
    const std::string out = EmitDoc(doc, XML_PROFILE, opts);
    qor_pp_assert_that(out.find("<?xml") != std::string::npos).isTrue();
    qor_pp_assert_that(out.find("&amp;") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(XML_PROFILE, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitXmlCDataEscapeChoice)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(XML_PROFILE, nullptr,
        U"<root><![CDATA[a<b]]>&lt;</root>", doc, diag)).isTrue();

    EmitOptions opts;
    opts.Escape = EscapePreference::CData;
    const std::string out = EmitDoc(doc, XML_PROFILE, opts);
    qor_pp_assert_that(out.find("<![CDATA[") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(XML_PROFILE, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitXmlCharRefEscapeChoice)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(XML_PROFILE, nullptr, U"<root>&amp;</root>", doc, diag)).isTrue();

    EmitOptions opts;
    opts.Escape = EscapePreference::CharRef;
    const std::string out = EmitDoc(doc, XML_PROFILE, opts);
    qor_pp_assert_that(out.find("&#38;") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(XML_PROFILE, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitSgmlDeclaredContentRoundTrip)
{
    Dtd dtd;
    ContentExpander::SeedPredefinedEntities(dtd.Entities);
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"x", Occurrence::Opt), Pcdata() })));
    ElementDecl x;
    x.Gi = U"x";
    x.Content = ElementDecl::DeclContent::CData;
    dtd.Elements.push_back(x);

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(SGMLREF, std::make_shared<Dtd>(dtd),
        U"<body><x>a<b>c</x></body>", doc, diag)).isTrue();

    EmitOptions opts;
    const std::string out = EmitDoc(doc, SGMLREF, opts);
    qor_pp_assert_that(out.find("a<b>c") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(SGMLREF, std::make_shared<Dtd>(dtd), DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitDoctypeRoundTrip)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, nullptr,
        U"<!DOCTYPE html><html><p>x</p></html>", doc, diag)).isTrue();

    EmitOptions opts;
    const std::string out = EmitDoc(doc, HTML_PROFILE, opts);
    qor_pp_assert_that(out.find("<!DOCTYPE html>") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitDoctypeExternalIdRoundTrip)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, nullptr,
        U"<!DOCTYPE html PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\"><html>x</html>",
        doc, diag)).isTrue();

    EmitOptions opts;
    const std::string out = EmitDoc(doc, HTML_PROFILE, opts);
    qor_pp_assert_that(out.find("<!DOCTYPE html PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitHtmlRawTextScriptRoundTrip)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, nullptr,
        U"<div><script>if (a < b && c) {}</script></div>", doc, diag)).isTrue();

    EmitOptions opts;
    const std::string out = EmitDoc(doc, HTML_PROFILE, opts);
    qor_pp_assert_that(out.find("if (a < b && c) {}") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitHtmlRawTextTitleLiteralRoundTrip)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, nullptr, U"<title>a &amp; b</title>", doc, diag)).isTrue();

    EmitOptions opts;
    const std::string out = EmitDoc(doc, HTML_PROFILE, opts);
    qor_pp_assert_that(out.find("a &amp; b") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}



qor_pp_test_case(emitSgmlMinimizedOmitEndTag)
{
    ConcreteSyntax cfg = SGMLREF;
    cfg.Features.OmitTag = true;
    cfg.Features.ShortTag = false;

    Dtd dtd;
    ContentExpander::SeedPredefinedEntities(dtd.Entities);
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    ElementDecl p = Decl(U"p", Pcdata());
    p.HasOmit = true;
    p.EndOmissible = true;
    dtd.Elements.push_back(p);

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(cfg, std::make_shared<Dtd>(dtd),
        U"<body><p>one<p>two</body>", doc, diag)).isTrue();

    EmitOptions opts;
    opts.Minimize = MinimizeLevel::OmitTag;
    const std::string out = EmitDoc(doc, cfg, opts);
    qor_pp_assert_that(out.find("</p>") == std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(cfg, std::make_shared<Dtd>(dtd), DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitSgmlNetEnablingTag)
{
    ConcreteSyntax cfg = SGMLREF;
    cfg.Features.OmitTag = true;
    cfg.Features.ShortTag = true;

    Dtd dtd;
    ContentExpander::SeedPredefinedEntities(dtd.Entities);
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    ElementDecl p = Decl(U"p", Pcdata());
    p.HasOmit = true;
    p.EndOmissible = true;
    dtd.Elements.push_back(p);

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(cfg, std::make_shared<Dtd>(dtd),
        U"<body><p/hi/</body>", doc, diag)).isTrue();

    EmitOptions opts;
    opts.Minimize = MinimizeLevel::OmitTag;
    const std::string out = EmitDoc(doc, cfg, opts);
    qor_pp_assert_that(out.find("<p/hi/") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(cfg, std::make_shared<Dtd>(dtd), DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitSgmlEmptyTag)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(SGMLREF, nullptr, U"<body><br/></body>", doc, diag)).isTrue();

    EmitOptions opts;
    opts.Minimize = MinimizeLevel::ShortTag;
    const std::string out = EmitDoc(doc, SGMLREF, opts);
    qor_pp_assert_that(out.find("<br/>") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(SGMLREF, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitHtmlProfileRoundTrip)
{
    Dtd dtd;
    ContentExpander::SeedPredefinedEntities(dtd.Entities);
    dtd.Elements.push_back(Decl(U"body", Group(Connector::Seq, { Elem(U"p", Occurrence::Rep) })));
    dtd.Elements.push_back(Decl(U"p", Pcdata()));

    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, std::make_shared<Dtd>(dtd),
        U"<BODY><P>Hello</P></BODY>", doc, diag)).isTrue();

    EmitOptions opts;
    const std::string out = EmitDoc(doc, HTML_PROFILE, opts);
    qor_pp_assert_that(out.find("<body>") != std::string::npos).isTrue();
    qor_pp_assert_that(out.find("<p>") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(HTML_PROFILE, std::make_shared<Dtd>(dtd), DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitAttributeRawSpanRoundTrip)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(XML_PROFILE, nullptr,
        U"<root a=\"1&amp;2\" b='x'/>", doc, diag)).isTrue();

    EmitOptions opts;
    opts.PreferRawSpans = true;
    const std::string out = EmitDoc(doc, XML_PROFILE, opts);
    qor_pp_assert_that(out.find("1&amp;2") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(XML_PROFILE, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}

qor_pp_test_case(emitSgmlPercentEscapesAsCharRef)
{
    Document doc;
    Diagnostic diag;
    qor_pp_assert_that(ParseDoc(SGMLREF, nullptr, U"<body>100&#37;</body>", doc, diag)).isTrue();

    EmitOptions opts;
    const std::string out = EmitDoc(doc, SGMLREF, opts);
    qor_pp_assert_that(out.find("&#37;") != std::string::npos).isTrue();

    Document doc2;
    Diagnostic diag2;
    qor_pp_assert_that(ParseDoc(SGMLREF, nullptr, DecodeUtf8(out), doc2, diag2)).isTrue();
    qor_pp_assert_that(SameDocument(doc, doc2)).isTrue();
}
