// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/scanner/tagmode.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_TAGMODE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_TAGMODE

#include "src/configuration/configuration.h"

#include "src/components/data/formats/sgml/scanner/scanner.h"

namespace qor { namespace data { namespace sgml {

    inline bool Scanner::ScanTag(Token& out)
    {
        Frame& top = d_frames.back();
        const std::uint32_t code = Peek();
        const std::u32string tagc = DelimiterString(DelimiterRole::TAGC);
        const std::u32string net = DelimiterString(DelimiterRole::NET);
        const std::u32string vi = DelimiterString(DelimiterRole::VI);

        if(top.Kind == FrameKind::TagClose)
        {
            if(!top.HasGI)
            {
                if(IsNameStart(code))
                {
                    top.Buffer = NormalizeName(ReadName());
                    top.HasGI = true;
                }
                else if(d_config.Features.ShortTag && !tagc.empty() && StartsHere(tagc))
                {
                    Skip(tagc.size());
                    out.Kind = TokenKind::TagClose;
                    out.Role = DelimiterRole::TAGC;
                    out.Text.clear();
                    d_frames.pop_back();
                    return true;
                }
                else
                {
                    d_error = true;
                    d_frames.pop_back();
                }
                return false;
            }
            if(!tagc.empty() && StartsHere(tagc))
            {
                Skip(tagc.size());
                out.Kind = TokenKind::TagClose;
                out.Role = DelimiterRole::TAGC;
                out.Text = top.Buffer;
                d_frames.pop_back();
                return true;
            }
            if(HasClass(d_config.SyntaxReference.ClassOf(code), CharClass::SPACE))
            {
                Take();
                return false;
            }
            d_error = true;
            d_frames.pop_back();
            return false;
        }

        if(!top.HasGI)
        {
            if(IsNameStart(code))
            {
                top.Buffer = NormalizeName(ReadName());
                top.HasGI = true;
                top.Consumed += top.Buffer.size();
            }
            else if(d_config.Features.ShortTag && !tagc.empty() && StartsHere(tagc))
            {
                Skip(tagc.size());
                out.Kind = TokenKind::TagOpen;
                out.Role = DelimiterRole::TAGC;
                out.Text.clear();
                out.Attributes = top.Attributes;
                d_frames.pop_back();
                return true;
            }
            else if(HasClass(d_config.SyntaxReference.ClassOf(code), CharClass::SPACE))
            {
                Take();
            }
            else
            {
                d_error = true;
                d_frames.pop_back();
            }
            return false;
        }

        const Delimiter* match = FindDelimiter(ModeBit(RecognitionMode::TAG) | ModeBit(RecognitionMode::LIT) |
            ModeBit(RecognitionMode::REF));
        if(match != nullptr)
        {
            switch(match->Role)
            {
            case DelimiterRole::TAGC:
            {
                Skip(match->String.size());
                if(top.HasPendingAttribute) top.Attributes.push_back(top.PendingAttribute);
                if(top.Consumed > static_cast<std::size_t>(d_config.Quantities.Get(Quantity::TAGLEN))) d_error = true;
                out.Kind = TokenKind::TagOpen;
                out.Role = DelimiterRole::TAGC;
                out.Text = top.Buffer;
                out.Attributes = top.Attributes;
                d_frames.pop_back();
                return true;
            }
            case DelimiterRole::NET:
            {
                Skip(match->String.size());
                if(!tagc.empty() && StartsHere(tagc))
                {
                    Skip(tagc.size());
                    if(top.HasPendingAttribute) top.Attributes.push_back(top.PendingAttribute);
                    out.Kind = TokenKind::EmptyTag;
                    out.Role = DelimiterRole::NET;
                    out.Text = top.Buffer;
                    out.Attributes = top.Attributes;
                    d_frames.pop_back();
                    return true;
                }
                if(d_hook->CanBeEmpty(top.Buffer))
                {
                    if(top.HasPendingAttribute) top.Attributes.push_back(top.PendingAttribute);
                    out.Kind = TokenKind::NetTag;
                    out.Role = DelimiterRole::NET;
                    out.Text = top.Buffer;
                    out.Attributes = top.Attributes;
                    d_frames.pop_back();
                    return true;
                }
                d_error = true;
                d_frames.pop_back();
                return false;
            }
            case DelimiterRole::VI:
            {
                Skip(match->String.size());
                if(!top.HasPendingAttribute) d_error = true;
                top.PendingValue = true;
                top.Consumed += match->String.size();
                return false;
            }
            case DelimiterRole::LIT:
            case DelimiterRole::LITA:
            {
                const std::u32string open(match->String.begin(), match->String.end());
                Skip(open.size());
                std::u32string value;
                bool closed = false;
                while(EnsureSource())
                {
                    if(StartsHere(open))
                    {
                        Skip(open.size());
                        closed = true;
                        break;
                    }
                    const std::uint32_t c = Peek();
                    if(HasClass(d_config.SyntaxReference.ClassOf(c), CharClass::RE | CharClass::RS)) break;
                    value.push_back(static_cast<char32_t>(Take()));
                }
                if(!closed) d_error = true;
                if(top.HasPendingAttribute)
                {
                    if(top.PendingAttribute.Spec != AttributeSpec::Default) top.PendingAttribute.Spec = AttributeSpec::Literal;
                    top.PendingAttribute.Value = value;
                }
                else
                {
                    d_error = true;
                }
                top.PendingValue = false;
                top.Consumed += value.size() + open.size() * 2;
                return false;
            }
            case DelimiterRole::ERO:
            case DelimiterRole::CRO:
            {
                return ScanRef(*match, out);
            }
            default:
                break;
            }
        }

        if(code == U'#' && top.HasPendingAttribute && top.PendingValue && d_config.Features.ShortTag)
        {
            Take();
            std::u32string dname = NormalizeName(ReadName());
            top.PendingAttribute.Spec = AttributeSpec::Default;
            top.PendingAttribute.Value = U"#" + dname;
            top.Consumed += dname.size() + 1;
            return false;
        }
        if(IsNameStart(code))
        {
            std::u32string name = ReadName();
            top.Consumed += name.size();
            if(top.HasPendingAttribute && top.PendingValue)
            {
                top.PendingAttribute.Spec = AttributeSpec::Name;
                top.PendingAttribute.Value = name;
                top.PendingValue = false;
            }
            else
            {
                if(top.HasPendingAttribute) top.Attributes.push_back(top.PendingAttribute);
                top.PendingAttribute = Attribute();
                top.PendingAttribute.Name = NormalizeName(name);
                top.PendingAttribute.Spec = AttributeSpec::Omitted;
                top.HasPendingAttribute = true;
            }
            return false;
        }
        if(HasClass(d_config.SyntaxReference.ClassOf(code), CharClass::SPACE))
        {
            Take();
            return false;
        }
        d_error = true;
        Take();
        return false;
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_TAGMODE
