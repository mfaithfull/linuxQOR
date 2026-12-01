// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/scanner/mdmode.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_MDMODE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_MDMODE

#include "src/configuration/configuration.h"

#include "src/components/data/formats/sgml/scanner/scanner.h"

namespace qor { namespace data { namespace sgml {

    inline bool Scanner::ScanDeclaration(Token& out)
    {
        Frame& top = d_frames.back();

        if(top.Kind == FrameKind::PendingDeclaration)
        {
            const std::u32string dso = DelimiterString(DelimiterRole::DSO);
            const std::u32string com = DelimiterString(DelimiterRole::COM);
            const std::u32string mdo = DelimiterString(DelimiterRole::MDO);

            if(!dso.empty() && StartsHere(dso))
            {
                Skip(dso.size());
                std::u32string name = ReadName();
                if(!dso.empty() && StartsHere(dso))
                {
                    Skip(dso.size());
                    top.Kind = FrameKind::MarkedSection;
                    top.Buffer = name;
                    out.Kind = TokenKind::MarkedSectionOpen;
                    out.Role = DelimiterRole::DSO;
                    out.Text = name;
                    return true;
                }
                d_error = true;
                top.Kind = FrameKind::Declaration;
                out.Kind = TokenKind::DeclOpen;
                out.Role = DelimiterRole::MDO;
                return true;
            }
            if(!dso.empty() && !mdo.empty() && dso.size() > mdo.size() + 2
                && std::u32string_view(dso).starts_with(std::u32string_view(mdo))
                && StartsHereAt(top.OpenPos, dso))
            {
                d_sources.back().Position = top.OpenPos + dso.size();
                const std::u32string name = dso.substr(mdo.size() + 1, dso.size() - mdo.size() - 2);
                top.Kind = FrameKind::MarkedSection;
                top.Buffer = name;
                out.Kind = TokenKind::MarkedSectionOpen;
                out.Role = DelimiterRole::DSO;
                out.Text = name;
                return true;
            }
            if(!com.empty() && StartsHere(com))
            {
                Skip(com.size());
                top.Kind = FrameKind::Comment;
                top.Buffer.clear();
                return false;
            }
            top.Kind = FrameKind::Declaration;
            out.Kind = TokenKind::DeclOpen;
            out.Role = DelimiterRole::MDO;
            return true;
        }

        return ScanDeclarationBody(out);
    }

    inline bool Scanner::ScanDeclarationBody(Token& out)
    {
        const Delimiter* match = FindDelimiter(ModeBit(RecognitionMode::GRP) | ModeBit(RecognitionMode::LIT) |
            ModeBit(RecognitionMode::REF) | ModeBit(RecognitionMode::MD) | ModeBit(RecognitionMode::CXT));

        if(match != nullptr)
        {
            switch(match->Role)
            {
            case DelimiterRole::MDC:
            {
                Skip(match->String.size());
                if(d_frames.size() > 1) d_frames.pop_back();
                else d_frames.back().Kind = FrameKind::Content;
                out.Kind = TokenKind::DeclClose;
                out.Role = DelimiterRole::MDC;
                return true;
            }
            case DelimiterRole::MDO:
            {
                Skip(match->String.size());
                d_frames.emplace_back();
                d_frames.back().Kind = FrameKind::Declaration;
                out.Kind = TokenKind::DeclOpen;
                out.Role = DelimiterRole::MDO;
                return true;
            }
            case DelimiterRole::COM:
            {
                Skip(match->String.size());
                d_frames.emplace_back();
                d_frames.back().Kind = FrameKind::Comment;
                return false;
            }
            case DelimiterRole::LIT:
            case DelimiterRole::LITA:
            {
                Skip(match->String.size());
                d_frames.emplace_back();
                d_frames.back().Kind = FrameKind::Literal;
                d_frames.back().LiteralRole = match->Role;
                out.Kind = TokenKind::LitOpen;
                out.Role = match->Role;
                return true;
            }
            case DelimiterRole::ERO:
            case DelimiterRole::CRO:
            case DelimiterRole::PERO:
            {
                return ScanRef(*match, out);
            }
            default:
            {
                Skip(match->String.size());
                out.Kind = TokenKind::Grp;
                out.Role = match->Role;
                return true;
            }
            }
        }

        const std::uint32_t code = Peek();
        if(IsNameChar(code))
        {
            std::u32string word;
            while(EnsureSource() && IsNameChar(Peek())) word.push_back(static_cast<char32_t>(Take()));
            out.Kind = TokenKind::Text;
            out.Text = word;
            return true;
        }
        if(HasClass(d_config.SyntaxReference.ClassOf(code), CharClass::SPACE))
        {
            Take();
            return false;
        }
        out.Kind = TokenKind::Text;
        out.Text.push_back(static_cast<char32_t>(Take()));
        return true;
    }

