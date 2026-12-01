// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/entities/paramexpand.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_PARAMEXPAND
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_PARAMEXPAND

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/entities/entitymodel.h"
#include "src/components/data/formats/sgml/scanner/scanner.h"

namespace qor { namespace data { namespace sgml {

    class ParameterExpander
    {
    public:
        ParameterExpander(const ConcreteSyntax& config, const ParameterEntityTable& entities)
        : d_config(config), d_entities(entities)
        {
        }

        bool Expand(std::vector<Token>& tokens, std::string& error) const
        {
            return ExpandInto(tokens, 0, tokens.size(), 0, error);
        }

    private:
        bool ExpandInto(std::vector<Token>& tokens, std::size_t begin, std::size_t end, std::size_t depth, std::string& error) const
        {
            const std::size_t limit = static_cast<std::size_t>(d_config.Quantities.Get(Quantity::ENTLVL));
            std::size_t i = begin;
            while(i < end)
            {
                if(tokens[i].Kind == TokenKind::Ref && tokens[i].RefType == RefKind::ParameterEntity)
                {
                    if(tokens[i].Text.empty())
                    {
                        error = "empty parameter entity reference";
                        return false;
                    }
                    if(depth >= limit)
                    {
                        error = "entity nesting limit exceeded";
                        return false;
                    }
                    const EntityRecord* record = d_entities.Find(tokens[i].Text);
                    if(record == nullptr)
                    {
                        error = "undefined parameter entity reference";
                        return false;
                    }
                    if(record->Form == EntityForm::External || record->Form == EntityForm::Pi)
                    {
                        error = "parameter entity form not expandable in declaration text";
                        return false;
                    }
                    std::vector<Token> spliced = Rescan(record->Text);
                    if(spliced.empty())
                    {
                        error = "scanner error in parameter entity text";
                        return false;
                    }
                    if(!CheckConstraint3(spliced, error)) return false;
                    if(!ExpandInto(spliced, 0, spliced.size(), depth + 1, error)) return false;
                    tokens.erase(tokens.begin() + static_cast<std::ptrdiff_t>(i));
                    tokens.insert(tokens.begin() + static_cast<std::ptrdiff_t>(i), spliced.begin(), spliced.end());
                    const std::size_t added = spliced.size();
                    end += added - 1;
                    i += added;
                    continue;
                }
                ++i;
            }
            return true;
        }

        std::vector<Token> Rescan(const std::u32string& text) const
        {
            Scanner scanner(d_config);
            scanner.PushDeclarationSource(text);
            std::vector<Token> tokens;
            for(;;)
            {
                Token token = scanner.Next();
                if(token.Kind == TokenKind::EndOfInput)
                {
                    if(scanner.HadError()) return std::vector<Token>();
                    return tokens;
                }
                if(scanner.HadError()) return std::vector<Token>();
                tokens.push_back(std::move(token));
            }
        }

        static bool CheckConstraint3(const std::vector<Token>& spliced, std::string& error)
        {
            std::size_t declDepth = 0;
            for(const Token& token : spliced)
            {
                if(token.Kind == TokenKind::DeclOpen) ++declDepth;
                else if(token.Kind == TokenKind::DeclClose)
                {
                    if(declDepth == 0)
                    {
                        error = "parameter entity expansion crosses declaration boundary";
                        return false;
                    }
                    --declDepth;
                }
            }
            if(declDepth != 0)
            {
                error = "parameter entity expansion crosses declaration boundary";
                return false;
            }
            if(!spliced.empty() && spliced.front().Kind == TokenKind::DeclClose)
            {
                error = "parameter entity expansion crosses declaration boundary";
                return false;
            }
            return true;
        }

        const ConcreteSyntax& d_config;
        const ParameterEntityTable& d_entities;
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_ENTITIES_PARAMEXPAND
