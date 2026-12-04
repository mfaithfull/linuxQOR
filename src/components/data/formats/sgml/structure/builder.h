// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/structure/builder.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_STRUCTURE_BUILDER
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_STRUCTURE_BUILDER

#include "src/configuration/configuration.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/config/htmlelements.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/entities/contentexpand.h"
#include "src/components/data/formats/sgml/entities/entitymodel.h"
#include "src/components/data/formats/sgml/model/document.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"
#include "src/components/data/formats/sgml/structure/inference.h"
#include "src/components/data/formats/sgml/validate/contentmodel.h"

namespace qor { namespace data { namespace sgml {

    struct Diagnostic
    {
        std::string Message;
        std::size_t Offset{ 0 };
    };

    class StructureBuilder
    {
    public:
        explicit StructureBuilder(const ConcreteSyntax& config, const Dtd* dtd = nullptr,
            const InferencePolicy* policy = nullptr, const GeneralEntityTable* entities = nullptr,
            const UseMapTable* useMaps = nullptr, const ShortrefMapSet* shortrefMaps = nullptr)
        : d_config(config), d_dtd(dtd), d_policy(policy), d_hook(*this),
          d_hasShortrefs(shortrefMaps != nullptr),
          d_entities(entities != nullptr ? *entities : d_defaultEntities),
          d_expander(config, d_entities, useMaps, shortrefMaps)
        {
            if(entities == nullptr) ContentExpander::SeedPredefinedEntities(d_defaultEntities);
        }

        ConstraintHook& Hook() { return d_hook; }

        bool Parse(Scanner& scanner, Document& doc);

        const Diagnostic& GetDiagnostic() const { return d_diagnostic; }

    private:
        class BuilderHook : public ConstraintHook
        {
        public:
            explicit BuilderHook(StructureBuilder& owner) : d_owner(owner) {}
            bool Accept(DelimiterRole role, ContextConstraint constraint) const override
            {
                static_cast<void>(role);
                if(constraint == ContextConstraint::ELEM) return d_owner.d_netArmed;
                return true;
            }
            bool CanBeEmpty(const std::u32string& gi) const override
            {
                return d_owner.EndTagOmissible(gi);
            }
        private:
            StructureBuilder& d_owner;
        };

        bool Fail(const char* message, std::size_t offset)
        {
            d_diagnostic.Message = message;
            d_diagnostic.Offset = offset;
            return false;
        }

        bool EndTagOmissible(const std::u32string& gi) const
        {
            if(!d_config.Features.OmitTag) return false;
            if(d_dtd == nullptr) return true;
            const ElementDecl* decl = d_dtd->FindElement(gi);
            if(decl == nullptr) return false;
            if(decl->Content == ElementDecl::DeclContent::Empty) return true;
            return decl->HasOmit && decl->EndOmissible;
        }

        bool InnermostIsEmpty() const
        {
            return !d_stack.empty() && d_stack.back().Decl != nullptr &&
                d_stack.back().Decl->Content == ElementDecl::DeclContent::Empty;
        }

        static bool IsWhitespace(const std::u32string& text)
        {
            for(char32_t ch : text)
            {
                if(ch != U' ' && ch != U'\n' && ch != U'\t') return false;
            }
            return true;
        }

        static std::u32string NormalizeNewlines(const std::u32string& text)
        {
            std::u32string out;
            out.reserve(text.size());
            for(std::size_t i = 0; i < text.size(); ++i)
            {
                if(text[i] == U'\r')
                {
                    if(i + 1 < text.size() && text[i + 1] == U'\n') ++i;
                    out.push_back(U'\n');
                }
                else
                {
                    out.push_back(text[i]);
                }
            }
            return out;
        }

        static void AppendText(std::vector<Node>& siblings, const std::u32string& text)
        {
            if(text.empty()) return;
            if(!siblings.empty() && siblings.back().Kind == NodeKind::Text)
            {
                siblings.back().Text += text;
            }
            else
            {
                Node node;
                node.Kind = NodeKind::Text;
                node.Text = text;
                siblings.push_back(std::move(node));
            }
        }

