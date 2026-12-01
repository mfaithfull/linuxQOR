// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/sgml.md

#include "src/configuration/configuration.h"
#ifdef NDEBUG
#include <buildnumber.h>
#endif
#include "src/qor/module/module.h"

#include "src/components/data/formats/sgml/sgml.h"
#include "src/components/data/formats/sgml/config/profiles.h"
#include "src/components/data/formats/sgml/dtd/prolog.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"
#include "src/components/data/formats/sgml/scanner/tagmode.h"
#include "src/components/data/formats/sgml/scanner/refmode.h"
#include "src/components/data/formats/sgml/scanner/mdmode.h"
#include "src/components/data/formats/sgml/structure/builder.h"
#include "src/components/data/formats/sgml/structure/inference.h"
#include "src/components/data/formats/sgml/validate/validity.h"

qor::Module& ThisModule(void)
{
	static qor::Module QORModule("Querysoft Open Runtime: SGML Module", qor_pp_module_ver_string );
	return QORModule;
}

namespace qor { namespace data { namespace sgml {

    std::optional<Document> parse(const std::u32string& input, const ConcreteSyntax& config, Diagnostic* diagnostic)
    {
        StructureBuilder builder(config);
        Scanner scanner(config, &builder.Hook());
        scanner.PushSource(input);
        Document doc;
        if(builder.Parse(scanner, doc)) return doc;
        if(diagnostic != nullptr) *diagnostic = builder.GetDiagnostic();
        return std::nullopt;
    }

    std::optional<Dtd> parse_dtd(const std::u32string& input, const ConcreteSyntax& config, bool xmlSubset, Diagnostic* diagnostic)
    {
        Scanner scanner(config);
        scanner.PushSource(input);
        Dtd dtd;
        PrologParser prolog(config, xmlSubset, dtd);
        std::string error;
        if(prolog.Parse(scanner, error)) return dtd;
        if(diagnostic != nullptr)
        {
            diagnostic->Message = error;
            diagnostic->Offset = scanner.SourcePosition();
        }
        return std::nullopt;
    }

    std::optional<Document> parse_sgml(const std::u32string& input, const ConcreteSyntax& config, bool validate, Diagnostic* diagnostic)
    {
        auto dtd = std::make_shared<Dtd>();
        ContentExpander::SeedPredefinedEntities(dtd->Entities);
        OmitTagInference inference(config);
        StructureBuilder builder(config, dtd.get(), &inference, &dtd->Entities);
        Scanner scanner(config, &builder.Hook());
        scanner.PushSource(input);
        PrologParser prolog(config, false, *dtd);
        std::string error;
        if(!prolog.Parse(scanner, error))
        {
            if(diagnostic != nullptr)
            {
                diagnostic->Message = error;
                diagnostic->Offset = scanner.SourcePosition();
            }
            return std::nullopt;
        }
        Document doc;
        if(!builder.Parse(scanner, doc))
        {
            if(diagnostic != nullptr) *diagnostic = builder.GetDiagnostic();
            return std::nullopt;
        }
        doc.Dtd = dtd;
        if(validate)
        {
            Diagnostic vdiag;
            if(!ValidateDocument(doc, *dtd, vdiag))
            {
                if(diagnostic != nullptr) *diagnostic = vdiag;
                return std::nullopt;
            }
        }
        return doc;
    }

}}}
