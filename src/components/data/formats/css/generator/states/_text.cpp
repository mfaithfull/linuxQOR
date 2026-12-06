// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/generator/states/_text.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <string>

#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "_text.h"

namespace qor { namespace data { namespace generator { namespace css {

    namespace {

        bool IsDigit(char32_t codePoint)
        {
            return codePoint >= U'0' && codePoint <= U'9';
        }

        bool IsNameCodePoint(char32_t codePoint)
        {
            return (codePoint >= U'a' && codePoint <= U'z')
                || (codePoint >= U'A' && codePoint <= U'Z')
                || (codePoint >= U'0' && codePoint <= U'9')
                || codePoint == U'-'
                || codePoint == U'_';
        }

        bool IsAsciiWhitespace(char32_t codePoint)
        {
            return codePoint == U' '
                || codePoint == U'\t'
                || codePoint == U'\n'
                || codePoint == U'\r'
                || codePoint == U'\f';
        }

        bool IsControl(char32_t codePoint)
        {
            return codePoint < 0x20 || codePoint == 0x7f;
        }

        bool IsSafeStructural(char32_t codePoint)
        {
            switch(codePoint)
            {
                case U':':
                case U',':
                case U'.':
                case U'#':
                case U'(':
                case U')':
                case U'[':
                case U']':
                case U'*':
                case U'>':
                case U'+':
                case U'~':
                case U'=':
                case U'|':
                case U'^':
                case U'$':
                case U'?':
                case U'%':
                case U'&':
                    return true;
                default:
                    return false;
            }
        }

    }

    _text::_text(qor::components::generator::Generator* generator, const std::u32string& text, TextMode mode) :
        qor::components::generator::GeneratorState(generator),
        m_text(),
        m_length(0),
        m_position(0)
    {
        auto appendHexEscape = [this](char32_t codePoint)->void
        {
            char digits[6];
            size_t count(0);

            if(codePoint == 0)
            {
                digits[count++] = '0';
            }
            else
            {
                char32_t value(codePoint);
                while(value != 0 && count < 6)
                {
                    byte nibble(static_cast<byte>(value & 0xf));
                    digits[count++] = static_cast<char>(nibble < 0xa
                        ? static_cast<char>('0' + nibble)
                        : static_cast<char>('a' + (nibble - 0xa)));
                    value >>= 4;
                }
            }

            m_text.push_back(static_cast<byte>('\\'));
            for(size_t index(count); index > 0; --index)
            {
                m_text.push_back(static_cast<byte>(digits[index - 1]));
            }
            m_text.push_back(static_cast<byte>(' '));
        };

        auto appendShortEscape = [this](char32_t codePoint)->void
        {
            m_text.push_back(static_cast<byte>('\\'));
            m_text.push_back(static_cast<byte>(codePoint));
        };

        auto appendUtf8 = [this](char32_t codePoint)->void
        {
            uint32_t value = static_cast<uint32_t>(codePoint);
            if(value < 0x80)
            {
                m_text.push_back(static_cast<byte>(value));
            }
            else if(value < 0x800)
            {
                m_text.push_back(static_cast<byte>(0xC0u | (value >> 6)));
                m_text.push_back(static_cast<byte>(0x80u | (value & 0x3Fu)));
            }
            else if(value < 0x10000)
            {
                m_text.push_back(static_cast<byte>(0xE0u | (value >> 12)));
                m_text.push_back(static_cast<byte>(0x80u | ((value >> 6) & 0x3Fu)));
                m_text.push_back(static_cast<byte>(0x80u | (value & 0x3Fu)));
            }
            else
            {
                m_text.push_back(static_cast<byte>(0xF0u | (value >> 18)));
                m_text.push_back(static_cast<byte>(0x80u | ((value >> 12) & 0x3Fu)));
                m_text.push_back(static_cast<byte>(0x80u | ((value >> 6) & 0x3Fu)));
                m_text.push_back(static_cast<byte>(0x80u | (value & 0x3Fu)));
            }
        };

        m_text.reserve(text.size() * 2);

        if(mode == TextMode::comment)
        {
            if(text.empty())
            {
                m_length = 0;
                Enter = [this]()->void
                {
                    m_result.code = qor::components::generator::Result::SUCCESS;
                    Workflow()->PopState();
                };
                Resume = [this]()->void
                {
                };
                return;
            }

            m_text.reserve((text.size() * 4) + 4);

            bool opens = text.size() >= 2 && text[0] == U'/' && text[1] == U'*';
            bool closes = text.size() >= 2 && text[text.size() - 2] == U'*' && text[text.size() - 1] == U'/';
            size_t innerStart = opens ? 2 : 0;
            size_t innerEnd = closes ? text.size() - 2 : text.size();

            if(opens || !closes)
            {
                m_text.push_back(static_cast<byte>('/'));
                m_text.push_back(static_cast<byte>('*'));
            }

            for(size_t index(innerStart); index < innerEnd; ++index)
            {
                const char32_t ch(text[index]);

                if(ch == U'*' && (index + 1) < innerEnd && text[index + 1] == U'/')
                {
                    m_text.push_back(static_cast<byte>('*'));
                    m_text.push_back(static_cast<byte>(' '));
                    ++index;
                    continue;
                }

                appendUtf8(ch);
            }

            if(!opens || closes)
            {
                m_text.push_back(static_cast<byte>('*'));
                m_text.push_back(static_cast<byte>('/'));
            }

            m_length = m_text.size();
            Enter = [this]()->void
            {
                if(m_position < m_length)
                {
                    Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), m_text[m_position]));
                }
                else
                {
                    m_result.code = qor::components::generator::Result::SUCCESS;
                    Workflow()->PopState();
                }
            };
            Resume = [this]()->void
            {
                ++m_position;
            };
            return;
        }