        static bool IsXmlDeclaration(const std::u32string& body)
        {
            if(body.size() < 3 || body[0] != U'x' || body[1] != U'm' || body[2] != U'l') return false;
            return body.size() == 3 || body[3] == U' ' || body[3] == U'\t' || body[3] == U'\n';
        }

        static void RecordXmlDeclaration(const std::u32string& body, Document& doc)
        {
            doc.HasDeclaration = true;
            std::size_t i = 3;
            while(i < body.size())
            {
                while(i < body.size() && (body[i] == U' ' || body[i] == U'\t' || body[i] == U'\n')) ++i;
                const std::size_t nameStart = i;
                while(i < body.size() && body[i] != U'=' && body[i] != U' ' && body[i] != U'\t' && body[i] != U'\n') ++i;
                const std::u32string name = body.substr(nameStart, i - nameStart);
                while(i < body.size() && (body[i] == U' ' || body[i] == U'\t' || body[i] == U'\n')) ++i;
                if(i >= body.size() || body[i] != U'=') break;
                ++i;
                while(i < body.size() && (body[i] == U' ' || body[i] == U'\t' || body[i] == U'\n')) ++i;
                if(i >= body.size() || (body[i] != U'"' && body[i] != U'\'')) break;
                const char32_t quote = body[i++];
                const std::size_t valueStart = i;
                while(i < body.size() && body[i] != quote) ++i;
                const std::u32string value = body.substr(valueStart, i - valueStart);
                if(i < body.size()) ++i;
                if(name == U"version") doc.Declaration.Version = value;
                else if(name == U"encoding") doc.Declaration.Encoding = value;
                else if(name == U"standalone") doc.Declaration.Standalone = value;
            }
        }

        bool AddAttributes(const Token& token, Element& element, std::size_t offset)
        {
            for(const Attribute& scanned : token.Attributes)
            {
                for(const DocumentAttribute& existing : element.Attributes)
                {
                    if(existing.Name == scanned.Name) return Fail("duplicate attribute name", offset);
                }
                DocumentAttribute attr;
                attr.Name = scanned.Name;
                attr.RawSpan = scanned.Value;
                if(scanned.Spec == AttributeSpec::Literal || scanned.Spec == AttributeSpec::Name)
                {
                    if(!d_expander.NormalizeAttributeValue(scanned.Value, attr.Value))
                    {
                        return Fail("undefined entity reference in attribute value", offset);
                    }
                }
                element.Attributes.push_back(std::move(attr));
            }
            return true;
        }

        bool OpenElement(const std::u32string& gi, const Token* tag, std::size_t offset)
        {
            const std::int32_t taglvl = d_config.Quantities.Get(Quantity::TAGLVL);
            if(taglvl > 0 && static_cast<std::int32_t>(d_openElems.size() + 1) > taglvl)
            {
                return Fail("TAGLVL exceeded", offset);
            }
            auto element = std::make_shared<Element>();
            element->GI = gi;
            if(tag != nullptr && !AddAttributes(*tag, *element, offset)) return false;
            Node node;
            node.Kind = NodeKind::Element;
            node.Element = element;
            d_siblings.back()->push_back(std::move(node));
            d_openElems.push_back(element);
            d_siblings.push_back(&element->Children);

            const ElementDecl* decl = d_dtd != nullptr ? d_dtd->FindElement(gi) : nullptr;
            OpenElementInfo info;
            info.GI = gi;
            info.Decl = decl;
            if(decl == nullptr && d_config.HtmlRawText)
            {
                info.Decl = HtmlRawTextDecl(gi);
                info.RawText = info.Decl != nullptr;
            }
            if(info.Decl != nullptr) info.Matcher = std::make_unique<DeclMatcher>(*info.Decl);
            d_stack.push_back(std::move(info));
            d_lastGi = gi;
            if(d_openElems.size() == 1) d_rootSeen = true;
            return true;
        }

