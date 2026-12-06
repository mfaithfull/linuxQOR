// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/atrulespecialize.md

#include "src/configuration/configuration.h"

#include "atrulespecialize.h"

#include <cstddef>
#include <cstdint>
#include <utility>

#include "src/components/data/formats/css/cssparse.h"

namespace qor { namespace data { namespace parser { namespace css {

    namespace {

    using ComponentValue = model::css::ComponentValue;
    using ComponentValueKind = model::css::ComponentValueKind;
    using MediaQuery = model::css::MediaQuery;
    using MediaQueryList = model::css::MediaQueryList;

    std::vector<ComponentValue> TryParse(const std::u32string& text)
    {
        try
        {
            return qor::data::css::parseComponentValues(text);
        }
        catch(...)
        {
            return std::vector<ComponentValue>();
        }
    }

    std::u32string LowerCase(const std::u32string& text)
    {
        std::u32string out = text;
        for(char32_t& c : out)
        {
            if(c >= U'A' && c <= U'Z') c += U'a' - U'A';
        }
        return out;
    }

    bool IsIdent(const ComponentValue& value, const char32_t* name)
    {
        return value.m_kind == ComponentValueKind::Ident && LowerCase(value.m_text) == name;
    }

    bool IsWhitespaceValue(const ComponentValue& value)
    {
        return value.m_kind == ComponentValueKind::Whitespace;
    }

    std::u32string StripQuotes(const std::u32string& text)
    {
        if(text.size() >= 2)
        {
            char32_t front = text.front();
            char32_t back = text.back();
            if((front == U'"' && back == U'"') || (front == U'\'' && back == U'\''))
            {
                return text.substr(1, text.size() - 2);
            }
        }
        return text;
    }

    std::vector<ComponentValue> TrimValues(const std::vector<ComponentValue>& values, size_t start, size_t end)
    {
        while(start < end && IsWhitespaceValue(values[start])) ++start;
        while(end > start && IsWhitespaceValue(values[end - 1])) --end;
        return std::vector<ComponentValue>(values.begin() + start, values.begin() + end);
    }

    MediaQueryList ParseQueryListFromValues(const std::vector<ComponentValue>& values)
    {
        MediaQueryList queries;
        if(values.empty()) return queries;

        //Split on top-level commas; component values are already nesting-aware.
        std::vector<std::pair<size_t, size_t>> segments;
        size_t segmentStart = 0;
        for(size_t index = 0; index <= values.size(); ++index)
        {
            if(index == values.size()
                || (values[index].m_kind == ComponentValueKind::Delim && values[index].m_text == U","))
            {
                segments.emplace_back(segmentStart, index);
                segmentStart = index + 1;
            }
        }

        for(const auto& segment : segments)
        {
            std::vector<ComponentValue> parts = TrimValues(values, segment.first, segment.second);
            if(parts.empty())
            {
                return MediaQueryList();
            }

            MediaQuery query;
            size_t pos = 0;

            if(IsIdent(parts[pos], U"not"))
            {
                query.m_modifier = MediaQuery::Modifier::Not;
                ++pos;
            }
            else if(IsIdent(parts[pos], U"only"))
            {
                query.m_modifier = MediaQuery::Modifier::Only;
                ++pos;
            }

            if(query.m_modifier != MediaQuery::Modifier::None)
            {
                if(pos < parts.size() && IsWhitespaceValue(parts[pos])) ++pos;
                if(pos >= parts.size())
                {
                    return MediaQueryList();
                }
            }

            if(parts[pos].m_kind == ComponentValueKind::Ident)
            {
                query.m_type = parts[pos].m_text;
                ++pos;
                if(pos < parts.size() && IsWhitespaceValue(parts[pos])) ++pos;
            }
            else if(parts[pos].m_kind == ComponentValueKind::Delim && parts[pos].m_text == U"*")
            {
                query.m_type = U"*";
                ++pos;
                if(pos < parts.size() && IsWhitespaceValue(parts[pos])) ++pos;
            }
            //else a bare (feature) query: the type text stays empty.

            query.m_condition.assign(parts.begin() + pos, parts.end());
            queries.push_back(std::move(query));
        }

        return queries;
    }

