// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/emit/emitter.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_EMITTER
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_EMITTER

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/config/htmlelements.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/emit/emitoptions.h"
#include "src/components/data/formats/sgml/emit/escape.h"
#include "src/components/data/formats/sgml/emit/minimize.h"
#include "src/components/data/formats/sgml/entities/contentexpand.h"
#include "src/components/data/formats/sgml/model/document.h"

namespace qor { namespace data { namespace sgml {

    class Emitter
    {
    public:
        Emitter(const ConcreteSyntax& config, const EmitOptions& options, const Dtd* dtd,
            const GeneralEntityTable* entities)
        : d_config(config), d_options(options), d_dtd(dtd)
        {
            if(entities != nullptr) d_entities = entities;
            else
            {
                ContentExpander::SeedPredefinedEntities(d_defaultEntities);
                d_entities = &d_defaultEntities;
            }
        }

        std::string Emit(const Document& document)
        {
            d_out.clear();
            if(d_options.EmitXmlDeclaration && document.HasDeclaration)
            {
                EmitXmlDeclaration(document.Declaration);
            }
            EmitChildren(document.Children, nullptr);
            return d_out;
        }

    private:
        void EmitXmlDeclaration(const XmlDeclaration& declaration)
        {
            d_out += "<?xml";
            std::u32string version = declaration.Version.empty() ? std::u32string(U"1.0") : declaration.Version;
            AppendDeclarationAttribute(U"version", version);
            if(!declaration.Encoding.empty()) AppendDeclarationAttribute(U"encoding", declaration.Encoding);
            if(!declaration.Standalone.empty()) AppendDeclarationAttribute(U"standalone", declaration.Standalone);
            d_out += "?>";
        }

        void AppendDeclarationAttribute(const std::u32string& name, const std::u32string& value)
        {
            d_out += " ";
            d_out += Utf8FromU32(name);
            d_out += "=\"";
            d_out += Utf8FromU32(value);
            d_out += "\"";
        }

        void EmitChildren(const std::vector<Node>& children, const ElementDecl* parentDecl)
        {
            for(const Node& child : children)
            {
                switch(child.Kind)
                {
                case NodeKind::Element:
                    if(child.Element) EmitElement(*child.Element, parentDecl);
                    break;
                case NodeKind::Text:
                    AppendTextEscaped(d_out, child.Text, d_config, d_entities, d_options);
                    break;
                case NodeKind::Comment:
                    EmitComment(child.Text);
                    break;
                case NodeKind::PI:
                    EmitProcessingInstruction(child.Text);
                    break;
                case NodeKind::Doctype:
                    if(child.Doctype) EmitDoctype(*child.Doctype);
                    break;
                }
            }
        }

        void EmitElement(const Element& element, const ElementDecl* parentDecl)
        {
            static_cast<void>(parentDecl);
            const ElementDecl* decl = FindElementDecl(d_dtd, element.GI);
            if(decl == nullptr && d_config.HtmlRawText) decl = HtmlRawTextDecl(element.GI);

            if(decl != nullptr && (decl->Content == ElementDecl::DeclContent::CData ||
                decl->Content == ElementDecl::DeclContent::RcData))
            {
                EmitStartTag(element);
                for(const Node& child : element.Children)
                {
                    if(child.Kind == NodeKind::Text) d_out += Utf8FromU32(child.Text);
                    else AppendTextEscaped(d_out, child.Text, d_config, d_entities, d_options);
                }
                EmitEndTag(element);
                return;
            }

            if(element.Children.empty() && CanShortTag(d_config, d_options, decl))
            {
                EmitEmptyTag(element);
                return;
            }

            const bool omitStart = CanOmitStartTag(d_config, d_options, element, decl);
            const bool net = !omitStart && CanNetEnablingTag(d_config, d_options, element, decl);
            if(net)
            {
                d_out += Utf8FromU32(DelimiterString(d_config, DelimiterRole::STAGO));
                d_out += Utf8FromU32(element.GI);
                d_out += Utf8FromU32(DelimiterString(d_config, DelimiterRole::NET));
                AppendTextEscaped(d_out, element.Children[0].Text, d_config, d_entities, d_options, true);
                d_out += Utf8FromU32(DelimiterString(d_config, DelimiterRole::NET));
                return;
            }

            if(!omitStart) EmitStartTag(element);
            EmitChildren(element.Children, decl);
            if(!omitStart && !CanOmitEndTag(d_config, d_options, decl)) EmitEndTag(element);
        }