        bool CloseElement(const std::u32string& gi, std::size_t offset)
        {
            if(d_openElems.empty()) return Fail("end tag without matching start tag", offset);
            if(!gi.empty() && d_openElems.back()->GI != gi) return Fail("mismatched end tag", offset);
            d_openElems.pop_back();
            d_siblings.pop_back();
            d_stack.pop_back();
            d_netArmed = false;
            return true;
        }

        bool ApplyDecision(const InferenceDecision& decision, std::size_t offset)
        {
            for(const std::u32string& gi : decision.EndTags)
            {
                if(!CloseElement(gi, offset)) return false;
            }
            for(const std::u32string& gi : decision.StartTags)
            {
                if(!OpenElement(gi, nullptr, offset)) return false;
            }
            return true;
        }

        bool AttachLeaf(NodeKind kind, const std::u32string& text)
        {
            Node node;
            node.Kind = kind;
            node.Text = text;
            d_siblings.back()->push_back(std::move(node));
            return true;
        }

        bool CollectDeclarationBody(Scanner& scanner, std::vector<Token>& body)
        {
            std::size_t depth = 1;
            for(;;)
            {
                const Token token = scanner.Next();
                if(token.Kind == TokenKind::EndOfInput) return false;
                if(scanner.HadError()) return false;
                if(token.Kind == TokenKind::DeclOpen)
                {
                    ++depth;
                    body.push_back(token);
                    continue;
                }
                if(token.Kind == TokenKind::DeclClose)
                {
                    if(--depth == 0) return true;
                    body.push_back(token);
                    continue;
                }
                body.push_back(token);
            }
        }

        static std::size_t SkipMisc(const std::vector<Token>& body, std::size_t pos)
        {
            while(pos < body.size() && (body[pos].Kind == TokenKind::Comment || body[pos].Kind == TokenKind::PI)) ++pos;
            return pos;
        }

        static bool ParseLiteralToken(const std::vector<Token>& body, std::size_t& pos, std::u32string& text)
        {
            if(pos >= body.size() || body[pos].Kind != TokenKind::LitOpen) return false;
            const DelimiterRole role = body[pos].Role;
            ++pos;
            if(pos >= body.size() || body[pos].Kind != TokenKind::LitClose || body[pos].Role != role) return false;
            text = body[pos].Text;
            ++pos;
            return true;
        }

        static bool ParseInstanceDoctype(const std::vector<Token>& body, std::shared_ptr<DoctypeDecl>& out)
        {
            std::size_t pos = SkipMisc(body, 0);
            if(pos >= body.size() || body[pos].Kind != TokenKind::Text || body[pos].Text != U"DOCTYPE") return false;
            ++pos;
            pos = SkipMisc(body, pos);
            if(pos >= body.size() || body[pos].Kind != TokenKind::Text) return false;
            auto doctype = std::make_shared<DoctypeDecl>();
            doctype->Name = body[pos].Text;
            ++pos;
            pos = SkipMisc(body, pos);
            if(pos < body.size() && body[pos].Kind == TokenKind::Text &&
                (body[pos].Text == U"SYSTEM" || body[pos].Text == U"PUBLIC"))
            {
                if(body[pos].Text == U"PUBLIC")
                {
                    doctype->External.IsPublic = true;
                    ++pos;
                    pos = SkipMisc(body, pos);
                    if(!ParseLiteralToken(body, pos, doctype->External.PublicId)) return false;
                }
                else
                {
                    ++pos;
                }
                pos = SkipMisc(body, pos);
                if(pos < body.size() && body[pos].Kind == TokenKind::LitOpen)
                {
                    if(!ParseLiteralToken(body, pos, doctype->External.SystemId)) return false;
                }
            }
            out = std::move(doctype);
            return true;
        }

