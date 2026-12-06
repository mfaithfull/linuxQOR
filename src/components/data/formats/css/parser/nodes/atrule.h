// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/nodes/atrule.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_NODES_ATRULE
#define QOR_PP_H_DATA_CSS_PARSER_NODES_ATRULE

#include <cstdint>
#include <memory>
#include <string>
#include <utility>

#include "src/components/data/parser/node.h"
#include "../tokens.h"
#include "../../model/atrule.h"
#include "../../model/fontfacerule.h"
#include "../../model/importrule.h"
#include "../../model/keyframesrule.h"
#include "../../model/mediarule.h"
#include "../../model/supportsrule.h"
#include "../atrulespecialize.h"

namespace qor { namespace data{ namespace parser{ namespace css {

    //D141 specialization point: the node owns the model object as a
    //unique_ptr so Specialize can swap in a typed subclass, and TakeRule
    //hands the parent the dynamic type without slicing. Unknown names stay
    //generic AtRule, byte-identical to before.
    class AtRuleNode final : public Node
    {
    public:

        AtRuleNode() : Node(static_cast<uint64_t>(cssToken::at_rule)), m_rule(std::make_unique<model::css::AtRule>()){ }
        virtual ~AtRuleNode() noexcept = default;

        model::css::AtRule* GetObject() const
        {
            return m_rule.get();
        }

        //Dispatch on the at-keyword name (case-insensitive per CSS, '@'
        //included in the name text) to the typed subclass + its prelude
        //parser; a malformed typed prelude leaves the typed fields empty.
        void Specialize(const std::u32string& name, const std::u32string& prelude)
        {
            std::u32string lowered;
            for(char32_t c : name)
            {
                lowered += (c >= U'A' && c <= U'Z') ? static_cast<char32_t>(c + (U'a' - U'A')) : c;
            }
            if(!lowered.empty() && lowered.front() == U'@')
            {
                lowered.erase(0, 1);
            }

            std::unique_ptr<model::css::AtRule> typed;
            if(lowered == U"media")
            {
                auto media = std::make_unique<model::css::MediaRule>();
                media->m_queries = ParseMediaQueryList(prelude);
                typed = std::move(media);
            }
            else if(lowered == U"supports")
            {
                auto supports = std::make_unique<model::css::SupportsRule>();
                supports->m_condition = ParseSupportsCondition(prelude);
                typed = std::move(supports);
            }
            else if(lowered == U"import")
            {
                auto import = std::make_unique<model::css::ImportRule>();
                ParseImportParts(prelude, import->m_url, import->m_media);
                typed = std::move(import);
            }
            else if(lowered == U"font-face")
            {
                typed = std::make_unique<model::css::FontFaceRule>();
            }
            else if(lowered == U"keyframes")
            {
                auto keyframes = std::make_unique<model::css::KeyframesRule>();
                keyframes->m_name = ParseKeyframesName(prelude);
                typed = std::move(keyframes);
            }
            else
            {
                return;
            }

            typed->m_name = std::move(m_rule->m_name);
            typed->m_prelude = std::move(m_rule->m_prelude);
            typed->m_rules = std::move(m_rule->m_rules);
            typed->m_declarations = std::move(m_rule->m_declarations);
            typed->m_trailingComment = std::move(m_rule->m_trailingComment);
            m_rule = std::move(typed);
        }

        std::unique_ptr<model::css::AtRule> TakeRule()
        {
            return std::move(m_rule);
        }

    private:

        std::unique_ptr<model::css::AtRule> m_rule;
    };

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_NODES_ATRULE
