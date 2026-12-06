// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/tokenizerfilter.md

#include "src/configuration/configuration.h"
#include "tokenizerfilter.h"

namespace qor { namespace data { namespace parser { namespace css {

    static uint32_t HexValue(uint32_t codePoint)
    {
        if(codePoint >= U'0' && codePoint <= U'9')
        {
            return codePoint - U'0';
        }
        if(codePoint >= U'a' && codePoint <= U'f')
        {
            return codePoint - U'a' + 10;
        }
        if(codePoint >= U'A' && codePoint <= U'F')
        {
            return codePoint - U'A' + 10;
        }
        //Contract: callers guard with IsHexDigit; out-of-range input yields 0
        //rather than an unchecked wrap.
        return 0;
    }

    CssTokenizerFilter::CssTokenizerFilter() : pipeline::InlineProcessor<cssTokenValue, uint32_t>(256, 256),
        m_nextHandler(&CssTokenizerFilter::StartToken), m_resumeHandler(&CssTokenizerFilter::StartToken),
        m_data(nullptr), m_space(nullptr),
        m_inputIndex(0), m_inputSize(0), m_writeCount(0), m_writeSize(0), m_tokenStart(0),
        m_stringQuote(0), m_numberState(0), m_urlState(0), m_commentStar(false), m_atEOS(false)
    { }

    CssTokenizerFilter::~CssTokenizerFilter() = default;

    void CssTokenizerFilter::Process(size_t& itemCount)
    {
        if(itemCount > 0)
        {
            size_t readTarget = itemCount;
            size_t totalCount = 0;
            do
            {
                ProcessInput(itemCount, readTarget, totalCount);
            }while(readTarget > 0 && m_sourceBuffer.ReadCapacity() > 0 && m_sinkBuffer.WriteCapacity() > 0);
            itemCount = totalCount;
        }
    }

    void CssTokenizerFilter::ProcessInput(size_t& itemCount, size_t& readTarget, size_t& totalCount)
    {
        SetupState();
        m_data = reinterpret_cast<uint32_t*>(m_sourceBuffer.ReadRequest(itemCount));
        m_inputSize = itemCount;
        m_atEOS = m_sourceBuffer.GetEOS();
        if(m_data)
        {
            size_t writeSize = m_inputSize > 0 ? m_inputSize : 1;
            m_space = reinterpret_cast<cssTokenValue*>(m_sinkBuffer.WriteRequest(writeSize));
            if(m_space)
            {
                m_writeSize = writeSize;
                while((this->*m_nextHandler)()){ };
                m_writeCount > 0 ? m_sinkBuffer.WriteAcknowledge(m_writeCount) : m_sinkBuffer.WriteReject();
            }
            else
            {
                m_writeSize = 0;
            }
        }
        else
        {
            m_writeSize = 0;
        }
        readTarget -= m_inputIndex;
        totalCount += m_inputIndex;
        itemCount = readTarget;
        m_inputIndex > 0 ? m_sourceBuffer.ReadAcknowledge(m_inputIndex) : m_sourceBuffer.ReadReject(m_inputSize);
    }

    void CssTokenizerFilter::SetupState()
    {
        m_data = nullptr;
        m_space = nullptr;
        m_inputIndex = 0;
        m_inputSize = 0;
        m_writeCount = 0;
        m_writeSize = 0;
    }

    void CssTokenizerFilter::Reset(size_t inItemCount, size_t outItemCount)
    {
        m_arena.clear();
        m_nextHandler = &CssTokenizerFilter::StartToken;
        m_tokenStart = 0;
        m_stringQuote = 0;
        m_numberState = 0;
        m_urlState = 0;
        m_commentStar = false;
        m_atEOS = false;
        SetupState();
        pipeline::InlineProcessor<cssTokenValue, uint32_t>::Reset(inItemCount, outItemCount);
    }

