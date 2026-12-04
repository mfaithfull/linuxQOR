// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/structure/inference.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_STRUCTURE_INFERENCE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_STRUCTURE_INFERENCE

#include "src/configuration/configuration.h"

#include <memory>
#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/dtd/dtdmodel.h"
#include "src/components/data/formats/sgml/validate/contentmodel.h"

namespace qor { namespace data { namespace sgml {

    struct OpenElementInfo
    {
        std::u32string GI;
        const ElementDecl* Decl{ nullptr };
        std::unique_ptr<DeclMatcher> Matcher;
        bool RawText{ false };
    };

    struct InferenceDecision
    {
        std::vector<std::u32string> EndTags;
        std::vector<std::u32string> StartTags;
    };

    class InferencePolicy
    {
    public:
        virtual ~InferencePolicy() = default;
        virtual bool ResolveStartTag(const std::vector<OpenElementInfo>& stack, const Dtd& dtd,
            const std::u32string& gi, InferenceDecision& decision) const = 0;
        virtual bool ResolveText(const std::vector<OpenElementInfo>& stack, const Dtd& dtd,
            InferenceDecision& decision) const = 0;
    };

    class OmitTagInference : public InferencePolicy
    {
    public:
        explicit OmitTagInference(const ConcreteSyntax& config) : d_config(config) {}

        bool ResolveStartTag(const std::vector<OpenElementInfo>& stack, const Dtd& dtd,
            const std::u32string& gi, InferenceDecision& decision) const override
        {
            if(stack.empty()) return false;
            for(std::size_t k = stack.size(); k-- > 0;)
            {
                if(!CanPlace(stack, k, gi)) continue;
                bool closable = true;
                for(std::size_t j = k + 1; j < stack.size(); ++j)
                {
                    if(!CanClose(stack[j])) { closable = false; break; }
                }
                if(!closable) continue;
                for(std::size_t j = stack.size(); j-- > k + 1;) decision.EndTags.push_back(stack[j].GI);
                return true;
            }
            return PushRequiredStart(stack, dtd, decision);
        }

        bool ResolveText(const std::vector<OpenElementInfo>& stack, const Dtd& dtd,
            InferenceDecision& decision) const override
        {
            if(stack.empty()) return false;
            for(std::size_t k = stack.size(); k-- > 0;)
            {
                if(stack[k].Matcher == nullptr || !stack[k].Matcher->CanAcceptText()) continue;
                bool closable = true;
                for(std::size_t j = k + 1; j < stack.size(); ++j)
                {
                    if(!CanClose(stack[j])) { closable = false; break; }
                }
                if(!closable) break;
                for(std::size_t j = stack.size(); j-- > k + 1;) decision.EndTags.push_back(stack[j].GI);
                return true;
            }
            std::u32string required;
            if(stack.back().Matcher == nullptr || !stack.back().Matcher->RequiredElement(required)) return false;
            const ElementDecl* decl = dtd.FindElement(required);
            if(decl == nullptr || !decl->StartOmissible) return false;
            const DeclMatcher probe(*decl);
            if(!probe.CanAcceptText()) return false;
            decision.StartTags.push_back(required);
            return true;
        }

    private:
        bool CanClose(const OpenElementInfo& info) const
        {
            if(!d_config.Features.OmitTag) return false;
            if(info.Decl == nullptr) return false;
            if(info.Decl->Content == ElementDecl::DeclContent::Empty) return true;
            return info.Decl->EndOmissible;
        }

        bool CanPlace(const std::vector<OpenElementInfo>& stack, std::size_t index, const std::u32string& gi) const
        {
            for(std::size_t j = 0; j <= index; ++j)
            {
                if(stack[j].Decl != nullptr && stack[j].Decl->HasExclusions &&
                    NameGroupContains(stack[j].Decl->Exclusions, gi)) return false;
            }
            for(std::size_t j = 0; j <= index; ++j)
            {
                if(stack[j].Decl != nullptr && stack[j].Decl->HasInclusions &&
                    NameGroupContains(stack[j].Decl->Inclusions, gi)) return true;
            }
            if(stack[index].Decl == nullptr) return true;
            return stack[index].Matcher != nullptr && stack[index].Matcher->CanAccept(gi);
        }

        bool PushRequiredStart(const std::vector<OpenElementInfo>& stack, const Dtd& dtd,
            InferenceDecision& decision) const
        {
            std::u32string required;
            if(stack.back().Matcher == nullptr || !stack.back().Matcher->RequiredElement(required)) return false;
            const ElementDecl* decl = dtd.FindElement(required);
            if(decl == nullptr || !decl->StartOmissible) return false;
            decision.StartTags.push_back(required);
            return true;
        }

        const ConcreteSyntax& d_config;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_STRUCTURE_INFERENCE
