// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/scanner/scanner.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_SCANNER
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_SCANNER

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/scanner/delimitertrie.h"
#include "src/components/data/formats/sgml/scanner/tokens.h"

namespace qor { namespace data { namespace sgml {

    struct InputSource
    {
        std::u32string Text;
        std::size_t Position{ 0 };
        bool IsEntity{ false };
        bool LiteralOnly{ false };
        bool DisableShortRefs{ false };

        bool Remaining() const { return Position < Text.size(); }
    };

    class Scanner
    {
    public:
        explicit Scanner(const ConcreteSyntax& config, const ConstraintHook* hook = nullptr)
        : d_config(config), d_hook(hook != nullptr ? hook : &d_defaultHook), d_trie(config.GeneralDelimiters)
        {
            d_frames.emplace_back();
        }

        void PushSource(std::u32string text, bool isEntity = false, bool literalOnly = false, bool disableShortRefs = false)
        {
            InputSource source;
            source.Text = std::move(text);
            source.IsEntity = isEntity;
            source.LiteralOnly = literalOnly;
            source.DisableShortRefs = disableShortRefs;
            d_sources.push_back(std::move(source));
        }

        void SetShortRefsEnabled(bool enabled) { d_shortRefs = enabled; }

        void PushDeclarationSource(std::u32string text)
        {
            PushSource(std::move(text), true);
            d_frames.back().Kind = FrameKind::Declaration;
        }

        bool HadError() const { return d_error; }

        std::size_t SourcePosition() const
        {
            return d_sources.empty() ? 0 : d_sources.back().Position;
        }

        std::size_t EntityDepth() const
        {
            std::size_t depth = 0;
            for(const InputSource& source : d_sources)
            {
                if(source.IsEntity) ++depth;
            }
            return depth;
        }

        Token Next();

        bool ReadDeclaredContent(const std::u32string& endGi, std::u32string& out, bool ignoreCase = false);

    protected:
        enum class FrameKind
        {
            Content, Tag, TagClose, PendingDeclaration, Declaration, Comment,
            PI, Literal, MarkedSection, DataTag
        };

        struct Frame
        {
            FrameKind Kind{ FrameKind::Content };
            std::u32string Buffer;
            DelimiterRole LiteralRole{ DelimiterRole::LIT };
            std::vector<Attribute> Attributes;
            Attribute PendingAttribute;
            bool HasPendingAttribute{ false };
            bool PendingValue{ false };
            bool HasGI{ false };
            std::size_t Consumed{ 0 };
            std::size_t MarkedDepth{ 1 };
            std::size_t OpenPos{ 0 };
        };

        bool EnsureSource()
        {
            while(!d_sources.empty() && !d_sources.back().Remaining()) d_sources.pop_back();
            return !d_sources.empty();
        }

        std::uint32_t Peek() const
        {
            return static_cast<std::uint32_t>(d_sources.back().Text[d_sources.back().Position]);
        }

        std::uint32_t Take()
        {
            return static_cast<std::uint32_t>(d_sources.back().Text[d_sources.back().Position++]);
        }

        bool StartsHere(const std::u32string& s) const
        {
            const InputSource& src = d_sources.back();
            if(src.Position + s.size() > src.Text.size()) return false;
            for(std::size_t i = 0; i < s.size(); ++i)
            {
                if(src.Text[src.Position + i] != s[i]) return false;
            }
            return true;
        }

        void Skip(std::size_t count) { d_sources.back().Position += count; }

        bool StartsHereAt(std::size_t pos, const std::u32string& s) const
        {
            const InputSource& src = d_sources.back();
            if(pos + s.size() > src.Text.size()) return false;
            for(std::size_t i = 0; i < s.size(); ++i)
            {
                if(src.Text[pos + i] != s[i]) return false;
            }
            return true;
        }

        std::u32string DelimiterString(DelimiterRole role) const
        {
            for(std::size_t i = 0; i < d_config.GeneralDelimiters.Count; ++i)
            {
                if(d_config.GeneralDelimiters.Entries[i].Role == role)
                {
                    const std::string_view sv = d_config.GeneralDelimiters.Entries[i].String;
                    return std::u32string(sv.begin(), sv.end());
                }
            }
            return std::u32string();
        }

        bool IsNameStart(std::uint32_t code) const
        {
            const CharClass cls = d_config.SyntaxReference.ClassOf(code);
            if(HasClass(cls, CharClass::UCLetter | CharClass::LCLetter)) return true;
            if(d_config.Naming.UCNMSTRT.Contains(code) || d_config.Naming.LCNMSTRT.Contains(code)) return true;
            return false;
        }

        bool IsNameChar(std::uint32_t code) const
        {
            if(IsNameStart(code)) return true;
            const CharClass cls = d_config.SyntaxReference.ClassOf(code);
            if(HasClass(cls, CharClass::Digit)) return true;
            if(d_config.Naming.UCNMCHAR.Contains(code) || d_config.Naming.LCNMCHAR.Contains(code)) return true;
            return false;
        }