    void CssTokenizerFilter::SetEOS(bool EoS)
    {
        pipeline::InlineProcessor<cssTokenValue, uint32_t>::SetEOS(EoS);
        if(EoS)
        {
            size_t remaining = m_sourceBuffer.UnreadCount();
            if(remaining > 0)
            {
                Process(remaining);
            }
            FinalizeAtEOS();
        }
    }

    void CssTokenizerFilter::FinalizeAtEOS()
    {
        //Run the machine with an empty window so a token in progress sees EOF
        //and emits (bad_string, url at EOF, ident at EOF, ...).
        SetupState();
        m_atEOS = true;
        m_data = reinterpret_cast<uint32_t*>(m_sourceBuffer.ReadRequest(m_inputSize));
        size_t writeSize = 1;
        m_space = reinterpret_cast<cssTokenValue*>(m_sinkBuffer.WriteRequest(writeSize));
        if(m_space)
        {
            m_writeSize = writeSize;
            while((this->*m_nextHandler)()){ };
            m_writeCount > 0 ? m_sinkBuffer.WriteAcknowledge(m_writeCount) : m_sinkBuffer.WriteReject();
        }
    }

    uint32_t CssTokenizerFilter::ConsumeCodePoint()
    {
        uint32_t codePoint = m_data[m_inputIndex++];
        ArenaAppend(codePoint);
        return codePoint;
    }

    void CssTokenizerFilter::Reconsume()
    {
        if(m_inputIndex > 0)
        {
            m_inputIndex--;
            if(m_arena.size() > m_tokenStart)
            {
                m_arena.pop_back();
            }
        }
    }

    void CssTokenizerFilter::EmitToken(cssToken kind, uint32_t flags)
    {
        cssTokenValue& token = m_space[m_writeCount++];
        token.m_kind = static_cast<uint32_t>(kind);
        token.m_flags = flags;
        token.m_textOffset = m_tokenStart;
        token.m_textLength = static_cast<uint32_t>(m_arena.size()) - m_tokenStart;
        m_tokenStart = static_cast<uint32_t>(m_arena.size());
    }

    bool CssTokenizerFilter::IsWhitespace(uint32_t codePoint)
    {
        return codePoint == U' ' || codePoint == U'\t' || codePoint == U'\n' || codePoint == U'\r';
    }

    bool CssTokenizerFilter::IsNewline(uint32_t codePoint)
    {
        return codePoint == U'\n' || codePoint == U'\r' || codePoint == U'\f';
    }

    bool CssTokenizerFilter::IsDigit(uint32_t codePoint)
    {
        return codePoint >= U'0' && codePoint <= U'9';
    }

    bool CssTokenizerFilter::IsHexDigit(uint32_t codePoint)
    {
        return IsDigit(codePoint) || (codePoint >= U'a' && codePoint <= U'f') || (codePoint >= U'A' && codePoint <= U'F');
    }

    bool CssTokenizerFilter::IsIdentStart(uint32_t codePoint)
    {
        return (codePoint >= U'a' && codePoint <= U'z') || (codePoint >= U'A' && codePoint <= U'Z')
            || codePoint == U'_' || (codePoint >= 0x00A0 && codePoint <= 0xD7FF)
            || codePoint >= 0xE000;
    }

    bool CssTokenizerFilter::IsIdentCodePoint(uint32_t codePoint)
    {
        return IsIdentStart(codePoint) || IsDigit(codePoint) || codePoint == U'-';
    }

    bool CssTokenizerFilter::IsNonPrintable(uint32_t codePoint)
    {
        return (codePoint >= 0x0001 && codePoint <= 0x0008) || codePoint == 0x000B
            || (codePoint >= 0x000E && codePoint <= 0x001F) || (codePoint >= 0x007F && codePoint <= 0x009F);
    }

