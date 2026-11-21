// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"
#include "value.h"
#include "../../nodes/value.h"
#include "../../../model/value.h"
#include "../../../model/string.h"
#include "../../../model/number.h"
#include "../../../model/_true.h"
#include "../../../model/_false.h"
#include "../../../model/_null.h"
#include "../../../model/mapping.h"
#include "../../../model/pair.h"
#include "../../../model/sequence.h"

namespace qor { namespace protocols { namespace yaml {

namespace {

void AppendUTF8(std::string& out, uint32_t cp)
{
    if(cp < 0x80)
    {
        out.push_back(static_cast<char>(cp));
    }
    else if(cp < 0x800)
    {
        out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
    else if(cp < 0x10000)
    {
        out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
    else
    {
        out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
}

bool IsHexDigit(uint32_t c)
{
    return (c>='0' && c<='9') || (c>='a' && c<='f') || (c>='A' && c<='F');
}

uint32_t HexValue(uint32_t c)
{
    if(c>='0' && c<='9') return c-'0';
    if(c>='a' && c<='f') return 10 + (c-'a');
    return 10 + (c-'A');
}

bool ToNumber(const std::string& t, double& d)
{
    if(t.empty())
    {
        return false;
    }
    size_t i = 0;
    bool negative = false;
    if(t[0] == '+' || t[0] == '-')
    {
        negative = (t[0] == '-');
        i = 1;
    }
    if(i >= t.size())
    {
        return false;
    }
    if(t[i] == '.' && i + 1 < t.size())
    {
        const std::string rest = t.substr(i + 1);
        if(rest == "inf" || rest == "Inf" || rest == "INF")
        {
            d = negative ? -INFINITY : INFINITY;
            return true;
        }
        if(rest == "nan" || rest == "NaN" || rest == "NAN")
        {
            d = NAN;
            return true;
        }
    }
    if(t[i] == '0' && i + 2 < t.size())
    {
        const char radixChar = static_cast<char>(std::tolower(static_cast<unsigned char>(t[i + 1])));
        const size_t digitsStart = i + 2;
        if(radixChar == 'x')
        {
            for(size_t k = digitsStart; k < t.size(); ++k)
            {
                if(!IsHexDigit(static_cast<uint32_t>(t[k])))
                {
                    return false;
                }
            }
            d = static_cast<double>(std::strtoll(t.c_str() + digitsStart, nullptr, 16));
            if(negative)
            {
                d = -d;
            }
            return true;
        }
        if(radixChar == 'o')
        {
            for(size_t k = digitsStart; k < t.size(); ++k)
            {
                if(t[k] < '0' || t[k] > '7')
                {
                    return false;
                }
            }
            d = static_cast<double>(std::strtoll(t.c_str() + digitsStart, nullptr, 8));
            if(negative)
            {
                d = -d;
            }
            return true;
        }
    }
    size_t j = i;
    bool intDigits = false;
    while(j < t.size() && std::isdigit(static_cast<unsigned char>(t[j])))
    {
        ++j;
        intDigits = true;
    }
    bool fracDigits = false;
    if(j < t.size() && t[j] == '.')
    {
        ++j;
        while(j < t.size() && std::isdigit(static_cast<unsigned char>(t[j])))
        {
            ++j;
            fracDigits = true;
        }
    }
    if(!intDigits && !fracDigits)
    {
        return false;
    }
    if(j < t.size() && (t[j] == 'e' || t[j] == 'E'))
    {
        ++j;
        if(j < t.size() && (t[j] == '+' || t[j] == '-'))
        {
            ++j;
        }
        bool expDigits = false;
        while(j < t.size() && std::isdigit(static_cast<unsigned char>(t[j])))
        {
            ++j;
            expDigits = true;
        }
        if(!expDigits)
        {
            return false;
        }
    }
    if(j != t.size())
    {
        return false;
    }
    d = std::strtod(t.c_str(), nullptr);
    return true;
}

//A whole-buffer YAML scanner. It owns a read position over the buffered code
//points and builds the qor::protocols::model::yaml object tree directly. It is
//lenient: malformed constructs are skipped rather than thrown on, and flow
//collections left open at the end of the stream are closed implicitly.
struct Scanner
{
    const std::vector<uint32_t>& s;
    size_t p{0};
    std::map<std::string, ref_of<model::yaml::Value>::type> anchors;

    static const size_t npos = ~(static_cast<size_t>(0));

    explicit Scanner(const std::vector<uint32_t>& buffer) : s(buffer){ }

    bool Eof() const { return p >= s.size(); }
    uint32_t C() const { return (p < s.size()) ? s[p] : 0; }
    uint32_t At(size_t n) const { return ((p + n) < s.size()) ? s[p + n] : 0; }

    static bool IsSpace(uint32_t c) { return c == ' ' || c == '\t'; }
    static bool IsEol(uint32_t c) { return c == '\n' || c == '\r'; }

    bool AtComment() const
    {
        if(C() != '#')
        {
            return false;
        }
        if(p == 0)
        {
            return true;
        }
        const uint32_t prev = s[p - 1];
        return IsSpace(prev) || IsEol(prev);
    }

    void SkipRestOfLine()
    {
        while(!Eof() && !IsEol(C()))
        {
            ++p;
        }
    }

    void SkipEol()
    {
        if(C() == '\r' && At(1) == '\n')
        {
            ++p;
        }
        if(!Eof() && IsEol(C()))
        {
            ++p;
        }
    }

    void SkipInlineWS()
    {
        while(!Eof() && IsSpace(C()))
        {
            ++p;
        }
        if(AtComment())
        {
            SkipRestOfLine();
        }
    }

    //Skip spaces, tabs, line breaks and comments, crossing lines freely.
    void SkipWS()
    {
        while(!Eof())
        {
            if(IsSpace(C()))
            {
                ++p;
                continue;
            }
            if(C() == '#')
            {
                SkipRestOfLine();
                continue;
            }
            if(IsEol(C()))
            {
                SkipEol();
                continue;
            }
            break;
        }
    }

    //Skip blank lines and whole-line comments, landing on the next content
    //character or end of stream.
    void SkipBlankLines()
    {
        while(!Eof())
        {
            while(!Eof() && IsSpace(C()))
            {
                ++p;
            }
            if(!Eof() && C() == '#')
            {
                SkipRestOfLine();
                continue;
            }
            if(!Eof() && IsEol(C()))
            {
                SkipEol();
                continue;
            }
            break;
        }
    }

    size_t LineStart() const
    {
        size_t i = p;
        while(i > 0 && !IsEol(s[i - 1]))
        {
            --i;
        }
        return i;
    }

    size_t Column() const { return p - LineStart(); }

    size_t LineIndent() const
    {
        size_t i = LineStart();
        while(i < s.size() && IsSpace(s[i]))
        {
            ++i;
        }
        return i - LineStart();
    }

    bool LineStartsWith(const char* text) const
    {
        const size_t len = std::strlen(text);
        if(p + len > s.size())
        {
            return false;
        }
        for(size_t k = 0; k < len; ++k)
        {
            if(s[p + k] != static_cast<uint32_t>(text[k]))
            {
                return false;
            }
        }
        if(p + len >= s.size())
        {
            return true;
        }
        return IsSpace(s[p + len]) || IsEol(s[p + len]);
    }

    bool IsBlankOrEof()
    {
        SkipBlankLines();
        return Eof();
    }

    //Position on the current line where a key separating ':' sits, or npos if
    //the line does not open a block mapping. Quoted spans are skipped.
    size_t KeyColon() const
    {
        size_t i = p;
        if(i < s.size() && s[i] == '?' && (i + 1 >= s.size() || IsSpace(s[i + 1]) || IsEol(s[i + 1])))
        {
            ++i;
            while(i < s.size() && IsSpace(s[i]))
            {
                ++i;
            }
        }
        while(i < s.size())
        {
            const uint32_t c = s[i];
            if(IsEol(c))
            {
                return npos;
            }
            if(c == '"')
            {
                ++i;
                while(i < s.size() && s[i] != '"')
                {
                    if(IsEol(s[i]))
                    {
                        return npos;
                    }
                    if(s[i] == '\\' && i + 1 < s.size())
                    {
                        ++i;
                    }
                    ++i;
                }
                if(i < s.size())
                {
                    ++i;
                }
                continue;
            }
            if(c == '\'')
            {
                ++i;
                while(i < s.size())
                {
                    if(IsEol(s[i]))
                    {
                        return npos;
                    }
                    if(s[i] == '\'')
                    {
                        if(i + 1 < s.size() && s[i + 1] == '\'')
                        {
                            ++i;
                            ++i;
                            continue;
                        }
                        ++i;
                        break;
                    }
                    ++i;
                }
                continue;
            }
            if(c == ':' && (i + 1 >= s.size() || IsSpace(s[i + 1]) || IsEol(s[i + 1])))
            {
                return i;
            }
            ++i;
        }
        return npos;
    }

    bool LineStructural() const
    {
        if(Eof())
        {
            return true;
        }
        if(LineStartsWith("---") || LineStartsWith("..."))
        {
            return true;
        }
        if(C() == '-' && (At(1) == 0 || IsSpace(At(1)) || IsEol(At(1))))
        {
            return true;
        }
        if(KeyColon() != npos)
        {
            return true;
        }
        return false;
    }

    bool IsDocMarker() const
    {
        return LineStartsWith("---") || LineStartsWith("...");
    }

    //--------- model construction ---------

    ref_of<model::yaml::Value>::type MakeValue() const
    {
        return new_ref<model::yaml::Value>();
    }

    ref_of<model::yaml::Value>::type MakeNull() const
    {
        auto v = MakeValue();
        model::yaml::_Null n;
        v->SetValue(polymorphic<model::yaml::ValueModel>(n));
        return v;
    }

    ref_of<model::yaml::Value>::type MakeBool(bool b) const
    {
        auto v = MakeValue();
        if(b)
        {
            model::yaml::_True t;
            v->SetValue(polymorphic<model::yaml::ValueModel>(t));
        }
        else
        {
            model::yaml::_False f;
            v->SetValue(polymorphic<model::yaml::ValueModel>(f));
        }
        return v;
    }

    ref_of<model::yaml::Value>::type MakeString(const std::string& text) const
    {
        auto v = MakeValue();
        model::yaml::String str;
        str.SetValue(text);
        v->SetValue(polymorphic<model::yaml::ValueModel>(str));
        return v;
    }

    ref_of<model::yaml::Value>::type MakeNumber(double d) const
    {
        auto v = MakeValue();
        model::yaml::Number n;
        n.SetValue(d);
        v->SetValue(polymorphic<model::yaml::ValueModel>(n));
        return v;
    }

    ref_of<model::yaml::Value>::type Wrap(const ref_of<model::yaml::Mapping>::type& m) const
    {
        auto v = MakeValue();
        v->SetValue(polymorphic<model::yaml::ValueModel>(*m));
        return v;
    }

    ref_of<model::yaml::Value>::type Wrap(const ref_of<model::yaml::Sequence>::type& seq) const
    {
        auto v = MakeValue();
        v->SetValue(polymorphic<model::yaml::ValueModel>(*seq));
        return v;
    }

    ref_of<model::yaml::Value>::type ResolveScalar(const std::string& text, const std::string& tag)
    {
        if(tag == "!!null" || tag == "!null")
        {
            return MakeNull();
        }
        if(tag == "!!str" || tag == "!str")
        {
            return MakeString(text);
        }
        if(tag == "!!bool" || tag == "!bool")
        {
            return MakeBool(text == "true" || text == "True" || text == "TRUE");
        }
        if(tag == "!!int" || tag == "!int" || tag == "!!float" || tag == "!float")
        {
            double d = 0.0;
            if(ToNumber(text, d))
            {
                return MakeNumber(d);
            }
            return MakeString(text);
        }
        if(text.empty() || text == "~" || text == "null" || text == "Null" || text == "NULL")
        {
            return MakeNull();
        }
        if(text == "true" || text == "True" || text == "TRUE")
        {
            return MakeBool(true);
        }
        if(text == "false" || text == "False" || text == "FALSE")
        {
            return MakeBool(false);
        }
        double d = 0.0;
        if(ToNumber(text, d))
        {
            return MakeNumber(d);
        }
        return MakeString(text);
    }

    //--------- scalars ---------

    //p on the opening '"'; consumes through the closing quote (lenient).
    void ParseDoubleQuoted(std::string& out)
    {
        ++p;
        while(!Eof() && C() != '"')
        {
            const uint32_t c = C();
            if(c == '\\')
            {
                ++p;
                if(Eof())
                {
                    break;
                }
                const uint32_t e = C();
                ++p;
                switch(e)
                {
                case 'n': out.push_back('\n'); break;
                case 't': out.push_back('\t'); break;
                case 'r': out.push_back('\r'); break;
                case 'b': out.push_back('\b'); break;
                case 'f': out.push_back('\f'); break;
                case 'v': out.push_back('\v'); break;
                case 'a': out.push_back('\a'); break;
                case '0': out.push_back('\0'); break;
                case 'e': out.push_back(static_cast<char>(0x1B)); break;
                case 'N': AppendUTF8(out, 0x85); break;
                case '_': AppendUTF8(out, 0xA0); break;
                case '\\': out.push_back('\\'); break;
                case '"': out.push_back('"'); break;
                case '/': out.push_back('/'); break;
                case '\r': SkipEol(); break;
                case '\n': SkipEol(); while(!Eof() && IsSpace(C())) { ++p; } out.push_back(' '); break;
                case 'x': case 'u': case 'U':
                {
                    const size_t digits = (e == 'x') ? 2 : ((e == 'u') ? 4 : 8);
                    uint32_t v = 0;
                    size_t k = 0;
                    while(k < digits && !Eof() && IsHexDigit(C()))
                    {
                        v = (v * 16) + HexValue(C());
                        ++p;
                        ++k;
                    }
                    AppendUTF8(out, v);
                    break;
                }
                default: AppendUTF8(out, e); break;
                }
                continue;
            }
            if(IsEol(c))
            {
                SkipEol();
                while(!Eof() && IsSpace(C()))
                {
                    ++p;
                }
                out.push_back(' ');
                continue;
            }
            AppendUTF8(out, c);
            ++p;
        }
        if(!Eof() && C() == '"')
        {
            ++p;
        }
    }

    //p on the opening '''; consumes through the closing quote (lenient).
    //A doubled quote is an escaped single quote.
    void ParseSingleQuoted(std::string& out)
    {
        ++p;
        while(!Eof())
        {
            const uint32_t c = C();
            if(c == '\'')
            {
                if(At(1) == '\'')
                {
                    out.push_back('\'');
                    p += 2;
                    continue;
                }
                break;
            }
            if(IsEol(c))
            {
                SkipEol();
                while(!Eof() && IsSpace(C()))
                {
                    ++p;
                }
                out.push_back(' ');
                continue;
            }
            AppendUTF8(out, c);
            ++p;
        }
        if(!Eof() && C() == '\'')
        {
            ++p;
        }
    }

    void ParsePlain(std::string& out, size_t parentCol, bool inFlow)
    {
        while(!Eof())
        {
            const uint32_t c = C();
            if(IsEol(c))
            {
                const size_t save = p;
                SkipEol();
                SkipBlankLines();
                if(Eof() || LineStructural())
                {
                    p = save;
                    break;
                }
                if(inFlow || Column() > parentCol)
                {
                    out.push_back(' ');
                    continue;
                }
                p = save;
                break;
            }
            if(AtComment())
            {
                break;
            }
            if(inFlow && (c == ',' || c == '[' || c == ']' || c == '{' || c == '}'))
            {
                break;
            }
            if(c == ':')
            {
                const uint32_t n = At(1);
                const bool flowStop = inFlow && (n == ',' || n == '}' || n == ']' || n == '[' || n == '{');
                if(n == 0 || IsSpace(n) || IsEol(n) || flowStop)
                {
                    break;
                }
            }
            AppendUTF8(out, c);
            ++p;
        }
        //Plain scalars cannot end in whitespace; folding may have added a space.
        while(!out.empty() && (out.back() == ' ' || out.back() == '\t'))
        {
            out.pop_back();
        }
    }

    //--------- properties (anchors, aliases, tags) ---------

    void ParseProps(std::string& tag, std::string& anchor)
    {
        for(;;)
        {
            if(C() == '&')
            {
                ++p;
                std::string name;
                while(!Eof() && !IsSpace(C()) && !IsEol(C()) && C() != ':' && C() != ','
                      && C() != '}' && C() != ']' && C() != '{' && C() != '[')
                {
                    AppendUTF8(name, C());
                    ++p;
                }
                anchor = name;
            }
            else if(C() == '!')
            {
                ++p;
                if(!Eof() && C() == '<')
                {
                    ++p;
                    while(!Eof() && C() != '>')
                    {
                        ++p;
                    }
                    if(!Eof())
                    {
                        ++p;
                    }
                    tag = "!<>";
                }
                else
                {
                    std::string t;
                    while(!Eof() && !IsSpace(C()) && !IsEol(C()) && C() != ',' && C() != '}' && C() != ']')
                    {
                        AppendUTF8(t, C());
                        ++p;
                    }
                    tag = t;
                }
            }
            else
            {
                break;
            }
            const size_t save = p;
            SkipInlineWS();
            if(p == save)
            {
                break;
            }
        }
    }

    ref_of<model::yaml::Value>::type ParseAlias()
    {
        ++p;
        std::string name;
        while(!Eof() && !IsSpace(C()) && !IsEol(C()) && C() != ':' && C() != ','
              && C() != '}' && C() != ']')
        {
            AppendUTF8(name, C());
            ++p;
        }
        auto v = MakeValue();
        auto it = anchors.find(name);
        if(it != anchors.end())
        {
            v->SetValue(it->second->GetValue());
        }
        return v;
    }

    ref_of<model::yaml::Value>::type RegisterAnchor(const std::string& anchor, const ref_of<model::yaml::Value>::type& node)
    {
        if(!anchor.empty())
        {
            anchors[anchor] = node;
        }
        return node;
    }

    //--------- block scalars ---------

    //p on the '|' or '>' indicator. parentIndent is the indentation of the
    //line carrying the indicator.
    ref_of<model::yaml::Value>::type ParseBlockScalar(size_t parentIndent)
    {
        const uint32_t indicator = C();
        ++p;
        size_t explicitIndent = 0;
        int chomp = 0;
        while(!Eof() && !IsEol(C()))
        {
            const uint32_t h = C();
            if(h >= '1' && h <= '9')
            {
                explicitIndent = static_cast<size_t>(h - '0');
            }
            else if(h == '+')
            {
                chomp = 1;
            }
            else if(h == '-')
            {
                chomp = -1;
            }
            else if(h == '#')
            {
                break;
            }
            ++p;
        }
        SkipRestOfLine();
        if(!Eof())
        {
            SkipEol();
        }

        size_t blockIndent = explicitIndent ? (parentIndent + explicitIndent) : 0;
        struct BLine
        {
            int indent;
            std::string text;
        };
        std::vector<BLine> lines;
        while(!Eof())
        {
            const size_t lineStart = p;
            size_t lineEnd = p;
            while(lineEnd < s.size() && !IsEol(s[lineEnd]))
            {
                ++lineEnd;
            }
            int ind = 0;
            size_t k = lineStart;
            while(k < lineEnd && IsSpace(s[k]))
            {
                ++ind;
                ++k;
            }
            const bool blank = (k >= lineEnd);
            if(!blank)
            {
                if(blockIndent == 0)
                {
                    if(static_cast<size_t>(ind) <= parentIndent)
                    {
                        break;
                    }
                    blockIndent = static_cast<size_t>(ind);
                }
                if(static_cast<size_t>(ind) < blockIndent)
                {
                    break;
                }
            }
            BLine bl;
            if(blank)
            {
                bl.indent = -1;
            }
            else
            {
                bl.indent = ind;
                const size_t start = (blockIndent == 0) ? lineStart : (lineStart + blockIndent);
                for(size_t q = start; q < lineEnd; ++q)
                {
                    AppendUTF8(bl.text, s[q]);
                }
            }
            lines.push_back(bl);
            p = lineEnd;
            if(!Eof())
            {
                SkipEol();
            }
        }

        size_t trailing = 0;
        while(!lines.empty() && lines.back().indent == -1)
        {
            lines.pop_back();
            ++trailing;
        }

        std::string text;
        bool hasContent = false;
        if(indicator == '|')
        {
            for(size_t i = 0; i < lines.size(); ++i)
            {
                if(lines[i].indent == -1)
                {
                    text.push_back('\n');
                }
                else
                {
                    if(i > 0)
                    {
                        text.push_back('\n');
                    }
                    text += lines[i].text;
                    hasContent = true;
                }
            }
        }
        else
        {
            bool foldNext = false;
            for(size_t i = 0; i < lines.size(); ++i)
            {
                if(lines[i].indent == -1)
                {
                    text.push_back('\n');
                    foldNext = false;
                }
                else
                {
                    if(foldNext)
                    {
                        text.push_back(' ');
                    }
                    text += lines[i].text;
                    hasContent = true;
                    foldNext = (lines[i].indent == static_cast<int>(blockIndent));
                }
            }
        }

        while(!text.empty() && text.back() == '\n')
        {
            text.pop_back();
        }
        if(chomp == 0)
        {
            if(hasContent || trailing > 0)
            {
                text.push_back('\n');
            }
        }
        else if(chomp == 1)
        {
            const size_t n = trailing + (hasContent ? 1 : 0);
            for(size_t i = 0; i < n; ++i)
            {
                text.push_back('\n');
            }
        }
        return MakeString(text);
    }

    //--------- inline (single node) ---------

    ref_of<model::yaml::Value>::type ParseInlineNode(size_t parentCol)
    {
        std::string tag, anchor;
        ParseProps(tag, anchor);
        ref_of<model::yaml::Value>::type node;
        if(Eof())
        {
            node = MakeNull();
        }
        else if(C() == '*')
        {
            node = ParseAlias();
        }
        else if(C() == '|' || C() == '>')
        {
            node = ParseBlockScalar(LineIndent());
        }
        else if(C() == '{')
        {
            node = ParseFlowMapping();
        }
        else if(C() == '[')
        {
            node = ParseFlowSequence();
        }
        else if(C() == '"')
        {
            std::string t;
            ParseDoubleQuoted(t);
            node = MakeString(t);
        }
        else if(C() == '\'')
        {
            std::string t;
            ParseSingleQuoted(t);
            node = MakeString(t);
        }
        else
        {
            std::string t;
            ParsePlain(t, parentCol, false);
            node = ResolveScalar(t, tag);
        }
        return RegisterAnchor(anchor, node);
    }

    //--------- flow collections ---------

    std::string ParseFlowKeyText()
    {
        std::string t;
        if(C() == '"')
        {
            ParseDoubleQuoted(t);
        }
        else if(C() == '\'')
        {
            ParseSingleQuoted(t);
        }
        else
        {
            ParsePlain(t, 0, true);
        }
        return t;
    }

    ref_of<model::yaml::Value>::type ParseFlowValue()
    {
        std::string tag, anchor;
        ParseProps(tag, anchor);
        ref_of<model::yaml::Value>::type node;
        if(Eof())
        {
            node = MakeNull();
        }
        else if(C() == '*')
        {
            node = ParseAlias();
        }
        else if(C() == '|' || C() == '>')
        {
            node = ParseBlockScalar(LineIndent());
        }
        else if(C() == '{')
        {
            node = ParseFlowMapping();
        }
        else if(C() == '[')
        {
            node = ParseFlowSequence();
        }
        else if(C() == '"')
        {
            std::string t;
            ParseDoubleQuoted(t);
            node = MakeString(t);
        }
        else if(C() == '\'')
        {
            std::string t;
            ParseSingleQuoted(t);
            node = MakeString(t);
        }
        else
        {
            std::string t;
            ParsePlain(t, 0, true);
            node = ResolveScalar(t, tag);
        }
        return RegisterAnchor(anchor, node);
    }

    ref_of<model::yaml::Value>::type ParseFlowMapping()
    {
        auto m = new_ref<model::yaml::Mapping>();
        ++p;
        while(!Eof())
        {
            SkipWS();
            if(Eof())
            {
                break;
            }
            if(C() == '}')
            {
                ++p;
                break;
            }
            if(C() == ',')
            {
                ++p;
                continue;
            }
            const size_t before = p;
            const std::string key = ParseFlowKeyText();
            SkipWS();
            ref_of<model::yaml::Value>::type val = MakeNull();
            if(!Eof() && C() == ':')
            {
                ++p;
                SkipWS();
                if(!Eof() && C() != ',' && C() != '}')
                {
                    val = ParseFlowValue();
                }
            }
            auto pair = new_ref<model::yaml::Pair>();
            pair->SetKey(key);
            pair->GetValue().SetValue(val->GetValue());
            m->m_pairs.push_back(pair);
            if(p == before)
            {
                ++p;
            }
        }
        return Wrap(m);
    }

    ref_of<model::yaml::Value>::type ParseFlowSequence()
    {
        auto seq = new_ref<model::yaml::Sequence>();
        ++p;
        while(!Eof())
        {
            SkipWS();
            if(Eof())
            {
                break;
            }
            if(C() == ']')
            {
                ++p;
                break;
            }
            if(C() == ',')
            {
                ++p;
                continue;
            }
            const size_t before = p;
            seq->m_values.push_back(ParseFlowValue());
            if(p == before)
            {
                ++p;
            }
        }
        return Wrap(seq);
    }

    //--------- block collections ---------

    //p at a content character that starts a node at or beyond minIndent.
    ref_of<model::yaml::Value>::type ParseBlockNode(size_t minIndent)
    {
        if(Eof())
        {
            return MakeNull();
        }
        const size_t col = Column();
        if(col < minIndent)
        {
            return MakeNull();
        }
        if(C() == '{' || C() == '[')
        {
            return ParseInlineNode(col);
        }
        if(C() == '-' && (At(1) == 0 || IsSpace(At(1)) || IsEol(At(1))))
        {
            return ParseBlockSequence(col);
        }
        if(KeyColon() != npos)
        {
            return ParseBlockMapping(col);
        }
        return ParseInlineNode(col);
    }

    ref_of<model::yaml::Value>::type ParseBlockMapping(size_t col)
    {
        auto m = new_ref<model::yaml::Mapping>();
        while(!Eof())
        {
            SkipBlankLines();
            if(Eof() || IsDocMarker())
            {
                break;
            }
            const size_t c = Column();
            if(c < col)
            {
                break;
            }
            if(c > col)
            {
                SkipRestOfLine();
                continue;
            }
            if(C() == '-' && (At(1) == 0 || IsSpace(At(1)) || IsEol(At(1))))
            {
                break;
            }
            const size_t before = p;
            if(C() == '?' && (At(1) == 0 || IsSpace(At(1)) || IsEol(At(1))))
            {
                ++p;
                SkipInlineWS();
            }
            std::string key;
            if(C() == '"')
            {
                ParseDoubleQuoted(key);
            }
            else if(C() == '\'')
            {
                ParseSingleQuoted(key);
            }
            else
            {
                ParsePlain(key, col, false);
            }
            SkipInlineWS();
            ref_of<model::yaml::Value>::type val = MakeNull();
            if(!Eof() && C() == ':')
            {
                ++p;
                SkipInlineWS();
                if(Eof() || IsEol(C()) || AtComment())
                {
                    SkipRestOfLine();
                    SkipEol();
                    const size_t save = p;
                    SkipBlankLines();
                    if(!Eof() && !IsDocMarker() && Column() > col)
                    {
                        val = ParseBlockNode(col + 1);
                    }
                    else
                    {
                        p = save;
                    }
                }
                else
                {
                    val = ParseInlineNode(col);
                }
            }
            SkipInlineWS();
            if(!Eof() && !IsEol(C()))
            {
                SkipRestOfLine();
            }
            auto pair = new_ref<model::yaml::Pair>();
            pair->SetKey(key);
            pair->GetValue().SetValue(val->GetValue());
            m->m_pairs.push_back(pair);
            if(p == before)
            {
                ++p;
            }
        }
        return Wrap(m);
    }

    ref_of<model::yaml::Value>::type ParseBlockSequence(size_t col)
    {
        auto seq = new_ref<model::yaml::Sequence>();
        while(!Eof())
        {
            SkipBlankLines();
            if(Eof() || IsDocMarker())
            {
                break;
            }
            const size_t c = Column();
            if(c < col)
            {
                break;
            }
            if(c > col)
            {
                SkipRestOfLine();
                continue;
            }
            if(!(C() == '-' && (At(1) == 0 || IsSpace(At(1)) || IsEol(At(1)))))
            {
                break;
            }
            const size_t before = p;
            ++p;
            SkipInlineWS();
            ref_of<model::yaml::Value>::type item = MakeNull();
            if(Eof() || IsEol(C()) || AtComment())
            {
                SkipRestOfLine();
                SkipEol();
                const size_t save = p;
                SkipBlankLines();
                if(!Eof() && !IsDocMarker() && Column() > col)
                {
                    item = ParseBlockNode(col + 1);
                }
                else
                {
                    p = save;
                }
            }
            else
            {
                item = ParseBlockNode(col + 1);
            }
            seq->m_values.push_back(item);
            if(p == before)
            {
                ++p;
            }
        }
        return Wrap(seq);
    }

    //--------- documents ---------

    ref_of<model::yaml::Value>::type ParseDocuments()
    {
        ref_of<model::yaml::Value>::type last = MakeNull();
        while(!Eof())
        {
            SkipBlankLines();
            if(Eof())
            {
                break;
            }
            if(C() == '%')
            {
                SkipRestOfLine();
                continue;
            }
            if(LineStartsWith("---") || LineStartsWith("..."))
            {
                p += 3;
                continue;
            }
            const size_t before = p;
            last = ParseBlockNode(Column());
            if(p == before)
            {
                ++p;
            }
        }
        return last;
    }
};

const size_t Scanner::npos;

}//anonymous namespace

    value::value(Parser* parser) :
        ParserState(parser, static_cast<uint64_t>(yamlToken::value))
    {
        Enter = [this]()
        {
            Prepare();
            Scan();
        };
    }

    value::~value() noexcept = default;

    void value::Prepare()
    {
        //Nodes are created whole in Finish(); nothing to push up front.
    }

    void value::Emit()
    {
        log::debug("Emiting a Value:");
    }

    void value::Fail()
    {
        //Lenient: this state never fails.
    }

    void value::Scan()
    {
        if(m_finished)
        {
            m_result.code = Result::SUCCESS;
            return;
        }
        pipeline::BufferContext<uint32_t>* context = static_cast<pipeline::BufferContext<uint32_t>*>(GetParser()->GetContext());
        uint32_t* data = nullptr;
        while(context->GetItem(data))
        {
            m_codePoints.push_back(*data);
            context->ConsumeItem();
        }
        if(GetParser()->IsFinal())
        {
            Finish();
        }
        else
        {
            m_result.code = Result::MORE_DATA;
        }
    }

    void value::Finish()
    {
        if(m_finished)
        {
            return;
        }
        m_finished = true;
        Scanner scanner(m_codePoints);
        auto document = scanner.ParseDocuments();
        auto valueNode = new_ref<ValueNode>();
        valueNode->GetObject()->SetValue(document->GetValue());
        GetParser()->PushNode(valueNode);
        m_result.code = Result::SUCCESS;
        m_result.token = m_token;
        m_result.length = m_codePoints.size();
        Workflow()->PopStep();
    }

}}}//qor::protocols::yaml
