// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/sgml.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SGML
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SGML

#include "src/configuration/configuration.h"

#include <optional>
#include <string>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/config/profiles.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/emit/emitter.h"
#include "src/components/data/formats/sgml/emit/emitoptions.h"
#include "src/components/data/formats/sgml/model/document.h"
#include "src/components/data/formats/sgml/structure/builder.h"

namespace qor { namespace data { namespace sgml {

    qor_pp_module_interface(QOR_SGML) std::optional<Document> parse(
        const std::u32string& input,
        const ConcreteSyntax& config = XML_PROFILE,
        Diagnostic* diagnostic = nullptr);

    qor_pp_module_interface(QOR_SGML) std::optional<Dtd> parse_dtd(
        const std::u32string& input,
        const ConcreteSyntax& config = SGMLREF,
        bool xmlSubset = false,
        Diagnostic* diagnostic = nullptr);

    qor_pp_module_interface(QOR_SGML) std::optional<Document> parse_sgml(
        const std::u32string& input,
        const ConcreteSyntax& config = SGMLREF,
        bool validate = false,
        Diagnostic* diagnostic = nullptr);

    inline std::optional<std::string> emit(
        const Document& document,
        const ConcreteSyntax& config,
        const EmitOptions& options = EmitOptions{},
        Diagnostic* diagnostic = nullptr)
    {
        if(options.Minimize == MinimizeLevel::OmitTag && !config.Features.OmitTag)
        {
            if(diagnostic != nullptr)
            {
                diagnostic->Message = "OMITTAG feature is not enabled";
                diagnostic->Offset = 0;
            }
            return std::nullopt;
        }
        if(options.Minimize == MinimizeLevel::OmitTag && document.Dtd == nullptr)
        {
            if(diagnostic != nullptr)
            {
                diagnostic->Message = "minimized output requires a Dtd";
                diagnostic->Offset = 0;
            }
            return std::nullopt;
        }
        Emitter emitter(config, options, document.Dtd.get(),
            document.Dtd != nullptr ? &document.Dtd->Entities : nullptr);
        return emitter.Emit(document);
    }

}}}

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SGML
