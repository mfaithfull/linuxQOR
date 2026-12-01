// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/sgml/emit/escape.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_ESCAPE
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_ESCAPE

#include "src/configuration/configuration.h"

#include <cstdint>
#include <string>
#include <string_view>

#include "src/components/data/formats/sgml/config/concretesyntax.h"
#include "src/components/data/formats/sgml/entities/entitymodel.h"
#include "src/components/data/formats/sgml/emit/emitoptions.h"
#include "src/components/data/formats/sgml/model/document.h"
#include "src/components/data/formats/sgml/text/utf8.h"

namespace qor { namespace data { namespace sgml {

    inline std::u32string DelimiterString(const ConcreteSyntax& config, DelimiterRole role)
    {
        for(std::size_t i = 0; i < config.GeneralDelimiters.Count; ++i)
        {
            if(config.GeneralDelimiters.Entries[i].Role == role)
            {
                const std::string_view text = config.GeneralDelimiters.Entries[i].String;
                return std::u32string(text.begin(), text.end());
            }
        }
        return std::u32string();
    }

    inline bool StartsContentDelimiter(const ConcreteSyntax& config, char32_t ch)
    {
        const DelimiterRole roles[] = {
            DelimiterRole::STAGO, DelimiterRole::ETAGO, DelimiterRole::MDO,
            DelimiterRole::PIO, DelimiterRole::ERO, DelimiterRole::CRO,
            DelimiterRole::PERO
        };
        for(DelimiterRole role : roles)
        {
            const std::u32string text = DelimiterString(config, role);
            if(!text.empty() && text[0] == ch) return true;
        }
        return false;
    }

    inline const EntityRecord* FindEntityForChar(const GeneralEntityTable* entities, char32_t ch)
    {
        if(entities == nullptr) return nullptr;
        std::u32string text;
        text.push_back(ch);
        return entities->FindByLiteral(text);
    }

    inline void AppendCharRef(std::string& out, std::uint32_t code)
    {
        out += "&#";
        out += std::to_string(static_cast<unsigned long long>(code));
        out += ";";
    }

    inline void AppendEscapedChar(std::string& out, char32_t ch, const ConcreteSyntax& config,
        const GeneralEntityTable* entities, EscapePreference preference)
    {
        static_cast<void>(config);
        if(preference != EscapePreference::CharRef)
        {
            const EntityRecord* record = FindEntityForChar(entities, ch);
            if(record != nullptr && !record->Name.empty())
            {
                out += "&";
                out += Utf8FromU32(record->Name);
                out += ";";
                return;
            }
        }
        AppendCharRef(out, static_cast<std::uint32_t>(ch));
    }

    inline bool NeedsTextEscape(const ConcreteSyntax& config, char32_t ch)
    {
        const std::uint32_t code = static_cast<std::uint32_t>(ch);
        if(config.Shunned.IsShunned(code)) return true;
        const CharClass cls = config.SyntaxReference.ClassOf(code);
        if(cls == CharClass::None || HasClass(cls, CharClass::UNUSED)) return true;
        if(ch == U'&' || ch == U'<' || ch == U'>') return true;
        return StartsContentDelimiter(config, ch);
    }

    inline bool CanUseCData(const ConcreteSyntax& config, const std::u32string& text)
    {
        const std::u32string msc = DelimiterString(config, DelimiterRole::MSC);
        const std::u32string mdc = DelimiterString(config, DelimiterRole::MDC);
        if(msc.empty() || mdc.empty()) return false;
        return text.find(msc + mdc) == std::u32string::npos;
    }

    inline bool AppendMarkedSectionOpen(std::string& out, const ConcreteSyntax& config, const std::u32string& type)
    {
        const std::u32string mdo = DelimiterString(config, DelimiterRole::MDO);
        const std::u32string dso = DelimiterString(config, DelimiterRole::DSO);
        if(mdo.empty() || dso.empty()) return false;
        if(std::u32string_view(dso).starts_with(std::u32string_view(mdo)) && dso.size() > mdo.size() + 2)
        {
            out += Utf8FromU32(dso);
            return true;
        }
        out += Utf8FromU32(mdo + dso + type + dso);
        return true;
    }

    inline bool AppendMarkedSectionClose(std::string& out, const ConcreteSyntax& config)
    {
        const std::u32string msc = DelimiterString(config, DelimiterRole::MSC);
        const std::u32string mdc = DelimiterString(config, DelimiterRole::MDC);
        if(msc.empty() || mdc.empty()) return false;
        out += Utf8FromU32(msc + mdc);
        return true;
    }

    inline void AppendTextEscaped(std::string& out, const std::u32string& text, const ConcreteSyntax& config,
        const GeneralEntityTable* entities, const EmitOptions& options, bool netContent = false)
    {
        if(options.Escape == EscapePreference::CData && text.find(U'<') != std::u32string::npos &&
            CanUseCData(config, text))
        {
            if(AppendMarkedSectionOpen(out, config, U"CDATA"))
            {
                out += Utf8FromU32(text);
                AppendMarkedSectionClose(out, config);
                return;
            }
        }
        for(char32_t ch : text)
        {
            if((netContent && ch == U'/') || NeedsTextEscape(config, ch))
            {
                AppendEscapedChar(out, ch, config, entities, options.Escape);
            }
            else
            {
                AppendUtf8(out, ch);
            }
        }
    }

    inline void AppendAttributeValue(std::string& out, const DocumentAttribute& attr,
        const ConcreteSyntax& config, const GeneralEntityTable* entities, const EmitOptions& options)
    {
        std::u32string quote = options.AttributeQuote;
        if(quote.size() != 1) quote = DelimiterString(config, DelimiterRole::LIT);
        if(quote.size() != 1 || attr.Value.find(quote[0]) != std::u32string::npos)
        {
            const std::u32string alt = DelimiterString(config, DelimiterRole::LITA);
            if(alt.size() == 1 && attr.Value.find(alt[0]) == std::u32string::npos) quote = alt;
        }
        if(quote.size() != 1) quote = U"\"";

        out += Utf8FromU32(quote);
        if(options.PreferRawSpans && !attr.RawSpan.empty())
        {
            out += Utf8FromU32(attr.RawSpan);
        }
        else
        {
            const char32_t q = quote[0];
            for(char32_t ch : attr.Value)
            {
                const std::uint32_t code = static_cast<std::uint32_t>(ch);
                const CharClass cls = config.SyntaxReference.ClassOf(code);
                if(ch == q || ch == U'&' || ch == U'<' || ch == U'>' ||
                    HasClass(cls, CharClass::RE | CharClass::RS))
                {
                    AppendEscapedChar(out, ch, config, entities, options.Escape);
                }
                else
                {
                    AppendUtf8(out, ch);
                }
            }
        }
        out += Utf8FromU32(quote);
    }

}}} //qor::data::sgml

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_SGML_EMIT_ESCAPE