        std::u32string ReadName()
        {
            std::u32string name;
            while(EnsureSource() && IsNameChar(Peek())) name.push_back(static_cast<char32_t>(Take()));
            if(name.size() > static_cast<std::size_t>(d_config.Quantities.Get(Quantity::NAMELEN))) d_error = true;
            return name;
        }

        std::u32string NormalizeName(const std::u32string& name) const
        {
            if(!d_config.Naming.NameCaseGeneral) return name;
            std::u32string out = name;
            for(char32_t& ch : out)
            {
                if(ch >= U'A' && ch <= U'Z') ch += 32;
            }
            return out;
        }

        const Delimiter* FindDelimiter(std::uint32_t activeModes) const
        {
            return d_trie.LongestMatch(d_sources.back().Text, d_sources.back().Position,
                activeModes, *d_hook);
        }

        bool MarkedSectionNestedOpen(std::size_t& len) const
        {
            const std::u32string mdo = DelimiterString(DelimiterRole::MDO);
            const std::u32string dso = DelimiterString(DelimiterRole::DSO);
            if(mdo.empty() || dso.empty()) return false;
            if(std::u32string_view(dso).starts_with(std::u32string_view(mdo)))
            {
                if(StartsHere(dso)) { len = dso.size(); return true; }
                return false;
            }
            const std::u32string combo = mdo + dso;
            if(StartsHere(combo)) { len = combo.size(); return true; }
            return false;
        }

        const ConcreteSyntax& d_config;
        ConstraintHook d_defaultHook;
        const ConstraintHook* d_hook;
        DelimiterTrie d_trie;
        std::vector<InputSource> d_sources;
        std::vector<Frame> d_frames;
        std::u32string d_text;
        bool d_shortRefs{ false };
        bool d_error{ false };

        Token MakeText(void);

        bool ScanTag(Token& out);
        bool ScanRef(const Delimiter& match, Token& out);
        bool ScanDeclaration(Token& out);
        bool ScanDeclarationBody(Token& out);
        bool ScanComment(Token& out);
        bool ScanProcessingInstruction(Token& out);
        bool ScanLiteral(Token& out);
        bool ScanMarkedSection(Token& out);
    };

    inline Token Scanner::MakeText(void)
    {
        Token token;
        token.Kind = TokenKind::Text;
        token.Text.swap(d_text);
        return token;
    }