    inline bool Scanner::ScanComment(Token& out)
    {
        Frame& top = d_frames.back();
        const std::u32string com = DelimiterString(DelimiterRole::COM);
        const std::u32string mdc = DelimiterString(DelimiterRole::MDC);

        if(!com.empty() && StartsHere(com))
        {
            Skip(com.size());
            while(EnsureSource() && HasClass(d_config.SyntaxReference.ClassOf(Peek()), CharClass::SPACE)) Take();
            const bool inDeclaration = d_frames.size() >= 2 &&
                d_frames[d_frames.size() - 2].Kind == FrameKind::Declaration;
            if(!inDeclaration && !mdc.empty() && StartsHere(mdc)) Skip(mdc.size());
            out.Text = top.Buffer;
            d_frames.pop_back();
            out.Kind = TokenKind::Comment;
            out.Role = DelimiterRole::COM;
            return true;
        }
        top.Buffer.push_back(static_cast<char32_t>(Take()));
        return false;
    }

    inline bool Scanner::ScanProcessingInstruction(Token& out)
    {
        Frame& top = d_frames.back();
        const std::u32string pic = DelimiterString(DelimiterRole::PIC);

        if(!pic.empty() && StartsHere(pic))
        {
            Skip(pic.size());
            out.Text = top.Buffer;
            d_frames.pop_back();
            out.Kind = TokenKind::PI;
            out.Role = DelimiterRole::PIC;
            return true;
        }
        top.Buffer.push_back(static_cast<char32_t>(Take()));
        return false;
    }

    inline bool Scanner::ScanLiteral(Token& out)
    {
        Frame& top = d_frames.back();
        const std::u32string close = DelimiterString(top.LiteralRole);

        if(!close.empty() && StartsHere(close))
        {
            Skip(close.size());
            out.Text = top.Buffer;
            const DelimiterRole role = top.LiteralRole;
            d_frames.pop_back();
            out.Kind = TokenKind::LitClose;
            out.Role = role;
            return true;
        }
        const std::uint32_t code = Peek();
        if(HasClass(d_config.SyntaxReference.ClassOf(code), CharClass::RE | CharClass::RS))
        {
            d_error = true;
            out.Text = top.Buffer;
            const DelimiterRole role = top.LiteralRole;
            d_frames.pop_back();
            out.Kind = TokenKind::LitClose;
            out.Role = role;
            return true;
        }
        top.Buffer.push_back(static_cast<char32_t>(Take()));
        return false;
    }

    inline bool Scanner::ScanMarkedSection(Token& out)
    {
        Frame& top = d_frames.back();
        const std::u32string msc = DelimiterString(DelimiterRole::MSC);
        const std::u32string mdc = DelimiterString(DelimiterRole::MDC);

        if(!msc.empty() && StartsHere(msc))
        {
            Skip(msc.size());
            if(top.MarkedDepth > 1)
            {
                --top.MarkedDepth;
                return false;
            }
            if(!mdc.empty() && StartsHere(mdc)) Skip(mdc.size());
            d_frames.pop_back();
            out.Kind = TokenKind::MarkedSectionClose;
            out.Role = DelimiterRole::MSC;
            return true;
        }

        std::size_t nestedLen = 0;
        if(top.Buffer == U"IGNORE" && MarkedSectionNestedOpen(nestedLen))
        {
            Skip(nestedLen);
            ++top.MarkedDepth;
            return false;
        }

        std::u32string chunk;
        while(EnsureSource())
        {
            if(!msc.empty() && StartsHere(msc)) break;
            if(top.Buffer == U"IGNORE" && MarkedSectionNestedOpen(nestedLen)) break;
            chunk.push_back(static_cast<char32_t>(Take()));
        }
        if(chunk.empty())
        {
            if(!EnsureSource())
            {
                d_error = true;
                d_frames.pop_back();
                out.Kind = TokenKind::MarkedSectionClose;
                out.Role = DelimiterRole::MSC;
                return true;
            }
            return false;
        }
        out.Kind = TokenKind::Text;
        out.Text = chunk;
        return true;
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_MDMODE