        for(size_t index(0); index < text.size(); ++index)
        {
            const char32_t ch(text[index]);
            bool pass(false);
            bool hex(false);
            bool shortEscape(false);

            if(mode == TextMode::ident)
            {
                bool leadingDigit = (index == 0 && IsDigit(ch));
                bool leadingDashDigit = (index == 0
                    && ch == U'-'
                    && (index + 1) < text.size()
                    && IsDigit(text[index + 1]));

                if(IsNameCodePoint(ch) && !leadingDigit && !leadingDashDigit)
                {
                    pass = true;
                }

                if(!pass)
                {
                    if(leadingDigit || leadingDashDigit || IsControl(ch) || ch >= 0x80)
                    {
                        hex = true;
                    }
                    else
                    {
                        shortEscape = true;
                    }
                }
            }
            else
            {
                if(IsAsciiWhitespace(ch) || IsSafeStructural(ch))
                {
                    pass = true;
                }
                else if(ch == U';'
                    || ch == U'{'
                    || ch == U'}'
                    || ch == U'"'
                    || ch == U'\''
                    || ch == U'\\'
                    || (mode == TextMode::value && ch == U'!'))
                {
                    shortEscape = true;
                }
                else if(IsControl(ch) || ch >= 0x80)
                {
                    hex = true;
                }
                else
                {
                    pass = true;
                }
            }

            if(pass)
            {
                m_text.push_back(static_cast<byte>(ch));
            }
            else if(hex)
            {
                appendHexEscape(ch);
            }
            else if(shortEscape)
            {
                appendShortEscape(ch);
            }
        }

        m_length = m_text.size();

        Enter = [this]()->void
        {
            if(m_position < m_length)
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), m_text[m_position]));
            }
            else
            {
                m_result.code = qor::components::generator::Result::SUCCESS;
                Workflow()->PopState();
            }
        };

        Resume = [this]()->void
        {
            ++m_position;
        };
    }

    _text::~_text() noexcept = default;

}}}}//qor::data::generator::css