    int CssTokenizerFilter::IdentStartState(size_t ahead) const
    {
        uint32_t cp = PeekCodePoint(ahead);
        if(cp == kNoCodePoint)
        {
            return -1;
        }
        if(cp == U'-')
        {
            uint32_t next = PeekCodePoint(ahead + 1);
            if(next == kNoCodePoint)
            {
                return -1;
            }
            return (next == U'-' || IsIdentStart(next) || next == U'\\') ? 1 : 0;
        }
        if(IsIdentStart(cp))
        {
            return 1;
        }
        if(cp == U'\\')
        {
            uint32_t next = PeekCodePoint(ahead + 1);
            if(next == kNoCodePoint)
            {
                return -1;
            }
            return (next != U'\n' && next != U'\r' && next != U'\f') ? 1 : 0;
        }
        return 0;
    }

    bool CssTokenizerFilter::IsUrlName() const
    {
        size_t length = m_arena.size() - m_tokenStart;
        if(length != 3)
        {
            return false;
        }
        const char32_t* name = m_arena.data() + m_tokenStart;
        auto fold = [](char32_t c) -> char32_t { return (c >= U'A' && c <= U'Z') ? static_cast<char32_t>(c + 32) : c; };
        return fold(name[0]) == U'u' && fold(name[1]) == U'r' && fold(name[2]) == U'l';
    }

    int CssTokenizerFilter::NumberStartState(size_t ahead) const
    {
        uint32_t cp = PeekCodePoint(ahead);
        if(cp == kNoCodePoint)
        {
            return -1;
        }
        if(IsDigit(cp))
        {
            return 1;
        }
        if(cp == U'+' || cp == U'-')
        {
            uint32_t next = PeekCodePoint(ahead + 1);
            if(IsDigit(next))
            {
                return 1;
            }
            if(next == U'.')
            {
                uint32_t after = PeekCodePoint(ahead + 2);
                if(after == kNoCodePoint)
                {
                    return -1;
                }
                return IsDigit(after) ? 1 : 0;
            }
            if(next == kNoCodePoint)
            {
                return -1;
            }
            return 0;
        }
        if(cp == U'.')
        {
            uint32_t next = PeekCodePoint(ahead + 1);
            if(next == kNoCodePoint)
            {
                return -1;
            }
            return IsDigit(next) ? 1 : 0;
        }
        return 0;
    }

