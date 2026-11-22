// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "env.h"
#include "charclass.h"
#include "../model/string.h"
#include "../model/number.h"
#include "../model/_true.h"
#include "../model/_false.h"
#include "../model/_null.h"

namespace qor { namespace protocols { namespace yaml {

namespace {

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
            //Core schema float form is unsigned: '.nan | .NaN | .NAN' only.
            if(i != 0)
            {
                return false;
            }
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
                if(!YamlEnv::IsHexDigit(static_cast<uint32_t>(t[k])))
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

}//anonymous namespace

YamlEnv::YamlEnv()
{
}

void YamlEnv::Init(pipeline::BufferContext<uint32_t>* context)
{
    m_context = context;
}

//---- stream primitives ----

bool YamlEnv::Ensure(size_t count)
{
    //Pull item-by-item through the virtual GetItem/ConsumeItem path. The
    //BufferContext::GetItems/UnreadCount helpers are NOT virtual and read the
    //base Buffer's bookkeeping fields, which a pipeline::InlineFilter (the
    //UnicodeTextFilter is one) never updates: its data lives in its internal
    //source/sink PODBuffers and only the virtual ReadRequest/ReadAcknowledge
    //overrides reach them. GetItem clamps through the virtual path, so it is
    //the only reliable way to see whether the pipeline has more for us.
    while(m_view.size() < count)
    {
        uint32_t* data = nullptr;
        if(!m_context->GetItem(data))
        {
            m_ringStarved = true;
            break;
        }
        m_view.push_back(*data);
        m_context->ConsumeItem();
        m_ringStarved = false;
    }
    return m_view.size() >= count;
}

uint32_t YamlEnv::At(size_t n) const
{
    return (n < m_view.size()) ? m_view[n] : 0;
}

bool YamlEnv::AtEnd() const
{
    //True when no further code point can ever arrive: the last Ensure() found
    //the pipeline dry AND the pipeline has declared EOS. Both are needed: an
    //empty view between chunk pushes is not end-of-input, and a dry pipeline
    //that has not seen EOS yet may still receive more. Uncommitted lookahead
    //in the view must NOT suppress this: every peek helper resolves its
    //starved branch as `AtEnd() ? decided : MORE_DATA`, and an EOF that
    //lands while one or more lookahead items sit uncommitted would otherwise
    //spin forever asking for data that can never come. (UnreadCount() on the
    //context is not usable here - see Ensure(); the ringStarved flag replaces
    //it.)
    return m_ringStarved && IsEOS();
}

bool YamlEnv::IsEOS() const
{
    return m_context->GetEOS();
}

void YamlEnv::Advance(uint32_t cp)
{
    if(cp == '\n' || cp == '\r')
    {
        //CRLF is one line break: '\n' directly after '\r' must not bump the line again.
        if(!(cp == '\n' && m_lastCommitted == '\r'))
        {
            ++m_line;
        }
        m_column = 0;
    }
    else
    {
        ++m_column;
    }
    m_lastCommitted = cp;
}

void YamlEnv::Commit(size_t n)
{
    for(size_t k = 0; k < n; ++k)
    {
        if(m_view.empty())
        {
            break;
        }
        Advance(m_view.front());
        m_view.pop_front();
        ++m_consumedTotal;
    }
}

//---- lookahead helpers ----

size_t YamlEnv::PeekColumn(size_t n) const
{
    size_t col = m_column;
    const size_t limit = (n < m_view.size()) ? n : m_view.size();
    for(size_t k = 0; k < limit; ++k)
    {
        if(IsEol(m_view[k]))
        {
            col = 0;
        }
        else
        {
            ++col;
        }
    }
    return col;
}

int YamlEnv::PeekCommentStart(size_t n) const
{
    if(At(n) != '#')
    {
        return 0;
    }
    if(n == 0)
    {
        return (m_lastCommitted == 0 || IsSpace(m_lastCommitted) || IsEol(m_lastCommitted)) ? 1 : 0;
    }
    return (IsSpace(At(n - 1)) || IsEol(At(n - 1))) ? 1 : 0;
}

int YamlEnv::PeekDocMarker(size_t n)
{
    if(ViewSize() < n + 3)
    {
        if(!Ensure(n + 3) && !IsEOS())
        {
            return -1;
        }
        if(ViewSize() < n + 3)
        {
            return 0; //EOS: fewer than three items remain, cannot be a marker
        }
    }
    const uint32_t a = At(n), b = At(n + 1), c = At(n + 2);
    const bool dash = (a == '-' && b == '-' && c == '-');
    const bool dots = (a == '.' && b == '.' && c == '.');
    if(!dash && !dots)
    {
        return 0;
    }
    if(ViewSize() < n + 4)
    {
        if(!Ensure(n + 4) && !IsEOS())
        {
            return -1;
        }
        if(ViewSize() < n + 4)
        {
            return 1; //EOS right after the marker: end-of-stream is a legal follower
        }
    }
    const uint32_t nxt = At(n + 3);
    return (IsSpace(nxt) || IsEol(nxt)) ? 1 : 0;
}

int YamlEnv::PeekDashSpace(size_t n)
{
    if(ViewSize() < n + 1)
    {
        if(!Ensure(n + 1) && !IsEOS())
        {
            return -1;
        }
        if(ViewSize() < n + 1)
        {
            return 0; //EOS: nothing at n
        }
    }
    if(At(n) != '-')
    {
        return 0;
    }
    if(ViewSize() < n + 2)
    {
        if(!Ensure(n + 2) && !IsEOS())
        {
            return -1;
        }
        if(ViewSize() < n + 2)
        {
            return 1; //'-' at EOS: end-of-stream is a legal separator
        }
    }
    const uint32_t nxt = At(n + 1);
    return (IsSpace(nxt) || IsEol(nxt)) ? 1 : 0;
}

int YamlEnv::PeekKeyColon(size_t n)
{
    size_t i = n;
    //Flow nesting depth: a ':' inside a flow collection is not the
    //block mapping-value indicator, and an unclosed flow continues the
    //key across line breaks.
    int flowDepth = 0;
    if(ViewSize() < i + 1)
    {
        if(!Ensure(i + 1) && !IsEOS())
        {
            return -1;
        }
        if(ViewSize() < i + 1)
        {
            return 0;
        }
    }
    if(At(i) == '?')
    {
        if(ViewSize() < i + 2)
        {
            if(!Ensure(i + 2) && !IsEOS())
            {
                return -1;
            }
            if(ViewSize() < i + 2)
            {
                return 1; //'?' at EOS: explicit empty-key entry
            }
        }
        const uint32_t nxt = At(i + 1);
        if(IsSpace(nxt) || IsEol(nxt))
        {
            return 1; //c-mapping-key shape: the line opens a map entry
        }
        //'?content': ns-plain-first lets '?' start a plain scalar; fall
        //through to the line scan for that key's ':' colon.
    }
    for(;;)
    {
        if(i >= ViewSize())
        {
            if(!Ensure(i + 1) && !IsEOS())
            {
                return -1;
            }
            if(i >= ViewSize())
            {
                return 0;
            }
        }
        const uint32_t c = At(i);
        if(IsEol(c))
        {
            if(flowDepth == 0)
            {
                return 0;
            }
            ++i; //flow keys continue over line breaks
            continue;
        }
        if(c == '{' || c == '[')
        {
            ++flowDepth;
            ++i;
            continue;
        }
        if(c == '}' || c == ']')
        {
            if(flowDepth > 0)
            {
                --flowDepth;
            }
            ++i;
            continue;
        }
        if(c == '"')
        {
            ++i;
            for(;;)
            {
                if(i >= ViewSize())
                {
                    if(!Ensure(i + 1) && !IsEOS())
                    {
                        return -1;
                    }
                    if(i >= ViewSize())
                    {
                        return 0; //unterminated quote at EOS
                    }
                }
                const uint32_t d = At(i);
                if(IsEol(d))
                {
                    return 0;
                }
                if(d == '\\')
                {
                    if(i + 1 >= ViewSize())
                    {
                        if(!Ensure(i + 2) && !IsEOS())
                        {
                            return -1;
                        }
                        if(i + 1 >= ViewSize())
                        {
                            return 0;
                        }
                    }
                    i += 2; //skip the whole escape pair
                    continue;
                }
                if(d == '"')
                {
                    break;
                }
                ++i;
            }
            ++i;
            continue;
        }
        if(c == '\'')
        {
            ++i;
            for(;;)
            {
                if(i >= ViewSize())
                {
                    if(!Ensure(i + 1) && !IsEOS())
                    {
                        return -1;
                    }
                    if(i >= ViewSize())
                    {
                        return 0; //unterminated quote at EOS
                    }
                }
                const uint32_t d = At(i);
                if(IsEol(d))
                {
                    return 0;
                }
                if(d == '\'')
                {
                    if(i + 1 >= ViewSize())
                    {
                        if(!Ensure(i + 2) && !IsEOS())
                        {
                            return -1;
                        }
                    }
                    if(i + 1 < ViewSize() && At(i + 1) == '\'')
                    {
                        i += 2; //doubled quote is an escaped quote
                        continue;
                    }
                    ++i;
                    break;
                }
                ++i;
            }
            continue;
        }
        if(c == '#')
        {
            //c-nb-comment-text: '#' at line start or after s-white runs to
            //the line break. A block implicit key cannot reach past it, so
            //at flow depth 0 a comment start ends the search. Inside an
            //open flow the comment dies at the break and the flow line
            //continues. '#' glued to ns-char text is plain-scalar content
            //and keeps scanning.
            if(!PeekCommentStart(i))
            {
                ++i;
                continue;
            }
            if(flowDepth == 0)
            {
                return 0;
            }
            for(;;)
            {
                if(i >= ViewSize())
                {
                    if(!Ensure(i + 1) && !IsEOS())
                    {
                        return -1;
                    }
                    if(i >= ViewSize())
                    {
                        return 0; //comment runs to EOS: no key colon follows
                    }
                }
                if(IsEol(At(i)))
                {
                    break;
                }
                ++i;
            }
            continue; //the outer loop crosses the break (flowDepth > 0)
        }
        if(c == ':' && flowDepth == 0)
        {
            if(i + 1 >= ViewSize())
            {
                if(!Ensure(i + 2) && !IsEOS())
                {
                    return -1;
                }
                if(i + 1 >= ViewSize())
                {
                    return 1; //':' at EOS: end-of-stream acts as EOL
                }
            }
            const uint32_t nxt = At(i + 1);
            if(IsSpace(nxt) || IsEol(nxt))
            {
                return 1;
            }
        }
        ++i;
    }
}

//---- whitespace helpers ----

void YamlEnv::ConsumeInlineWS()
{
    for(;;)
    {
        Ensure(1);
        if(m_view.empty())
        {
            return;
        }
        const uint32_t c = m_view.front();
        if(IsSpace(c))
        {
            size_t n = 0;
            while(n < m_view.size() && IsSpace(m_view[n]))
            {
                ++n;
            }
            Commit(n);
            continue;
        }
        if(AtCommentStart())
        {
            DiscardLine();
            continue;
        }
        return;
    }
}

void YamlEnv::ConsumeEol()
{
    Ensure(1);
    if(m_view.empty())
    {
        return;
    }
    if(m_view.front() == '\r')
    {
        Ensure(2);
        if(m_view.size() >= 2 && m_view[1] == '\n')
        {
            Commit(2);
        }
        else
        {
            Commit(1);
        }
        return;
    }
    if(m_view.front() == '\n')
    {
        Commit(1);
    }
}

//b-break as one unit at view offset n: 2 for CRLF, 1 for a lone CR or LF,
//0 when the item at n is not a break, -1 when more data is needed to decide
//(check AtEnd() to tell EOS from a starved ring). A CR at end-of-stream is a
//complete lone-CR break.
int YamlEnv::BreakLenAt(size_t n)
{
    Ensure(n + 1);
    if(m_view.size() < n + 1)
    {
        return -1;
    }
    const uint32_t c = m_view[n];
    if(charclass::b_line_feed(c))
    {
        return 1;
    }
    if(charclass::b_carriage_return(c))
    {
        Ensure(n + 2);
        if(m_view.size() < n + 2)
        {
            return AtEnd() ? 1 : -1;
        }
        return charclass::b_line_feed(m_view[n + 1]) ? 2 : 1;
    }
    return 0;
}

void YamlEnv::DiscardLine()
{
    for(;;)
    {
        Ensure(1);
        if(m_view.empty())
        {
            return;
        }
        if(IsEol(m_view.front()))
        {
            ConsumeEol();
            return;
        }
        Commit(1);
    }
}

void YamlEnv::SkipBlankLines()
{
    for(;;)
    {
        ConsumeInlineWS();
        Ensure(1);
        if(m_view.empty())
        {
            break;
        }
        if(IsEol(m_view.front()))
        {
            ConsumeEol();
            continue;
        }
        break;
    }
    m_lineIndent = m_column;
}

void YamlEnv::ConsumeFlowWS()
{
    for(;;)
    {
        ConsumeInlineWS();
        Ensure(1);
        if(m_view.empty())
        {
            return;
        }
        if(IsEol(m_view.front()))
        {
            ConsumeEol();
            continue;
        }
        return;
    }
}

size_t YamlEnv::ConsumeBlanksInline()
{
    size_t count = 0;
    for(;;)
    {
        Ensure(1);
        if(!m_view.empty() && IsSpace(m_view.front()))
        {
            Commit(1);
            ++count;
        }
        else
        {
            break;
        }
    }
    return count;
}

bool YamlEnv::AtCommentStart() const
{
    if(m_view.empty() || m_view.front() != '#')
    {
        return false;
    }
    return m_lastCommitted == 0 || IsSpace(m_lastCommitted) || IsEol(m_lastCommitted);
}

//---- model construction ----

bool YamlEnv::IsHexDigit(uint32_t c)
{
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

uint32_t YamlEnv::HexValue(uint32_t c)
{
    if(c >= '0' && c <= '9') return c - '0';
    if(c >= 'a' && c <= 'f') return 10 + (c - 'a');
    return 10 + (c - 'A');
}

void YamlEnv::AppendUTF8(std::string& out, uint32_t cp)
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

ref_of<model::yaml::Value>::type YamlEnv::MakeValue() const
{
    return new_ref<model::yaml::Value>();
}

ref_of<model::yaml::Value>::type YamlEnv::MakeNull() const
{
    auto v = MakeValue();
    model::yaml::_Null n;
    v->SetValue(polymorphic<model::yaml::ValueModel>(n));
    return v;
}

ref_of<model::yaml::Value>::type YamlEnv::MakeBool(bool b) const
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

ref_of<model::yaml::Value>::type YamlEnv::MakeString(const std::string& text) const
{
    auto v = MakeValue();
    model::yaml::String str;
    str.SetValue(text);
    v->SetValue(polymorphic<model::yaml::ValueModel>(str));
    return v;
}

ref_of<model::yaml::Value>::type YamlEnv::MakeNumber(double d) const
{
    auto v = MakeValue();
    model::yaml::Number n;
    n.SetValue(d);
    v->SetValue(polymorphic<model::yaml::ValueModel>(n));
    return v;
}

ref_of<model::yaml::Value>::type YamlEnv::Wrap(const ref_of<model::yaml::Mapping>::type& m) const
{
    auto v = MakeValue();
    v->SetValue(polymorphic<model::yaml::ValueModel>(*m));
    return v;
}

ref_of<model::yaml::Value>::type YamlEnv::Wrap(const ref_of<model::yaml::Sequence>::type& seq) const
{
    auto v = MakeValue();
    v->SetValue(polymorphic<model::yaml::ValueModel>(*seq));
    return v;
}

ref_of<model::yaml::Value>::type YamlEnv::ResolveScalar(const std::string& text, const std::string& tag) const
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

//---- node attachment ----

void YamlEnv::AttachCompleted(const ref_of<model::yaml::Value>::type& v)
{
    RegisterAnchor(v);
    if(v.IsNotNull() && !m_props.m_tag.empty())
    {
        v->SetTag(m_props.m_tag); //resolved tag lands on the node's Value (D8)
    }
    if(!m_slots.empty())
    {
        Pending& p = m_slots.back();
        switch(p.m_kind)
        {
        case Pending::RootDoc:
            m_lastDoc = v;
            break;
        case Pending::MapPair:
            if(p.m_pair.IsNotNull())
            {
                //The pair holds its own Value slot, so the model copy must
                //carry the completed node's tag and anchor across too.
                model::yaml::Value& slot = p.m_pair->GetValue();
                slot.SetValue(v->GetValue());
                slot.SetTag(v->GetTag());
                slot.SetAnchor(v->GetAnchor());
            }
            break;
        case Pending::SeqItem:
            if(p.m_seq.IsNotNull())
            {
                p.m_seq->m_values.push_back(v);
            }
            break;
        default:
            break;
        }
    }
    m_props.m_tag.clear();
    m_props.m_anchor.clear();
}

void YamlEnv::RegisterAnchor(const ref_of<model::yaml::Value>::type& v)
{
    if(!m_props.m_anchor.empty())
    {
        m_docScope.m_anchors[m_props.m_anchor] = v;
        if(v.IsNotNull())
        {
            v->SetAnchor(m_props.m_anchor); //anchor name lands on the node's Value
        }
    }
}

ref_of<model::yaml::Value>::type YamlEnv::LookupAnchor(const std::string& name) const
{
    auto it = m_docScope.m_anchors.find(name);
    return (it != m_docScope.m_anchors.end()) ? it->second : ref_of<model::yaml::Value>::type();
}

//---- incremental token readers ----

bool YamlEnv::ReadNameToken(std::string& name, ENameStop stops)
{
    for(;;)
    {
        Ensure(1);
        if(m_view.empty())
        {
            return AtEnd();
        }
        const uint32_t c = m_view.front();
        if(IsSpace(c) || IsEol(c))
        {
            return true;
        }
        bool stop = false;
        if(stops == AnchorStop)
        {
            stop = (c == ':' || c == ',' || c == '}' || c == ']' || c == '{' || c == '[');
        }
        else if(stops == TagStop)
        {
            stop = (c == ',' || c == '}' || c == ']');
        }
        else //AliasStop
        {
            stop = (c == ':' || c == ',' || c == '}' || c == ']');
        }
        if(stop)
        {
            return true;
        }
        Commit(1);
        AppendUTF8(name, c);
    }
}

bool YamlEnv::ReadProperties()
{
    for(;;)
    {
        Ensure(1);
        if(m_view.empty())
        {
            return true; //no (more) properties
        }
        const uint32_t c = m_view.front();
        if(c == '&')
        {
            Commit(1);
            if(!ReadNameToken(m_props.m_anchor, AnchorStop))
            {
                return false;
            }
        }
        else if(c == '!')
        {
            Commit(1);
            Ensure(1);
            if(!m_view.empty() && m_view.front() == '<')
            {
                Commit(1);
                for(;;)
                {
                    Ensure(1);
                    if(m_view.empty())
                    {
                        m_props.m_tag = "!<>";
                        return AtEnd();
                    }
                    if(m_view.front() == '>')
                    {
                        Commit(1);
                        break;
                    }
                    Commit(1);
                }
                m_props.m_tag = "!<>";
            }
            else
            {
                if(!ReadNameToken(m_props.m_tag, TagStop))
                {
                    return false;
                }
            }
        }
        else
        {
            return true;
        }
        const size_t before = m_consumedTotal;
        ConsumeInlineWS();
        if(m_consumedTotal == before)
        {
            return true;
        }
    }
}

bool YamlEnv::ReadAlias(ref_of<model::yaml::Value>::type& out)
{
    if(!m_aliasStarted)
    {
        Ensure(1);
        if(!m_view.empty() && m_view.front() == '*')
        {
            Commit(1);
        }
        m_aliasStarted = true;
        m_aliasName.clear();
    }
    if(!ReadNameToken(m_aliasName, AliasStop))
    {
        return false;
    }
    //Spec aliasing: the alias node resolves to the SAME model node object.
    //A null ref means an unknown anchor name (alias error path).
    out = LookupAnchor(m_aliasName);
    m_aliasStarted = false;
    m_aliasName.clear();
    return true;
}

}}} //qor::protocols::yaml