        void EmitStartTag(const Element& element)
        {
            d_out += Utf8FromU32(DelimiterString(d_config, DelimiterRole::STAGO));
            d_out += Utf8FromU32(element.GI);
            EmitAttributes(element);
            d_out += Utf8FromU32(DelimiterString(d_config, DelimiterRole::TAGC));
        }

        void EmitEmptyTag(const Element& element)
        {
            const std::u32string net = DelimiterString(d_config, DelimiterRole::NET);
            const std::u32string tagc = DelimiterString(d_config, DelimiterRole::TAGC);
            if(net.empty() || tagc.empty())
            {
                EmitStartTag(element);
                EmitEndTag(element);
                return;
            }
            d_out += Utf8FromU32(DelimiterString(d_config, DelimiterRole::STAGO));
            d_out += Utf8FromU32(element.GI);
            EmitAttributes(element);
            d_out += Utf8FromU32(net);
            d_out += Utf8FromU32(tagc);
        }

        void EmitEndTag(const Element& element)
        {
            d_out += Utf8FromU32(DelimiterString(d_config, DelimiterRole::ETAGO));
            d_out += Utf8FromU32(element.GI);
            d_out += Utf8FromU32(DelimiterString(d_config, DelimiterRole::TAGC));
        }

        void EmitAttributes(const Element& element)
        {
            std::u32string vi = DelimiterString(d_config, DelimiterRole::VI);
            if(vi.empty()) vi = U"=";
            for(const DocumentAttribute& attr : element.Attributes)
            {
                d_out += " ";
                d_out += Utf8FromU32(attr.Name);
                d_out += Utf8FromU32(vi);
                AppendAttributeValue(d_out, attr, d_config, d_entities, d_options);
            }
        }

        void EmitComment(const std::u32string& text)
        {
            const std::u32string mdo = DelimiterString(d_config, DelimiterRole::MDO);
            const std::u32string com = DelimiterString(d_config, DelimiterRole::COM);
            const std::u32string mdc = DelimiterString(d_config, DelimiterRole::MDC);
            if(mdo.empty() || com.empty() || mdc.empty()) return;
            d_out += Utf8FromU32(mdo + com);
            d_out += Utf8FromU32(text);
            d_out += Utf8FromU32(com + mdc);
        }

        void EmitProcessingInstruction(const std::u32string& text)
        {
            const std::u32string pio = DelimiterString(d_config, DelimiterRole::PIO);
            const std::u32string pic = DelimiterString(d_config, DelimiterRole::PIC);
            if(pio.empty() || pic.empty()) return;
            d_out += Utf8FromU32(pio);
            d_out += Utf8FromU32(text);
            d_out += Utf8FromU32(pic);
        }

        void EmitDoctype(const DoctypeDecl& doctype)
        {
            const std::u32string mdo = DelimiterString(d_config, DelimiterRole::MDO);
            const std::u32string mdc = DelimiterString(d_config, DelimiterRole::MDC);
            if(mdo.empty() || mdc.empty()) return;
            std::u32string lit = DelimiterString(d_config, DelimiterRole::LIT);
            if(lit.empty()) lit = U"\"";
            d_out += Utf8FromU32(mdo);
            d_out += "DOCTYPE ";
            d_out += Utf8FromU32(doctype.Name);
            if(doctype.External.IsPublic)
            {
                d_out += " PUBLIC ";
                d_out += Utf8FromU32(lit + doctype.External.PublicId + lit);
                if(!doctype.External.SystemId.empty())
                {
                    d_out += " ";
                    d_out += Utf8FromU32(lit + doctype.External.SystemId + lit);
                }
            }
            else if(!doctype.External.SystemId.empty())
            {
                d_out += " SYSTEM ";
                d_out += Utf8FromU32(lit + doctype.External.SystemId + lit);
            }
            d_out += Utf8FromU32(mdc);
        }

        const ConcreteSyntax& d_config;
        const EmitOptions& d_options;
        const Dtd* d_dtd;
        GeneralEntityTable d_defaultEntities;
        const GeneralEntityTable* d_entities{ nullptr };
        std::string d_out;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_EMITTER