    inline Token Scanner::Next()
    {
        for(;;)
        {
            if(!EnsureSource())
            {
                if(!d_text.empty()) return MakeText();
                if(d_frames.size() > 1)
                {
                    d_error = true;
                    d_frames.pop_back();
                    continue;
                }
                Token token;
                token.Kind = TokenKind::EndOfInput;
                return token;
            }

            const std::uint32_t code = Peek();
            if(d_config.Shunned.IsShunned(code))
            {
                if(!d_text.empty()) return MakeText();
                Take();
                Token token;
                token.Kind = TokenKind::ShunnedChar;
                token.Text.push_back(static_cast<char32_t>(code));
                return token;
            }

            Frame& top = d_frames.back();
            switch(top.Kind)
            {
            case FrameKind::Content:
            {
                if(d_sources.back().LiteralOnly)
                {
                    d_text.push_back(static_cast<char32_t>(Take()));
                    continue;
                }

                if(d_shortRefs && !d_sources.back().DisableShortRefs && d_config.ShortRefs.Count > 0)
                {
                    std::size_t bestLen = 0;
                    for(std::size_t i = 0; i < d_config.ShortRefs.Count; ++i)
                    {
                        const std::u32string sv(d_config.ShortRefs.Strings[i].begin(), d_config.ShortRefs.Strings[i].end());
                        if(sv.size() > bestLen && StartsHere(sv)) bestLen = sv.size();
                    }
                    if(bestLen > 0)
                    {
                        if(!d_text.empty()) return MakeText();
                        Token token;
                        token.Kind = TokenKind::Ref;
                        token.RefType = RefKind::ShortRef;
                        for(std::size_t i = 0; i < bestLen; ++i)
                        {
                            token.Text.push_back(static_cast<char32_t>(d_sources.back().Text[d_sources.back().Position + i]));
                        }
                        Skip(bestLen);
                        return token;
                    }
                }

                const Delimiter* match = FindDelimiter(ModeBit(RecognitionMode::TAG) | ModeBit(RecognitionMode::REF) |
                    ModeBit(RecognitionMode::MD) | ModeBit(RecognitionMode::PI));
                if(match != nullptr)
                {
                    const std::size_t len = match->String.size();
                    switch(match->Role)
                    {
                    case DelimiterRole::STAGO:
                        if(!d_text.empty()) return MakeText();
                        Skip(len);
                        d_frames.emplace_back();
                        d_frames.back().Kind = FrameKind::Tag;
                        continue;
                    case DelimiterRole::ETAGO:
                        if(!d_text.empty()) return MakeText();
                        Skip(len);
                        d_frames.emplace_back();
                        d_frames.back().Kind = FrameKind::TagClose;
                        continue;
                    case DelimiterRole::MDO:
                        if(!d_text.empty()) return MakeText();
                        Skip(len);
                        d_frames.emplace_back();
                        d_frames.back().Kind = FrameKind::PendingDeclaration;
                        d_frames.back().OpenPos = d_sources.back().Position - len;
                        continue;
                    case DelimiterRole::PIO:
                        if(!d_text.empty()) return MakeText();
                        Skip(len);
                        d_frames.emplace_back();
                        d_frames.back().Kind = FrameKind::PI;
                        continue;
                    case DelimiterRole::ERO:
                    case DelimiterRole::CRO:
                        if(!d_text.empty()) return MakeText();
                        {
                            Token token;
                            if(ScanRef(*match, token)) return token;
                            continue;
                        }
                    case DelimiterRole::NET:
                        if(d_hook->Accept(DelimiterRole::NET, ContextConstraint::ELEM))
                        {
                            if(!d_text.empty()) return MakeText();
                            Skip(len);
                            Token token;
                            token.Kind = TokenKind::NetTag;
                            token.Role = DelimiterRole::NET;
                            return token;
                        }
                        break;
                    default:
                        break;
                    }
                }

                if(d_config.Features.DataTag)
                {
                    const std::u32string dtgo = DelimiterString(DelimiterRole::DTGO);
                    if(!dtgo.empty() && StartsHere(dtgo))
                    {
                        if(!d_text.empty()) return MakeText();
                        Skip(dtgo.size());
                        d_frames.emplace_back();
                        d_frames.back().Kind = FrameKind::DataTag;
                        Token token;
                        token.Kind = TokenKind::DataTagOpen;
                        token.Role = DelimiterRole::DTGO;
                        return token;
                    }
                }

                if(HasClass(d_config.SyntaxReference.ClassOf(code), CharClass::SEPCHAR))
                {
                    Take();
                    d_text.push_back(U' ');
                    continue;
                }
                d_text.push_back(static_cast<char32_t>(Take()));
                continue;
            }

            case FrameKind::Tag:
            case FrameKind::TagClose:
            {
                Token token;
                if(ScanTag(token)) return token;
                continue;
            }

            case FrameKind::PendingDeclaration:
            case FrameKind::Declaration:
            {
                Token token;
                if(ScanDeclaration(token)) return token;
                continue;
            }

            case FrameKind::Comment:
            {
                Token token;
                if(ScanComment(token)) return token;
                continue;
            }

            case FrameKind::PI:
            {
                Token token;
                if(ScanProcessingInstruction(token)) return token;
                continue;
            }

            case FrameKind::Literal:
            {
                Token token;
                if(ScanLiteral(token)) return token;
                continue;
            }

            case FrameKind::MarkedSection:
            {
                Token token;
                if(ScanMarkedSection(token)) return token;
                continue;
            }

            case FrameKind::DataTag:
            {
                const std::u32string dtgc = DelimiterString(DelimiterRole::DTGC);
                if(!dtgc.empty() && StartsHere(dtgc))
                {
                    if(!d_text.empty()) return MakeText();
                    Skip(dtgc.size());
                    d_frames.pop_back();
                    Token token;
                    token.Kind = TokenKind::DataTagClose;
                    token.Role = DelimiterRole::DTGC;
                    return token;
                }
                d_text.push_back(static_cast<char32_t>(Take()));
                continue;
            }

            default:
                d_error = true;
                d_frames.pop_back();
                continue;
            }
        }
    }

    inline bool Scanner::ReadDeclaredContent(const std::u32string& endGi, std::u32string& out, bool ignoreCase)
    {
        const std::u32string etago = DelimiterString(DelimiterRole::ETAGO);
        const std::u32string tagc = DelimiterString(DelimiterRole::TAGC);
        const std::u32string close = etago + endGi + tagc;
        out.clear();
        if(close.empty())
        {
            d_error = true;
            return false;
        }
        for(;;)
        {
            if(!EnsureSource())
            {
                d_error = true;
                return false;
            }
            InputSource& src = d_sources.back();
            std::size_t found = std::u32string::npos;
            for(std::size_t p = src.Position; p + close.size() <= src.Text.size(); ++p)
            {
                bool ok = true;
                for(std::size_t k = 0; k < close.size(); ++k)
                {
                    char32_t c = src.Text[p + k];
                    char32_t w = close[k];
                    if(ignoreCase)
                    {
                        if(c >= U'A' && c <= U'Z') c += 32;
                        if(w >= U'A' && w <= U'Z') w += 32;
                    }
                    if(c != w) { ok = false; break; }
                }
                if(ok) { found = p; break; }
            }
            if(found != std::u32string::npos)
            {
                out.append(src.Text, src.Position, found - src.Position);
                src.Position = found + close.size();
                return true;
            }
            out.append(src.Text, src.Position, std::u32string::npos);
            src.Position = src.Text.size();
        }
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_SCANNER_SCANNER
