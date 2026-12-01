// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/dtd/decltokens.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_DECLTOKENS
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_DECLTOKENS

#include "src/configuration/configuration.h"

#include <string>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/entities/paramexpand.h"
#include "src/components/data/formats/sgml/scanner/tokens.h"

namespace qor { namespace data { namespace sgml {

    struct DeclParam
    {
        enum class Kind
        {
            Name, Literal, Group, DeclOpen, DeclClose
        };

        Kind Kind{ Kind::Name };
        std::u32string Text;
        DelimiterRole Role{ DelimiterRole::GRPO };
    };

    class DeclTokenizer
    {
    public:
        static bool ExpandParameters(const ConcreteSyntax& config, const ParameterEntityTable& entities,
            std::vector<Token>& tokens, std::string& error)
        {
            ParameterExpander expander(config, entities);
            return expander.Expand(tokens, error);
        }

        static bool Flatten(const std::vector<Token>& tokens, std::vector<DeclParam>& out, std::string& error)
        {
            for(std::size_t i = 0; i < tokens.size(); ++i)
            {
                const Token& token = tokens[i];
                switch(token.Kind)
                {
                case TokenKind::Text:
                {
                    DeclParam param;
                    param.Kind = DeclParam::Kind::Name;
                    param.Text = token.Text;
                    out.push_back(std::move(param));
                    break;
                }
                case TokenKind::Grp:
                {
                    DeclParam param;
                    param.Kind = DeclParam::Kind::Group;
                    param.Role = token.Role;
                    out.push_back(param);
                    break;
                }
                case TokenKind::LitOpen:
                {
                    if(i + 1 >= tokens.size() || tokens[i + 1].Kind != TokenKind::LitClose)
                    {
                        error = "unterminated parameter literal";
                        return false;
                    }
                    DeclParam param;
                    param.Kind = DeclParam::Kind::Literal;
                    param.Role = token.Role;
                    param.Text = tokens[i + 1].Text;
                    out.push_back(std::move(param));
                    ++i;
                    break;
                }
                case TokenKind::DeclOpen:
                {
                    DeclParam param;
                    param.Kind = DeclParam::Kind::DeclOpen;
                    out.push_back(param);
                    break;
                }
                case TokenKind::DeclClose:
                {
                    DeclParam param;
                    param.Kind = DeclParam::Kind::DeclClose;
                    out.push_back(param);
                    break;
                }
                case TokenKind::Comment:
                case TokenKind::PI:
                    break;
                case TokenKind::Ref:
                    error = "unexpanded parameter entity reference in declaration";
                    return false;
                default:
                    error = "unexpected token in declaration body";
                    return false;
                }
            }
            return true;
        }

        static bool Build(const ConcreteSyntax& config, const ParameterEntityTable& entities,
            std::vector<Token> tokens, std::vector<DeclParam>& out, std::string& error)
        {
            if(!ExpandParameters(config, entities, tokens, error)) return false;
            return Flatten(tokens, out, error);
        }
    };

    class DeclCursor
    {
    public:
        explicit DeclCursor(const std::vector<DeclParam>& params) : d_params(params) {}

        bool AtEnd() const { return d_pos >= d_params.size(); }
        std::size_t Position() const { return d_pos; }
        void Reset(std::size_t pos) { d_pos = pos; }

        const DeclParam* Peek() const
        {
            return d_pos < d_params.size() ? &d_params[d_pos] : nullptr;
        }

        const DeclParam* Next()
        {
            return d_pos < d_params.size() ? &d_params[d_pos++] : nullptr;
        }

        bool IsName(const char32_t* name) const
        {
            const DeclParam* param = Peek();
            return param != nullptr && param->Kind == DeclParam::Kind::Name && param->Text == name;
        }

        bool IsGroup(DelimiterRole role) const
        {
            const DeclParam* param = Peek();
            return param != nullptr && param->Kind == DeclParam::Kind::Group && param->Role == role;
        }

        bool AcceptName(const char32_t* name)
        {
            if(!IsName(name)) return false;
            ++d_pos;
            return true;
        }

        bool AcceptGroup(DelimiterRole role)
        {
            if(!IsGroup(role)) return false;
            ++d_pos;
            return true;
        }

        const std::u32string* AcceptLiteral()
        {
            const DeclParam* param = Peek();
            if(param == nullptr || param->Kind != DeclParam::Kind::Literal) return nullptr;
            ++d_pos;
            return &param->Text;
        }

        const DeclParam* AcceptNameToken()
        {
            const DeclParam* param = Peek();
            if(param == nullptr || param->Kind != DeclParam::Kind::Name) return nullptr;
            ++d_pos;
            return param;
        }

    private:
        const std::vector<DeclParam>& d_params;
        std::size_t d_pos{ 0 };
    };

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_DTD_DECLTOKENS