    std::u32string UrlFromFunction(const ComponentValue& value)
    {
        if(value.m_kind != ComponentValueKind::Function || LowerCase(value.m_text) != U"url")
        {
            return std::u32string();
        }

        std::vector<ComponentValue> args = TrimValues(value.m_children, 0, value.m_children.size());
        if(args.size() != 1 || args[0].m_kind != ComponentValueKind::String)
        {
            return std::u32string();
        }
        return StripQuotes(args[0].m_text);
    }

    std::u32string UrlFromToken(const ComponentValue& value)
    {
        //The url token span is the whole url(...) (D132); the inner value is
        //a raw url string, not CSS component values, so extract it as text.
        std::u32string lowered = LowerCase(value.m_text);
        if(lowered.size() < 5 || lowered.substr(0, 4) != U"url(" || lowered.back() != U')')
        {
            return std::u32string();
        }
        std::u32string inner = value.m_text.substr(4, value.m_text.size() - 5);
        size_t start = 0;
        size_t end = inner.size();
        while(start < end && (inner[start] == U' ' || inner[start] == U'\t' || inner[start] == U'\n' || inner[start] == U'\r' || inner[start] == U'\f')) ++start;
        while(end > start && (inner[end - 1] == U' ' || inner[end - 1] == U'\t' || inner[end - 1] == U'\n' || inner[end - 1] == U'\r' || inner[end - 1] == U'\f')) --end;
        return StripQuotes(inner.substr(start, end - start));
    }

    }//anonymous namespace

    MediaQueryList ParseMediaQueryList(const std::u32string& prelude)
    {
        return ParseQueryListFromValues(TryParse(prelude));
    }

    std::vector<ComponentValue> ParseSupportsCondition(const std::u32string& prelude)
    {
        std::vector<ComponentValue> values = TryParse(prelude);
        return TrimValues(values, 0, values.size());
    }

    void ParseImportParts(const std::u32string& prelude, std::u32string& url, MediaQueryList& media)
    {
        url.clear();
        media.clear();

        std::vector<ComponentValue> values = TryParse(prelude);
        size_t pos = 0;
        while(pos < values.size() && IsWhitespaceValue(values[pos])) ++pos;
        if(pos >= values.size()) return;

        const ComponentValue& first = values[pos];
        if(first.m_kind == ComponentValueKind::String)
        {
            url = StripQuotes(first.m_text);
        }
        else if(first.m_kind == ComponentValueKind::Url)
        {
            url = UrlFromToken(first);
            if(url.empty()) return;
        }
        else if(first.m_kind == ComponentValueKind::Function)
        {
            url = UrlFromFunction(first);
            if(url.empty()) return;
        }
        else
        {
            return;
        }
        ++pos;

        std::vector<ComponentValue> tail = TrimValues(values, pos, values.size());
        if(tail.empty()) return;

        //layer/supports flags are out of scope: leave the media tail empty
        //rather than mis-parsing (the canonical text still round-trips).
        for(const ComponentValue& value : tail)
        {
            if(IsIdent(value, U"layer") || IsIdent(value, U"supports"))
            {
                media.clear();
                return;
            }
        }

        media = ParseQueryListFromValues(tail);
    }

    std::u32string ParseKeyframesName(const std::u32string& prelude)
    {
        std::vector<ComponentValue> values = TryParse(prelude);
        size_t pos = 0;
        while(pos < values.size() && IsWhitespaceValue(values[pos])) ++pos;
        if(pos >= values.size()) return std::u32string();

        std::u32string name;
        if(values[pos].m_kind == ComponentValueKind::Ident)
        {
            name = values[pos].m_text;
        }
        else if(values[pos].m_kind == ComponentValueKind::String)
        {
            name = StripQuotes(values[pos].m_text);
        }
        else
        {
            return std::u32string();
        }
        ++pos;

        while(pos < values.size() && IsWhitespaceValue(values[pos])) ++pos;
        if(pos < values.size()) return std::u32string();
        return name;
    }

}}}}//qor::data::parser::css
