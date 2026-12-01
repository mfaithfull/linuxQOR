// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/emit/minimize.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_MINIMIZE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_MINIMIZE

#include "src/configuration/configuration.h"

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/emit/emitoptions.h"
#include "src/components/data/formats/sgml/model/document.h"

namespace qor { namespace data { namespace sgml {

    inline const ElementDecl* FindElementDecl(const Dtd* dtd, const std::u32string& gi)
    {
        return dtd != nullptr ? dtd->FindElement(gi) : nullptr;
    }

    inline bool HasSingleTextChild(const Element& element)
    {
        return element.Children.size() == 1 && element.Children[0].Kind == NodeKind::Text;
    }

    inline bool CanShortTag(const ConcreteSyntax& config, const EmitOptions& options, const ElementDecl* decl)
    {
        static_cast<void>(config);
        if(options.Minimize < MinimizeLevel::ShortTag) return false;
        if(decl != nullptr && (decl->Content == ElementDecl::DeclContent::CData ||
            decl->Content == ElementDecl::DeclContent::RcData)) return false;
        return true;
    }

    inline bool CanOmitEndTag(const ConcreteSyntax& config, const EmitOptions& options, const ElementDecl* decl)
    {
        return options.Minimize == MinimizeLevel::OmitTag && config.Features.OmitTag &&
            decl != nullptr && decl->HasOmit && decl->EndOmissible;
    }

    inline bool CanOmitStartTag(const ConcreteSyntax& config, const EmitOptions& options,
        const Element& element, const ElementDecl* decl)
    {
        return options.Minimize == MinimizeLevel::OmitTag && config.Features.OmitTag &&
            decl != nullptr && decl->HasOmit && decl->StartOmissible && decl->EndOmissible &&
            element.Attributes.empty() && HasSingleTextChild(element);
    }

    inline bool CanNetEnablingTag(const ConcreteSyntax& config, const EmitOptions& options,
        const Element& element, const ElementDecl* decl)
    {
        return options.Minimize == MinimizeLevel::OmitTag && config.Features.ShortTag &&
            config.Features.OmitTag && decl != nullptr && decl->HasOmit && decl->EndOmissible &&
            element.Attributes.empty() && HasSingleTextChild(element) &&
            !element.Children[0].Text.empty();
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_MINIMIZE
