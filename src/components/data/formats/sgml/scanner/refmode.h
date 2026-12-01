// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/scanner/refmode.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_REFMODE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_REFMODE

#include "src/configuration/configuration.h"

#include "src/components/data/formats/sgml/scanner/scanner.h"

namespace qor { namespace data { namespace sgml {

    inline bool Scanner::ScanRef(const Delimiter& match, Token& out)
    {
        Skip(match.String.size());
        const std::u32string refc = DelimiterString(DelimiterRole::REFC);

        if(match.Role == DelimiterRole::CRO)
        {
            bool hex = false;
            if(EnsureSource() && (Peek() == U'x' || Peek() == U'X'))
            {
                hex = true;
                Take();
            }
            std::uint32_t number = 0;
            bool any = false;
            while(EnsureSource())
            {
                const std::uint32_t c = Peek();
                std::uint32_t digit = 0xFFFFFFFFu;
                if(c >= U'0' && c <= U'9') digit = c - U'0';
                else if(hex && c >= U'a' && c <= U'f') digit = c - U'a' + 10;
                else if(hex && c >= U'A' && c <= U'F') digit = c - U'A' + 10;
                if(digit == 0xFFFFFFFFu) break;
                number = number * (hex ? 16u : 10u) + digit;
                any = true;
                Take();
            }
            if(!refc.empty() && StartsHere(refc)) Skip(refc.size());
            if(!any)
            {
                if(hex)
                {
                    d_error = true;
                }
                else
                {
                    const std::u32string fname = ReadName();
                    if(fname.empty()) d_error = true;
                    if(!refc.empty() && StartsHere(refc)) Skip(refc.size());
                    out.Kind = TokenKind::Ref;
                    out.Role = DelimiterRole::CRO;
                    out.RefType = RefKind::CharacterReference;
                    out.RefSyntax = CharRefSyntax::Function;
                    out.Text = fname;
                    return true;
                }
            }
            out.Kind = TokenKind::Ref;
            out.Role = DelimiterRole::CRO;
            out.RefType = RefKind::CharacterReference;
            out.RefSyntax = hex ? CharRefSyntax::Hexadecimal : CharRefSyntax::Decimal;
            out.CharNumber = number;
            return true;
        }

        std::u32string name;
        if(match.Role == DelimiterRole::PERO)
        {
            while(EnsureSource() && HasClass(d_config.SyntaxReference.ClassOf(Peek()), CharClass::SPACE)) Take();
        }
        while(EnsureSource() && (IsNameChar(Peek()) || (match.Role == DelimiterRole::PERO && Peek() == U'/')))
        {
            name.push_back(static_cast<char32_t>(Take()));
        }
        const bool hasRefc = !refc.empty() && StartsHere(refc);
        if(hasRefc) Skip(refc.size());
        if(name.empty())
        {
            if(match.Role == DelimiterRole::PERO) d_error = true;
            else if(!hasRefc)
            {
                d_text.append(match.String.begin(), match.String.end());
                return false;
            }
        }

        out.Kind = TokenKind::Ref;
        out.Role = match.Role;
        out.RefType = match.Role == DelimiterRole::PERO ? RefKind::ParameterEntity : RefKind::GeneralEntity;
        out.Text = match.Role == DelimiterRole::PERO ? name : NormalizeName(name);
        return true;
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_REFMODE
