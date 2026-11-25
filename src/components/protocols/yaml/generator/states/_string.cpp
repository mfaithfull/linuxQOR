// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_string.md

#include "src/configuration/configuration.h"

#include <cstddef>
#include <cctype>
#include <string>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/io/generator/result.h"
#include "_string.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

namespace {

    //The parser resolves an untagged plain scalar through the core schema
    //(YamlEnv::ResolveScalar). Plain text that re-resolves to null, a bool
    //or a number would change the model type on the round trip, so it has
    //to be quoted. These guards mirror that resolution.

    bool ResolvesToNull(const std::string& t)
    {
        return t == "~" || t == "null" || t == "Null" || t == "NULL";
    }

    bool ResolvesToBool(const std::string& t)
    {
        return t == "true" || t == "True" || t == "TRUE"
            || t == "false" || t == "False" || t == "FALSE";
    }

    bool ResolvesToNumber(const std::string& t)
    {
        if(t.empty())
        {
            return false;
        }
        size_t i = 0;
        if(t[0] == '+' || t[0] == '-')
        {
            i = 1;
        }
        if(i >= t.size())
        {
            return false;
        }
        if(t[i] == '.' && i + 1 < t.size())
        {
            const std::string rest = t.substr(i + 1);
            if(rest == "inf" || rest == "Inf" || rest == "INF"
                || rest == "nan" || rest == "NaN" || rest == "NAN")
            {
                return true;
            }
        }
        if(t[i] == '0' && i + 2 < t.size())
        {
            const char radixChar = static_cast<char>(std::tolower(static_cast<unsigned char>(t[i + 1])));
            if(radixChar == 'x')
            {
                for(size_t k = i + 2; k < t.size(); ++k)
                {
                    const unsigned char u = static_cast<unsigned char>(t[k]);
                    const bool hex = (u >= '0' && u <= '9') || (u >= 'a' && u <= 'f') || (u >= 'A' && u <= 'F');
                    if(!hex)
                    {
                        return false;
                    }
                }
                return true;
            }
            if(radixChar == 'o')
            {
                for(size_t k = i + 2; k < t.size(); ++k)
                {
                    if(t[k] < '0' || t[k] > '7')
                    {
                        return false;
                    }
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
        return j == t.size();
    }

    //1 = the text can be written as a plain scalar and still resolve back to
    //the same string model.
    bool IsPlainSafe(const std::string& t)
    {
        if(t.empty())
        {
            return false;
        }
        const char first = t.front();
        if(first == ' ' || first == '\t')
        {
            return false;
        }
        //Leading indicators are conservatively quoted: several are only
        //indicators when followed by a space, but quoting is always safe.
        static const char indicators[] = "-?:,[]{}#&*!|>'\"%@`";
        if(std::string(indicators).find(first) != std::string::npos)
        {
            return false;
        }
        if(t.back() == ' ' || t.back() == '\t' || t.back() == ':')
        {
            return false;
        }
        for(char ch : t)
        {
            const unsigned char u = static_cast<unsigned char>(ch);
            if(u < 0x20 || u == 0x7f)
            {
                return false;
            }
        }
        if(t.find(": ") != std::string::npos || t.find(" #") != std::string::npos)
        {
            return false;
        }
        return !ResolvesToNull(t) && !ResolvesToBool(t) && !ResolvesToNumber(t);
    }

    //1 = every code point in the text can appear literally inside a single
    //quoted scalar. Line breaks fold to spaces and other C0 controls are not
    //allowed, so text holding them needs the double-quoted form.
    bool CanBeSingleQuoted(const std::string& t)
    {
        for(char ch : t)
        {
            const unsigned char u = static_cast<unsigned char>(ch);
            if((u < 0x20 && u != 0x09) || u == 0x7f)
            {
                return false;
            }
        }
        return true;
    }

    void AppendDoubleQuoted(std::string& out, const std::string& t)
    {
        auto hexDigit = [](unsigned char nibble)->char
        {
            return static_cast<char>(nibble < 10
                ? static_cast<char>('0' + nibble)
                : static_cast<char>('a' + (nibble - 10)));
        };

        out.push_back('"');

        for(char ch : t)
        {
            const unsigned char u = static_cast<unsigned char>(ch);

            switch(ch)
            {
                case '"':
                {
                    out.push_back('\\');
                    out.push_back('"');
                    break;
                }
                case '\\':
                {
                    out.push_back('\\');
                    out.push_back('\\');
                    break;
                }
                case '\n':
                {
                    out.push_back('\\');
                    out.push_back('n');
                    break;
                }
                case '\t':
                {
                    out.push_back('\\');
                    out.push_back('t');
                    break;
                }
                case '\r':
                {
                    out.push_back('\\');
                    out.push_back('r');
                    break;
                }
                default:
                {
                    if(u < 0x20 || u == 0x7f)
                    {
                        out.push_back('\\');
                        out.push_back('u');
                        out.push_back('0');
                        out.push_back('0');
                        out.push_back(hexDigit(static_cast<unsigned char>((u >> 4) & 0xf)));
                        out.push_back(hexDigit(static_cast<unsigned char>(u & 0xf)));
                    }
                    else
                    {
                        //Bytes at or above 0x80 are UTF-8 payload and are
                        //written verbatim so the decoded string is preserved.
                        out.push_back(ch);
                    }
                    break;
                }
            }
        }

        out.push_back('"');
    }

    void AppendSingleQuoted(std::string& out, const std::string& t)
    {
        out.push_back('\'');

        for(char ch : t)
        {
            if(ch == '\'')
            {
                out.push_back('\'');
            }
            out.push_back(ch);
        }

        out.push_back('\'');
    }

}//anonymous namespace

    _string::_string(qor::components::generator::Generator* generator, qor::protocols::model::yaml::String* string) :
        qor::components::generator::GeneratorState(generator),
        m_text(),
        m_position(0)
    {
        //Build the quoted or plain form up front so that Enter only has to
        //walk over the characters that have already been produced.
        const std::string text = string->GetValue();
        const model::yaml::ScalarStyle style = string->GetStyle();

        switch(style)
        {
            case model::yaml::ScalarStyle::single:
            {
                if(CanBeSingleQuoted(text))
                {
                    AppendSingleQuoted(m_text, text);
                }
                else
                {
                    AppendDoubleQuoted(m_text, text);
                }
                break;
            }
            case model::yaml::ScalarStyle::literal:
            case model::yaml::ScalarStyle::folded:
            {
                //Block styles belong to _blockscalar; a string state driven
                //directly with a block style falls back to the double-quoted
                //form, which preserves the payload exactly.
                AppendDoubleQuoted(m_text, text);
                break;
            }
            case model::yaml::ScalarStyle::plain:
            default:
            {
                if(IsPlainSafe(text))
                {
                    m_text = text;
                }
                else
                {
                    AppendDoubleQuoted(m_text, text);
                }
                break;
            }
        }

        Enter = [this]()->void
        {
            if(m_position < m_text.size())
            {
                Workflow()->PushState(new_ref<qor::components::generator::ASCIIChar>(GetGenerator(), static_cast<byte>(m_text[m_position])));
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

    _string::~_string() noexcept = default;

}}}}//qor::protocols::generator::yaml