        const ConcreteSyntax& d_config;
        const Dtd* d_dtd;
        const InferencePolicy* d_policy;
        BuilderHook d_hook;
        bool d_hasShortrefs;
        GeneralEntityTable d_defaultEntities;
        const GeneralEntityTable& d_entities;
        ContentExpander d_expander;
        Diagnostic d_diagnostic;

        std::vector<std::shared_ptr<Element>> d_openElems;
        std::vector<std::vector<Node>*> d_siblings;
        std::vector<OpenElementInfo> d_stack;
        std::u32string d_lastGi;
        bool d_netArmed{ false };
        bool d_rootSeen{ false };
        bool d_doctypeSeen{ false };
    };

    inline bool StructureBuilder::Parse(Scanner& scanner, Document& doc)
    {
        d_siblings.push_back(&doc.Children);
        if(d_hasShortrefs) scanner.SetShortRefsEnabled(true);

        bool inCdata = false;
        bool inIgnore = false;

        for(;;)
        {
            const Token token = scanner.Next();
            const std::size_t offset = scanner.SourcePosition();

            if(token.Kind == TokenKind::EndOfInput)
            {
                if(scanner.HadError()) return Fail("scanner error at end of input", offset);
                if(inCdata || inIgnore) return Fail("unterminated marked section", offset);
                if(!d_openElems.empty()) return Fail("unclosed element", offset);
                if(!d_rootSeen) return Fail("no root element", offset);
                return true;
            }
            if(scanner.HadError()) return Fail("scanner error", offset);

            switch(token.Kind)
            {
            case TokenKind::ShunnedChar:
            case TokenKind::DeclClose:
                break;

            case TokenKind::DeclOpen:
            {
                std::vector<Token> body;
                if(!CollectDeclarationBody(scanner, body)) return Fail("unterminated declaration", offset);
                if(!d_rootSeen && !d_doctypeSeen)
                {
                    std::shared_ptr<DoctypeDecl> doctype;
                    if(ParseInstanceDoctype(body, doctype))
                    {
                        Node node;
                        node.Kind = NodeKind::Doctype;
                        node.Doctype = std::move(doctype);
                        d_siblings.back()->push_back(std::move(node));
                        d_doctypeSeen = true;
                    }
                }
                break;
            }

            case TokenKind::Comment:
                if(!inCdata && !inIgnore) AttachLeaf(NodeKind::Comment, token.Text);
                break;

            case TokenKind::PI:
                if(inCdata || inIgnore) break;
                if(!d_rootSeen && d_openElems.empty() && IsXmlDeclaration(token.Text))
                {
                    RecordXmlDeclaration(token.Text, doc);
                }
                else
                {
                    AttachLeaf(NodeKind::PI, token.Text);
                }
                break;

            case TokenKind::MarkedSectionOpen:
                if(inCdata || inIgnore) break;
                if(token.Text == U"CDATA") inCdata = true;
                else if(token.Text == U"IGNORE") inIgnore = true;
                else return Fail("unsupported marked section type", offset);
                break;

            case TokenKind::MarkedSectionClose:
                inCdata = false;
                inIgnore = false;
                break;

            case TokenKind::Text:
                if(inIgnore) break;
                if(inCdata)
                {
                    AppendText(*d_siblings.back(), NormalizeNewlines(token.Text));
                    break;
                }
                if(d_openElems.empty())
                {
                    if(d_rootSeen)
                    {
                        if(!IsWhitespace(token.Text)) return Fail("content after root element", offset);
                        break;
                    }
                    AppendText(*d_siblings.back(), NormalizeNewlines(token.Text));
                    break;
                }
                if(InnermostIsEmpty()) return Fail("content in EMPTY element", offset);
                if(d_policy != nullptr && d_dtd != nullptr)
                {
                    InferenceDecision decision;
                    if(d_policy->ResolveText(d_stack, *d_dtd, decision))
                    {
                        if(!ApplyDecision(decision, offset)) return false;
                    }
                }
                AppendText(*d_siblings.back(), NormalizeNewlines(token.Text));
                break;

            case TokenKind::Ref:
                if(inCdata || inIgnore) break;
                if(d_openElems.empty() && d_rootSeen) return Fail("content after root element", offset);
                if(InnermostIsEmpty()) return Fail("content in EMPTY element", offset);
                {
                    const std::u32string* currentElement = d_openElems.empty() ? nullptr : &d_openElems.back()->GI;
                    const ExpandOutcome outcome = d_expander.Expand(scanner, token, currentElement);
                    switch(outcome.Status)
                    {
                    case ExpandStatus::Text:
                        AppendText(*d_siblings.back(), outcome.Text);
                        break;
                    case ExpandStatus::Spliced:
                        break;
                    case ExpandStatus::Pi:
                        AttachLeaf(NodeKind::PI, outcome.Text);
                        break;
                    case ExpandStatus::Notation:
                        break;
                    default:
                        return Fail(outcome.Message.c_str(), offset);
                    }
                }
                break;

            case TokenKind::TagOpen:
            {
                if(d_openElems.empty() && d_rootSeen) return Fail("content after root element", offset);
                if(!d_openElems.empty() && InnermostIsEmpty()) return Fail("content in EMPTY element", offset);
                std::u32string gi = token.Text;
                if(gi.empty())
                {
                    if(d_lastGi.empty()) return Fail("empty start tag with no prior element", offset);
                    gi = d_lastGi;
                }
                else if(d_policy != nullptr && d_dtd != nullptr)
                {
                    InferenceDecision decision;
                    if(d_policy->ResolveStartTag(d_stack, *d_dtd, gi, decision))
                    {
                        if(!ApplyDecision(decision, offset)) return false;
                    }
                }
                if(!OpenElement(gi, &token, offset)) return false;
                break;
            }

            case TokenKind::EmptyTag:
            {
                if(d_openElems.empty() && d_rootSeen) return Fail("content after root element", offset);
                if(!d_openElems.empty() && InnermostIsEmpty()) return Fail("content in EMPTY element", offset);
                if(!OpenElement(token.Text, &token, offset)) return false;
                if(!CloseElement(token.Text, offset)) return false;
                break;
            }

            case TokenKind::NetTag:
            {
                if(token.Text.empty())
                {
                    if(!d_netArmed) return Fail("null end tag without net-enabling start tag", offset);
                    if(!CloseElement(std::u32string(), offset)) return false;
                }
                else
                {
                    if(d_openElems.empty() && d_rootSeen) return Fail("content after root element", offset);
                    if(!d_openElems.empty() && InnermostIsEmpty()) return Fail("content in EMPTY element", offset);
                    if(!OpenElement(token.Text, &token, offset)) return false;
                    d_netArmed = true;
                }
                break;
            }

            case TokenKind::TagClose:
                if(!token.Text.empty())
                {
                    while(!d_openElems.empty() && d_openElems.back()->GI != token.Text)
                    {
                        if(!EndTagOmissible(d_openElems.back()->GI)) return Fail("mismatched end tag", offset);
                        if(!CloseElement(std::u32string(), offset)) return false;
                    }
                }
                if(!CloseElement(token.Text, offset)) return false;
                break;

            default:
                return Fail("unexpected token", offset);
            }

            if(!d_openElems.empty() && d_stack.back().Decl != nullptr &&
                (d_stack.back().Decl->Content == ElementDecl::DeclContent::CData ||
                 d_stack.back().Decl->Content == ElementDecl::DeclContent::RcData))
            {
                const std::u32string gi = d_stack.back().GI;
                std::u32string raw;
                if(!scanner.ReadDeclaredContent(gi, raw, d_stack.back().RawText)) return Fail("unterminated declared content", offset);
                AppendText(*d_siblings.back(), NormalizeNewlines(raw));
                if(!CloseElement(gi, offset)) return false;
            }
        }
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_STRUCTURE_BUILDER
