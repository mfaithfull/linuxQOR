// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "double_escape_frame_base.h"
#include "../../charclass.h"

namespace qor { namespace protocols { namespace yaml {

int DoubleEscapeFrameBase::StartsDoubleChar(YamlEnv& e, size_t off, bool allowWhite)
{
    e.Ensure(off + 1);
    if(e.ViewSize() < off + 1)
    {
        return e.AtEnd() ? 0 : -1;
    }
    const uint32_t c = e.At(off);
    if(c == 0x5C)   //'\'
    {
        e.Ensure(off + 2);
        if(e.ViewSize() < off + 2)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t nx = e.At(off + 1);
        return (charclass::b_line_feed(nx) || charclass::b_carriage_return(nx)) ? 0 : 1;
    }
    if(!charclass::nb_json(c) || c == 0x22)   //'"'
    {
        return 0;
    }
    if(!allowWhite && charclass::s_white(c))
    {
        return 0;
    }
    return 1;
}

int DoubleEscapeFrameBase::DecodeStep(YamlEnv& e, bool allowWhite)
{
    std::string& out = *m_text;
    for(;;)
    {
        if(m_state == 0)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                return e.AtEnd() ? 0 : -1;
            }
            const uint32_t c = e.At(0);
            if(c == 0x5C)   //'\'
            {
                //c-ns-esc-char excludes '\' + break (the escaped-break
                //production owns it), so decline when a break follows.
                e.Ensure(2);
                if(e.ViewSize() < 2)
                {
                    return e.AtEnd() ? 0 : -1;
                }
                const uint32_t nx = e.At(1);
                if(charclass::b_line_feed(nx) || charclass::b_carriage_return(nx))
                {
                    return 0;
                }
                e.Commit(1);
                m_state = 1;
                continue;
            }
            if(charclass::nb_json(c) && c != 0x22 && (allowWhite || !charclass::s_white(c)))
            {
                e.Commit(1);
                YamlEnv::AppendUTF8(out, c);
                return 1;
            }
            return 0;
        }
        if(m_state == 1)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: incomplete escape at end of input");
                }
                return -1;
            }
            const uint32_t ev = e.At(0);
            uint32_t cp = 0;
            switch(ev)
            {
            case '0': cp = 0x00; break;   //ns-esc-null
            case 'a': cp = 0x07; break;   //ns-esc-bell
            case 'b': cp = 0x08; break;   //ns-esc-backspace
            case 't': cp = 0x09; break;   //ns-esc-horizontal-tab 't'
            case 0x09: cp = 0x09; break;  //ns-esc-horizontal-tab x09
            case 'n': cp = 0x0A; break;   //ns-esc-line-feed
            case 'v': cp = 0x0B; break;   //ns-esc-vertical-tab
            case 'f': cp = 0x0C; break;   //ns-esc-form-feed
            case 'r': cp = 0x0D; break;   //ns-esc-carriage-return
            case 'e': cp = 0x1B; break;   //ns-esc-escape
            case ' ': cp = 0x20; break;   //ns-esc-space
            case '"': cp = 0x22; break;   //ns-esc-double-quote
            case '/': cp = 0x2F; break;   //ns-esc-slash
            case 0x5C: cp = 0x5C; break;  //ns-esc-backslash
            case 'N': cp = 0x85; break;   //ns-esc-next-line
            case '_': cp = 0xA0; break;   //ns-esc-non-breaking-space
            case 'L': cp = 0x2028; break; //ns-esc-line-separator
            case 'P': cp = 0x2029; break; //ns-esc-paragraph-separator
            case 'x': case 'u': case 'U':
                e.Commit(1);
                m_hexNeed = (ev == 'x') ? 2 : ((ev == 'u') ? 4 : 8);
                m_hexGot = 0;
                m_hex = 0;
                m_state = 2;
                continue;
            default:
                throw Serious("yaml grammar: invalid escape character in double-quoted scalar");
            }
            e.Commit(1);
            YamlEnv::AppendUTF8(out, cp);
            m_state = 0;
            return 1;
        }
        //state == 2: ns-esc-8/16/32-bit hex digits
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: truncated hex escape in double-quoted scalar");
            }
            return -1;
        }
        const uint32_t d = e.At(0);
        if(!charclass::ns_hex_digit(d))
        {
            throw Serious("yaml grammar: invalid hex digit in double-quoted scalar escape");
        }
        m_hex = (m_hex << 4) | YamlEnv::HexValue(d);
        e.Commit(1);
        ++m_hexGot;
        if(m_hexGot >= m_hexNeed)
        {
            YamlEnv::AppendUTF8(out, m_hex);
            m_hex = 0;
            m_hexGot = 0;
            m_hexNeed = 0;
            m_state = 0;
            return 1;
        }
    }
}

}}} //qor::protocols::yaml