    bool CssTokenizerFilter::StartToken()
    {
        if(m_inputIndex >= m_inputSize || m_writeCount >= m_writeSize)
        {
            return false;
        }
        m_tokenStart = ArenaMark();
        uint32_t codePoint = m_data[m_inputIndex];
        if(IsWhitespace(codePoint))
        {
            m_nextHandler = &CssTokenizerFilter::WhitespaceHandler;
        }
        else if(codePoint == U'"' || codePoint == U'\'')
        {
            m_stringQuote = codePoint;
            m_inputIndex++; //opening quote is not part of the token text
            m_nextHandler = &CssTokenizerFilter::StringHandler;
        }
        else if(codePoint == U'#')
        {
            m_nextHandler = &CssTokenizerFilter::HashHandler;
        }
        else if(codePoint == U'@')
        {
            m_nextHandler = &CssTokenizerFilter::AtKeywordHandler;
        }
        else if(IsDigit(codePoint))
        {
            m_nextHandler = &CssTokenizerFilter::NumberHandler;
        }
        else if(codePoint == U'+' || codePoint == U'.')
        {
            int state = NumberStartState();
            if(state == -1 && !m_atEOS)
            {
                return false;
            }
            if(state == 1)
            {
                m_nextHandler = &CssTokenizerFilter::NumberHandler;
            }
            else
            {
                ConsumeCodePoint();
                EmitToken(cssToken::delim);
                m_nextHandler = &CssTokenizerFilter::StartToken;
            }
        }
        else if(codePoint == U'-')
        {
            m_nextHandler = &CssTokenizerFilter::DashHandler;
        }
        else if(codePoint == U'<')
        {
            m_nextHandler = &CssTokenizerFilter::CDOHandler;
        }
        else if(codePoint == U'/')
        {
            m_nextHandler = &CssTokenizerFilter::CommentHandler;
        }
        else if(IsIdentStart(codePoint) || codePoint == U'\\')
        {
            m_nextHandler = &CssTokenizerFilter::IdentHandler;
        }
        else if(codePoint == U'(')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::paren_open);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else if(codePoint == U')')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::paren_close);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else if(codePoint == U'[')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::bracket_open);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else if(codePoint == U']')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::bracket_close);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else if(codePoint == U'{')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::brace_open);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else if(codePoint == U'}')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::brace_close);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else if(codePoint == U';')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::semicolon);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else if(codePoint == U':')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::colon);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else if(codePoint == U',')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::comma);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        else
        {
            ConsumeCodePoint();
            EmitToken(cssToken::delim);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        return true;
    }

    //Skeleton placeholders: replaced by the section 4 handlers in the
    //following plan items.
    bool CssTokenizerFilter::IdentHandler()
    {
        for(;;)
        {
            uint32_t cp = PeekCodePoint();
            if(cp == kNoCodePoint)
            {
                if(!m_atEOS)
                {
                    return false;
                }
                break;
            }
            if(IsIdentCodePoint(cp))
            {
                ConsumeCodePoint();
                continue;
            }
            if(cp == U'\\')
            {
                m_resumeHandler = &CssTokenizerFilter::IdentHandler;
                m_nextHandler = &CssTokenizerFilter::EscapeHandler;
                return true;
            }
            break;
        }
        uint32_t cp = PeekCodePoint();
        if(cp == U'(')
        {
            m_nextHandler = IsUrlName() ? &CssTokenizerFilter::UrlHandler : &CssTokenizerFilter::FunctionHandler;
            return true;
        }
        if(cp == kNoCodePoint && !m_atEOS)
        {
            return false;
        }
        EmitToken(cssToken::ident);
        m_nextHandler = &CssTokenizerFilter::StartToken;
        return true;
    }

    bool CssTokenizerFilter::EscapeHandler()
    {
        if(m_inputIndex >= m_inputSize)
        {
            return false;
        }
        m_inputIndex++; //consume the backslash without appending it
        uint32_t cp = PeekCodePoint();
        if(cp == kNoCodePoint)
        {
            if(!m_atEOS)
            {
                return false;
            }
            ArenaAppend(U'\\');
            m_nextHandler = m_resumeHandler;
            return true;
        }
        if(IsHexDigit(cp))
        {
            uint32_t value = 0;
            int count = 0;
            while(count < 6)
            {
                uint32_t hex = PeekCodePoint();
                if(!IsHexDigit(hex))
                {
                    break;
                }
                value = value * 16 + HexValue(hex);
                m_inputIndex++;
                count++;
            }
            uint32_t after = PeekCodePoint();
            if(after != kNoCodePoint && IsWhitespace(after))
            {
                m_inputIndex++;
            }
            if(value == 0 || value > 0x10FFFFu || (value >= 0xD800u && value <= 0xDFFFu))
            {
                value = 0xFFFDu;
            }
            ArenaAppend(value);
        }
        else if(IsNewline(cp))
        {
            ArenaAppend(U'\\');
        }
        else
        {
            ConsumeCodePoint();
        }
        m_nextHandler = m_resumeHandler;
        return true;
    }

    bool CssTokenizerFilter::HashHandler()
    {
        if(m_inputIndex >= m_inputSize)
        {
            return false;
        }
        ConsumeCodePoint(); //'#'
        int state = IdentStartState();
        if(state == -1 && !m_atEOS)
        {
            return false;
        }
        if(state == 1)
        {
            m_nextHandler = &CssTokenizerFilter::HashNameHandler;
        }
        else
        {
            EmitToken(cssToken::delim);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        return true;
    }

    bool CssTokenizerFilter::HashNameHandler()
    {
        for(;;)
        {
            uint32_t cp = PeekCodePoint();
            if(cp == kNoCodePoint)
            {
                if(!m_atEOS)
                {
                    return false;
                }
                break;
            }
            if(IsIdentCodePoint(cp))
            {
                ConsumeCodePoint();
                continue;
            }
            if(cp == U'\\')
            {
                m_resumeHandler = &CssTokenizerFilter::HashNameHandler;
                m_nextHandler = &CssTokenizerFilter::EscapeHandler;
                return true;
            }
            break;
        }
        EmitToken(cssToken::hash);
        m_nextHandler = &CssTokenizerFilter::StartToken;
        return true;
    }

    bool CssTokenizerFilter::AtKeywordHandler()
    {
        if(m_inputIndex >= m_inputSize)
        {
            return false;
        }
        ConsumeCodePoint(); //'@'
        int state = IdentStartState();
        if(state == -1 && !m_atEOS)
        {
            return false;
        }
        if(state == 1)
        {
            m_nextHandler = &CssTokenizerFilter::AtKeywordNameHandler;
        }
        else
        {
            EmitToken(cssToken::delim);
            m_nextHandler = &CssTokenizerFilter::StartToken;
        }
        return true;
    }

    bool CssTokenizerFilter::AtKeywordNameHandler()
    {
        for(;;)
        {
            uint32_t cp = PeekCodePoint();
            if(cp == kNoCodePoint)
            {
                if(!m_atEOS)
                {
                    return false;
                }
                break;
            }
            if(IsIdentCodePoint(cp))
            {
                ConsumeCodePoint();
                continue;
            }
            if(cp == U'\\')
            {
                m_resumeHandler = &CssTokenizerFilter::AtKeywordNameHandler;
                m_nextHandler = &CssTokenizerFilter::EscapeHandler;
                return true;
            }
            break;
        }
        EmitToken(cssToken::at_keyword);
        m_nextHandler = &CssTokenizerFilter::StartToken;
        return true;
    }

    bool CssTokenizerFilter::FunctionHandler()
    {
        if(m_inputIndex >= m_inputSize)
        {
            return false;
        }
        ConsumeCodePoint(); //'('
        EmitToken(cssToken::function);
        m_nextHandler = &CssTokenizerFilter::StartToken;
        return true;
    }

    bool CssTokenizerFilter::StringHandler()
    {
        for(;;)
        {
            uint32_t cp = PeekCodePoint();
            if(cp == kNoCodePoint)
            {
                if(!m_atEOS)
                {
                    return false;
                }
                EmitToken(cssToken::bad_string);
                m_nextHandler = &CssTokenizerFilter::StartToken;
                return true;
            }
            if(cp == m_stringQuote)
            {
                m_inputIndex++; //closing quote is not part of the token text
                EmitToken(cssToken::string);
                m_nextHandler = &CssTokenizerFilter::StartToken;
                return true;
            }
            if(IsNewline(cp))
            {
                EmitToken(cssToken::bad_string); //the newline is left for the next token
                m_nextHandler = &CssTokenizerFilter::StartToken;
                return true;
            }
            if(cp == U'\\')
            {
                m_resumeHandler = &CssTokenizerFilter::StringHandler;
                m_nextHandler = &CssTokenizerFilter::EscapeHandler;
                return true;
            }
            ConsumeCodePoint();
        }
    }

    bool CssTokenizerFilter::NumberHandler()
    {
        for(;;)
        {
            switch(m_numberState)
            {
                case 0: //optional sign
                {
                    uint32_t cp = PeekCodePoint();
                    if(cp == U'+' || cp == U'-')
                    {
                        ConsumeCodePoint();
                    }
                    m_numberState = 1;
                    break;
                }
                case 1: //integer part
                {
                    while(IsDigit(PeekCodePoint()))
                    {
                        ConsumeCodePoint();
                    }
                    uint32_t cp = PeekCodePoint();
                    if(cp == kNoCodePoint)
                    {
                        if(!m_atEOS)
                        {
                            return false;
                        }
                        m_numberState = 4;
                        break;
                    }
                    if(cp == U'.')
                    {
                        uint32_t after = PeekCodePoint(1);
                        if(after == kNoCodePoint)
                        {
                            if(!m_atEOS)
                            {
                                return false;
                            }
                            m_numberState = 4;
                            break;
                        }
                        if(IsDigit(after))
                        {
                            ConsumeCodePoint();
                            m_numberState = 2;
                            break;
                        }
                        m_numberState = 4;
                        break;
                    }
                    if(cp == U'e' || cp == U'E')
                    {
                        uint32_t next = PeekCodePoint(1);
                        if(next == kNoCodePoint)
                        {
                            if(!m_atEOS)
                            {
                                return false;
                            }
                            m_numberState = 4;
                            break;
                        }
                        uint32_t after = PeekCodePoint(2);
                        bool exponent = IsDigit(next) || ((next == U'+' || next == U'-') && IsDigit(after));
                        if(exponent)
                        {
                            ConsumeCodePoint();
                            m_numberState = 3;
                            break;
                        }
                        m_numberState = 4;
                        break;
                    }
                    m_numberState = 4;
                    break;
                }
                case 2: //fraction part
                {
                    while(IsDigit(PeekCodePoint()))
                    {
                        ConsumeCodePoint();
                    }
                    uint32_t cp = PeekCodePoint();
                    if(cp == kNoCodePoint)
                    {
                        if(!m_atEOS)
                        {
                            return false;
                        }
                        m_numberState = 4;
                        break;
                    }
                    if(cp == U'e' || cp == U'E')
                    {
                        uint32_t next = PeekCodePoint(1);
                        if(next == kNoCodePoint)
                        {
                            if(!m_atEOS)
                            {
                                return false;
                            }
                            m_numberState = 4;
                            break;
                        }
                        uint32_t after = PeekCodePoint(2);
                        bool exponent = IsDigit(next) || ((next == U'+' || next == U'-') && IsDigit(after));
                        if(exponent)
                        {
                            ConsumeCodePoint();
                            m_numberState = 3;
                            break;
                        }
                    }
                    m_numberState = 4;
                    break;
                }
                case 3: //exponent sign and digits
                {
                    uint32_t cp = PeekCodePoint();
                    if(cp == U'+' || cp == U'-')
                    {
                        ConsumeCodePoint();
                    }
                    while(IsDigit(PeekCodePoint()))
                    {
                        ConsumeCodePoint();
                    }
                    m_numberState = 4;
                    break;
                }
                default: //classify the suffix
                {
                    uint32_t cp = PeekCodePoint();
                    if(cp == kNoCodePoint)
                    {
                        if(!m_atEOS)
                        {
                            return false;
                        }
                        EmitToken(cssToken::number);
                        m_numberState = 0;
                        m_nextHandler = &CssTokenizerFilter::StartToken;
                        return true;
                    }
                    if(cp == U'%')
                    {
                        ConsumeCodePoint();
                        EmitToken(cssToken::percentage);
                        m_numberState = 0;
                        m_nextHandler = &CssTokenizerFilter::StartToken;
                        return true;
                    }
                    int state = IdentStartState();
                    if(state == -1)
                    {
                        if(!m_atEOS)
                        {
                            return false;
                        }
                        EmitToken(cssToken::number);
                        m_numberState = 0;
                        m_nextHandler = &CssTokenizerFilter::StartToken;
                        return true;
                    }
                    if(state == 1)
                    {
                        m_nextHandler = &CssTokenizerFilter::DimensionNameHandler;
                        return true;
                    }
                    EmitToken(cssToken::number);
                    m_numberState = 0;
                    m_nextHandler = &CssTokenizerFilter::StartToken;
                    return true;
                }
            }
        }
    }

    bool CssTokenizerFilter::DimensionNameHandler()
    {
        for(;;)
        {
            uint32_t cp = PeekCodePoint();
            if(cp == kNoCodePoint)
            {
                if(!m_atEOS)
                {
                    return false;
                }
                break;
            }
            if(IsIdentCodePoint(cp))
            {
                ConsumeCodePoint();
                continue;
            }
            if(cp == U'\\')
            {
                m_resumeHandler = &CssTokenizerFilter::DimensionNameHandler;
                m_nextHandler = &CssTokenizerFilter::EscapeHandler;
                return true;
            }
            break;
        }
        EmitToken(cssToken::dimension);
        m_numberState = 0;
        m_nextHandler = &CssTokenizerFilter::StartToken;
        return true;
    }

    bool CssTokenizerFilter::UrlHandler()
    {
        //entered with the "url" name in the arena and the current code point '('
        for(;;)
        {
            switch(m_urlState)
            {
                case 0: //consume the '('
                {
                    if(m_inputIndex >= m_inputSize)
                    {
                        return false;
                    }
                    ConsumeCodePoint();
                    m_urlState = 1;
                    break;
                }
                case 1: //leading whitespace, then url vs function
                {
                    size_t run = 0;
                    while(IsWhitespace(PeekCodePoint(run)))
                    {
                        run++;
                    }
                    uint32_t cp = PeekCodePoint(run);
                    if(cp == kNoCodePoint)
                    {
                        if(!m_atEOS)
                        {
                            return false;
                        }
                    }
                    else if(cp == U'"' || cp == U'\'' || cp == U'(' || IsNonPrintable(cp))
                    {
                        //not a url: the name plus '(' is a function token
                        EmitToken(cssToken::function);
                        m_urlState = 0;
                        m_nextHandler = &CssTokenizerFilter::StartToken;
                        return true;
                    }
                    m_inputIndex += run; //leading whitespace is not part of the value
                    m_urlState = 2;
                    break;
                }
                default: //url body
                {
                    uint32_t cp = PeekCodePoint();
                    if(cp == kNoCodePoint)
                    {
                        if(!m_atEOS)
                        {
                            return false;
                        }
                        TrimTrailingWhitespace();
                        EmitToken(cssToken::url);
                        m_urlState = 0;
                        m_nextHandler = &CssTokenizerFilter::StartToken;
                        return true;
                    }
                    if(cp == U')')
                    {
                        ConsumeCodePoint();
                        TrimTrailingWhitespace();
                        EmitToken(cssToken::url);
                        m_urlState = 0;
                        m_nextHandler = &CssTokenizerFilter::StartToken;
                        return true;
                    }
                    if(cp == U'"' || cp == U'\'' || cp == U'(' || IsNonPrintable(cp) || IsNewline(cp))
                    {
                        TrimTrailingWhitespace();
                        EmitToken(cssToken::bad_url);
                        //consume to the closing ')' or EOF, discarding
                        for(;;)
                        {
                            uint32_t bad = PeekCodePoint();
                            if(bad == kNoCodePoint)
                            {
                                break;
                            }
                            m_inputIndex++;
                            if(bad == U')')
                            {
                                break;
                            }
                        }
                        m_urlState = 0;
                        m_nextHandler = &CssTokenizerFilter::StartToken;
                        return true;
                    }
                    if(cp == U'\\')
                    {
                        m_resumeHandler = &CssTokenizerFilter::UrlHandler;
                        m_nextHandler = &CssTokenizerFilter::EscapeHandler;
                        return true;
                    }
                    ConsumeCodePoint();
                    break;
                }
            }
        }
    }

    void CssTokenizerFilter::TrimTrailingWhitespace()
    {
        while(m_arena.size() > m_tokenStart && IsWhitespace(static_cast<uint32_t>(m_arena.back())))
        {
            m_arena.pop_back();
        }
    }

    bool CssTokenizerFilter::WhitespaceHandler()
    {
        for(;;)
        {
            uint32_t cp = PeekCodePoint();
            if(cp == kNoCodePoint)
            {
                if(!m_atEOS)
                {
                    return false;
                }
                break;
            }
            if(!IsWhitespace(cp))
            {
                break;
            }
            ConsumeCodePoint();
        }
        EmitToken(cssToken::whitespace);
        m_nextHandler = &CssTokenizerFilter::StartToken;
        return true;
    }

    bool CssTokenizerFilter::CommentHandler()
    {
        if(m_inputIndex >= m_inputSize)
        {
            if(!m_atEOS)
            {
                return false;
            }
            if(m_arena.size() > m_tokenStart)
            {
                EmitToken(cssToken::comment);
            }
            m_commentStar = false;
            m_nextHandler = &CssTokenizerFilter::StartToken;
            return true;
        }
        //current code point is '/'
        uint32_t next = PeekCodePoint(1);
        if(next == kNoCodePoint)
        {
            if(!m_atEOS)
            {
                return false;
            }
            ConsumeCodePoint();
            EmitToken(cssToken::delim);
            m_nextHandler = &CssTokenizerFilter::StartToken;
            return true;
        }
        if(next != U'*')
        {
            ConsumeCodePoint();
            EmitToken(cssToken::delim);
            m_nextHandler = &CssTokenizerFilter::StartToken;
            return true;
        }
        ConsumeCodePoint();
        ConsumeCodePoint();
        for(;;)
        {
            uint32_t cp = PeekCodePoint();
            if(cp == kNoCodePoint)
            {
                if(!m_atEOS)
                {
                    return false;
                }
                EmitToken(cssToken::comment);
                m_commentStar = false;
                m_nextHandler = &CssTokenizerFilter::StartToken;
                return true; //unterminated comment at EOF: the comment runs to EOF
            }
            ConsumeCodePoint();
            if(m_commentStar && cp == U'/')
            {
                m_commentStar = false;
                EmitToken(cssToken::comment);
                m_nextHandler = &CssTokenizerFilter::StartToken;
                return true;
            }
            m_commentStar = (cp == U'*');
        }
    }

    bool CssTokenizerFilter::CDOHandler()
    {
        uint32_t a = PeekCodePoint(1);
        uint32_t b = PeekCodePoint(2);
        uint32_t c = PeekCodePoint(3);
        if(a == kNoCodePoint || b == kNoCodePoint || c == kNoCodePoint)
        {
            if(!m_atEOS)
            {
                return false;
            }
            ConsumeCodePoint();
            EmitToken(cssToken::delim);
            m_nextHandler = &CssTokenizerFilter::StartToken;
            return true;
        }
        if(a == U'!' && b == U'-' && c == U'-')
        {
            ConsumeCodePoint();
            ConsumeCodePoint();
            ConsumeCodePoint();
            ConsumeCodePoint();
            EmitToken(cssToken::CDO);
            m_nextHandler = &CssTokenizerFilter::StartToken;
            return true;
        }
        ConsumeCodePoint();
        EmitToken(cssToken::delim);
        m_nextHandler = &CssTokenizerFilter::StartToken;
        return true;
    }

    bool CssTokenizerFilter::DashHandler()
    {
        if(m_inputIndex >= m_inputSize)
        {
            return false;
        }
        uint32_t a = PeekCodePoint(1);
        uint32_t b = PeekCodePoint(2);
        if(a == U'-' && b == U'>')
        {
            ConsumeCodePoint();
            ConsumeCodePoint();
            ConsumeCodePoint();
            EmitToken(cssToken::CDC);
            m_nextHandler = &CssTokenizerFilter::StartToken;
            return true;
        }
        if(a == kNoCodePoint && !m_atEOS)
        {
            return false;
        }
        if(NumberStartState() == 1)
        {
            m_nextHandler = &CssTokenizerFilter::NumberHandler;
            return true;
        }
        int state = IdentStartState();
        if(state == -1 && !m_atEOS)
        {
            return false;
        }
        if(state == 1)
        {
            m_nextHandler = &CssTokenizerFilter::IdentHandler;
            return true;
        }
        uint32_t cp = PeekCodePoint();
        if(cp == kNoCodePoint && !m_atEOS)
        {
            return false;
        }
        ConsumeCodePoint();
        EmitToken(cssToken::delim);
        m_nextHandler = &CssTokenizerFilter::StartToken;
        return true;
    }

}}}}//qor::data::parser::css
