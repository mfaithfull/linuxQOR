// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/validate/validity.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_VALIDATE_VALIDITY
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_VALIDATE_VALIDITY

#include "src/configuration/configuration.h"

#include <set>
#include <string>
#include <vector>

#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/model/document.h"
#include "src/components/data/formats/sgml/structure/builder.h"
#include "src/components/data/formats/sgml/validate/contentmodel.h"

namespace qor { namespace data { namespace sgml {

    class ValidityChecker
    {
    public:
        explicit ValidityChecker(const Dtd& dtd) : d_dtd(dtd) {}

        bool Validate(const Document& doc, Diagnostic& diag)
        {
            d_ids.clear();
            if(!CollectIds(doc.Children, diag)) return false;
            std::vector<const NameGroup*> exclusions;
            std::vector<const NameGroup*> inclusions;
            const Element* root = doc.Root();
            if(root == nullptr)
            {
                diag.Message = "no root element to validate";
                return false;
            }
            return CheckElement(*root, exclusions, inclusions, diag);
        }

    private:
        static bool Fail(Diagnostic& diag, const char* message)
        {
            diag.Message = message;
            return false;
        }

        bool CollectIds(const std::vector<Node>& nodes, Diagnostic& diag)
        {
            for(const Node& node : nodes)
            {
                if(node.Kind != NodeKind::Element) continue;
                const Element& el = *node.Element;
                const std::vector<AttributeDecl>* decls = d_dtd.FindAttributes(el.GI);
                if(decls != nullptr)
                {
                    for(const DocumentAttribute& attr : el.Attributes)
                    {
                        const AttributeDecl* ad = FindDecl(*decls, attr.Name);
                        if(ad != nullptr && ad->Type == DeclValueType::Id)
                        {
                            if(!d_ids.insert(attr.Value).second) return Fail(diag, "duplicate ID attribute value");
                        }
                    }
                }
                if(!CollectIds(el.Children, diag)) return false;
            }
            return true;
        }

        static const AttributeDecl* FindDecl(const std::vector<AttributeDecl>& decls, const std::u32string& name)
        {
            for(const AttributeDecl& ad : decls)
            {
                if(ad.Name == name) return &ad;
            }
            return nullptr;
        }

        bool CheckElement(const Element& el, std::vector<const NameGroup*>& exclusions,
            std::vector<const NameGroup*>& inclusions, Diagnostic& diag)
        {
            const ElementDecl* decl = d_dtd.FindElement(el.GI);
            if(decl == nullptr) return Fail(diag, "undeclared element type");

            for(const NameGroup* ex : exclusions)
            {
                if(NameGroupContains(*ex, el.GI)) return Fail(diag, "element type in exclusion");
            }

            if(!CheckAttributes(el, diag)) return false;

            if(decl->HasExclusions) exclusions.push_back(&decl->Exclusions);
            if(decl->HasInclusions) inclusions.push_back(&decl->Inclusions);

            DeclMatcher matcher(*decl);
            for(const Node& child : el.Children)
            {
                if(child.Kind != NodeKind::Element) continue;
                const std::u32string& gi = child.Element->GI;
                if(d_dtd.FindElement(gi) == nullptr) return Fail(diag, "undeclared element type");
                bool included = false;
                for(const NameGroup* inc : inclusions)
                {
                    if(NameGroupContains(*inc, gi)) { included = true; break; }
                }
                if(!included)
                {
                    if(!matcher.CanAccept(gi)) return Fail(diag, "element not permitted by content model");
                    matcher.Accept(gi);
                }
                if(!CheckElement(*child.Element, exclusions, inclusions, diag)) return false;
            }
            if(!matcher.CanFinish()) return Fail(diag, "content model not satisfied");

            if(decl->HasInclusions) inclusions.pop_back();
            if(decl->HasExclusions) exclusions.pop_back();
            return true;
        }

        bool CheckAttributes(const Element& el, Diagnostic& diag)
        {
            const std::vector<AttributeDecl>* decls = d_dtd.FindAttributes(el.GI);
            if(!el.Attributes.empty() && (decls == nullptr || decls->empty()))
            {
                return Fail(diag, "attribute with no associated ATTLIST");
            }
            if(decls == nullptr) return true;

            for(const AttributeDecl& ad : *decls)
            {
                const DocumentAttribute* present = nullptr;
                for(const DocumentAttribute& attr : el.Attributes)
                {
                    if(attr.Name == ad.Name) { present = &attr; break; }
                }
                if(present == nullptr)
                {
                    if(ad.Default == AttrDefault::Required) return Fail(diag, "missing REQUIRED attribute");
                    continue;
                }
                if(ad.Default == AttrDefault::Fixed && present->Value != ad.FixedValue)
                {
                    return Fail(diag, "FIXED attribute value mismatch");
                }
                if(!CheckValue(ad, present->Value, diag)) return false;
            }
            for(const DocumentAttribute& attr : el.Attributes)
            {
                if(FindDecl(*decls, attr.Name) == nullptr) return Fail(diag, "undeclared attribute");
            }
            return true;
        }

        bool CheckValue(const AttributeDecl& ad, const std::u32string& value, Diagnostic& diag)
        {
            switch(ad.Type)
            {
            case DeclValueType::Id:
                if(value.empty()) return Fail(diag, "empty ID value");
                break;
            case DeclValueType::Idref:
                if(!d_ids.count(value)) return Fail(diag, "unresolved IDREF");
                break;
            case DeclValueType::Idrefs:
            {
                std::u32string token;
                for(std::size_t i = 0; i <= value.size(); ++i)
                {
                    if(i == value.size() || value[i] == U' ')
                    {
                        if(!token.empty() && !d_ids.count(token)) return Fail(diag, "unresolved IDREF");
                        token.clear();
                    }
                    else token.push_back(value[i]);
                }
                break;
            }
            case DeclValueType::Notation:
                if(d_dtd.FindNotation(value) == nullptr) return Fail(diag, "undeclared NOTATION value");
                break;
            case DeclValueType::NameTokenGroup:
                if(!NameGroupContains(ad.Tokens, value))
                    return Fail(diag, "attribute value not in declared token group");
                break;
            case DeclValueType::Name:
            case DeclValueType::Nmtoken:
                if(!NameGroupContains(ad.Tokens, value) && !ad.Tokens.Names.empty())
                    return Fail(diag, "attribute value not in declared token group");
                break;
            default:
                break;
            }
            return true;
        }

        const Dtd& d_dtd;
        std::set<std::u32string> d_ids;
    };

    inline bool ValidateDocument(const Document& doc, const Dtd& dtd, Diagnostic& diag)
    {
        ValidityChecker checker(dtd);
        return checker.Validate(doc, diag);
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_VALIDATE_VALIDITY
