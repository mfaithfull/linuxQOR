// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "flow_quoted.h"
#include "../charclass.h"

//Double-quoted scalar chains (grammar section 7). The strict escape table is
//D7: an unknown escape character or a truncated hex escape latches a grammar
//error. The character predicates decline '\' + line break because the
//section-7 c-ns-esc-char production excludes it - s-double-escaped owns the
//line continuation. The single-quoted productions (part 2) share the
//quoted-text machinery through c-quoted-quote.

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //b-break as one unit at view offset off: 2 for CRLF, 1 for a lone CR or
    //LF, 0 when the item at off is not a break, -1 when more data is needed
    //(check AtEnd() to tell EOS from a starved ring).
    int BreakLenAt(YamlEnv& e, size_t off)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return -1;
        }
        const uint32_t c = e.At(off);
        if(charclass::b_line_feed(c))
        {
            return 1;
        }
        if(charclass::b_carriage_return(c))
        {
            e.Ensure(off + 2);
            if(e.ViewSize() < off + 2)
            {
                return e.AtEnd() ? 1 : -1;
            }
            return e.At(off + 1) == 0x0A ? 2 : 1;
        }
        return 0;
    }

    //One complete l-empty(n,FLOW-IN) blank line at view offset off (a white
    //run then one break; tabs count only once the run has reached n spaces,
    //mirroring the foundational blank-line rule): returns its total length,
    //0 when the line at off is not blank or the input ends, -1 when more
    //data is needed. Peek-only.
    int BlankLineAt(YamlEnv& e, size_t n, size_t off)
    {
        size_t scan = off;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                return e.AtEnd() ? 0 : -1;
            }
            const uint32_t c = e.At(scan);
            if(charclass::s_space(c))
            {
                ++scan;
                continue;
            }
            if(charclass::s_tab(c) && (scan - off) >= n)
            {
                ++scan;
                continue;
            }
            break;
        }
        const int brk = BreakLenAt(e, scan);
        if(brk < 0)
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(brk == 0)
        {
            return 0;
        }
        return static_cast<int>(scan - off + static_cast<size_t>(brk));
    }

    //Commits one complete blank line at the view front. 1 = committed,
    //0 = stopped without consuming, -1 = more data needed.
    int CommitBlankLines(YamlEnv& e, size_t n)
    {
        const int len = BlankLineAt(e, n, 0);
        if(len < 0)
        {
            return -1;
        }
        if(len == 0)
        {
            return 0;
        }
        e.Commit(static_cast<size_t>(len));
        return 1;
    }

    //1 = the item at view offset off starts an (nb|ns)-double-char token,
    //0 = it starts none, -1 = more data needed. Mirrors the state-0
    //decisions of TryDoubleChar without consuming anything.
    int StartsDoubleChar(YamlEnv& e, size_t off, bool allowWhite)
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

    //Consumes one nb-double-char at the view front, appending its decoded
    //text. 1 = one character consumed, 0 = the front item starts no
    //nb-double-char (nothing consumed), -1 = a partial escape token was
    //consumed and more data is needed (re-call with the same machine
    //state). state: 0 token start, 1 backslash consumed, 2 hex digits
    //pending (hexNeed/hexGot/hex carry the incremental escape machine).
    int TryDoubleChar(YamlEnv& e, std::string& out, int& state, int& hexNeed, int& hexGot, uint32_t& hex, bool allowWhite)
    {
        for(;;)
        {
            if(state == 0)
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
                    state = 1;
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
            if(state == 1)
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
                    hexNeed = (ev == 'x') ? 2 : ((ev == 'u') ? 4 : 8);
                    hexGot = 0;
                    hex = 0;
                    state = 2;
                    continue;
                default:
                    throw Serious("yaml grammar: invalid escape character in double-quoted scalar");
                }
                e.Commit(1);
                YamlEnv::AppendUTF8(out, cp);
                state = 0;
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
            hex = (hex << 4) | YamlEnv::HexValue(d);
            e.Commit(1);
            ++hexGot;
            if(hexGot >= hexNeed)
            {
                YamlEnv::AppendUTF8(out, hex);
                hex = 0;
                hexGot = 0;
                hexNeed = 0;
                state = 0;
                return 1;
            }
        }
    }

    //Greedy double-quoted character run for the repetition productions
    //((nb-double-char* and (s-white* ns-double-char)*)) returns 0 when the
    //run is complete, -1 when more data is needed. Inline white is
    //appended verbatim only when a further character follows on the same
    //line; a white run that ends the run is left for the break or
    //end-of-text productions.
    int DoubleRun(YamlEnv& e, std::string& out, int& state, int& hexNeed, int& hexGot, uint32_t& hex, bool allowWhite)
    {
        for(;;)
        {
            const int r = TryDoubleChar(e, out, state, hexNeed, hexGot, hex, allowWhite);
            if(r == 1)
            {
                continue;
            }
            if(r < 0)
            {
                return -1;
            }
            size_t scan = 0;
            for(;;)
            {
                e.Ensure(scan + 1);
                if(e.ViewSize() < scan + 1)
                {
                    return e.AtEnd() ? 0 : -1;
                }
                if(!charclass::s_white(e.At(scan)))
                {
                    break;
                }
                ++scan;
            }
            if(scan == 0)
            {
                return 0;
            }
            const int s = StartsDoubleChar(e, scan, allowWhite);
            if(s < 0)
            {
                return -1;
            }
            if(s == 0)
            {
                return 0;
            }
            for(size_t i = 0; i < scan; ++i)
            {
                YamlEnv::AppendUTF8(out, e.At(i));
            }
            e.Commit(scan);
        }
    }

    //1 = an escaped break (the s-double-escaped branch), 2 = a plain
    //foldable break (the s-flow-folded branch), 0 = no break from here,
    //-1 = more data needed. The leading s-white* is not consumed; for the
    //folded branch blanks counts the complete blank lines after the first
    //break (the line-feed count of the fold text).
    int PeekDoubleBreak(YamlEnv& e, size_t n, size_t& blanks)
    {
        blanks = 0;
        size_t scan = 0;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                return e.AtEnd() ? 0 : -1;
            }
            const uint32_t c = e.At(scan);
            if(charclass::s_white(c))
            {
                ++scan;
                continue;
            }
            if(c == 0x5C)   //'\'
            {
                e.Ensure(scan + 2);
                if(e.ViewSize() < scan + 2)
                {
                    return e.AtEnd() ? 0 : -1;
                }
                const uint32_t nx = e.At(scan + 1);
                return (charclass::b_line_feed(nx) || charclass::b_carriage_return(nx)) ? 1 : 0;
            }
            const int brk = BreakLenAt(e, scan);
            if(brk < 0)
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(brk == 0)
            {
                return 0;
            }
            size_t off = scan + static_cast<size_t>(brk);
            for(;;)
            {
                const int bl = BlankLineAt(e, n, off);
                if(bl < 0)
                {
                    return -1;   //a blank line is only half visible; the fold count is not final
                }
                if(bl == 0)
                {
                    break;
                }
                ++blanks;
                off += static_cast<size_t>(bl);
            }
            return 2;
        }
    }

    //Commits a greedy inline s-white run verbatim into out.
    void CommitWhiteRunVerbatim(YamlEnv& e, std::string& out)
    {
        for(;;)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                return;
            }
            if(!charclass::s_white(e.At(0)))
            {
                return;
            }
            YamlEnv::AppendUTF8(out, e.At(0));
            e.Commit(1);
        }
    }
}//anonymous namespace

//---- nb-double-char ----

nb_double_char::nb_double_char(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_double_char::~nb_double_char() noexcept = default;

void nb_double_char::Run()
{
    const int r = TryDoubleChar(*m_env, *m_text, m_state, m_hexNeed, m_hexGot, m_hex, true);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: nb-double-char expected a double-quoted character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-double-char ----

ns_double_char::ns_double_char(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_double_char::~ns_double_char() noexcept = default;

void ns_double_char::Run()
{
    const int r = TryDoubleChar(*m_env, *m_text, m_state, m_hexNeed, m_hexGot, m_hex, false);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: ns-double-char expected a non-space double-quoted character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-quoted-quote ----

c_quoted_quote::c_quoted_quote(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

c_quoted_quote::~c_quoted_quote() noexcept = default;

void c_quoted_quote::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(2);
    if(e.ViewSize() < 2)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-quoted-quote ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x27 || e.At(1) != 0x27)
    {
        throw Serious("yaml grammar: c-quoted-quote expected a doubled single quote");
    }
    e.Commit(2);
    m_text->push_back('\'');
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- nb-double-one-line ----

nb_double_one_line::nb_double_one_line(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_double_one_line::~nb_double_one_line() noexcept = default;

void nb_double_one_line::Run()
{
    if(DoubleRun(*m_env, *m_text, m_state, m_hexNeed, m_hexGot, m_hex, true) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- nb-ns-double-in-line ----

nb_ns_double_in_line::nb_ns_double_in_line(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_ns_double_in_line::~nb_ns_double_in_line() noexcept = default;

void nb_ns_double_in_line::Run()
{
    if(DoubleRun(*m_env, *m_text, m_state, m_hexNeed, m_hexGot, m_hex, false) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- nb-double-text(n,c) ----

nb_double_text::nb_double_text(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_double_text::~nb_double_text() noexcept = default;

void nb_double_text::Run()
{
    if(m_phase == 0)
    {
        if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<nb_double_one_line>(GetParser(), m_env, m_text);
        }
        else
        {
            m_child = new_ref<nb_double_multi_line>(GetParser(), m_env, m_n, m_text);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-double-quoted(n,c) ----

c_double_quoted::c_double_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

c_double_quoted::~c_double_quoted() noexcept = default;

void c_double_quoted::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-double-quoted ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) != 0x22)
        {
            throw Serious("yaml grammar: c-double-quoted expected an opening double quote");
        }
        e.Commit(1);
        m_text.clear();
        if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<nb_double_one_line>(GetParser(), m_env, &m_text);
        }
        else
        {
            m_child = new_ref<nb_double_multi_line>(GetParser(), m_env, m_n, &m_text);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: unclosed double-quoted scalar at end of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x22)
    {
        throw Serious("yaml grammar: c-double-quoted expected a closing double quote");
    }
    e.Commit(1);
    //String node, applied through the env's pending property (anchor/tag,
    //D8) onto the slot the parent pushed; the slot is not popped (D4).
    m_env->AttachCompleted(m_env->MakeString(m_text));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-double-escaped(n) ----

s_double_escaped::s_double_escaped(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env), m_n(n)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

s_double_escaped::~s_double_escaped() noexcept = default;

void s_double_escaped::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //s-white* before the backslash
        for(;;)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                break;
            }
            if(!charclass::s_white(e.At(0)))
            {
                break;
            }
            e.Commit(1);
        }
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-double-escaped expected an escape at end of line");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) != 0x5C)
        {
            throw Serious("yaml grammar: s-double-escaped expected an escaped line break");
        }
        e.Commit(1);
        m_phase = 2;
    }
    if(m_phase == 2)
    {
        const int brk = BreakLenAt(e, 0);
        if(brk < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-double-escaped expected a line break");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(brk == 0)
        {
            throw Serious("yaml grammar: s-double-escaped expected a line break after the escape");
        }
        e.Commit(static_cast<size_t>(brk));
        m_phase = 3;
    }
    if(m_phase == 3)
    {
        //l-empty(n,FLOW-IN)*
        for(;;)
        {
            const int r = CommitBlankLines(e, m_n);
            if(r == 1)
            {
                continue;
            }
            if(r < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;
        }
        m_phase = 4;
    }
    if(m_phase == 4)
    {
        //s-flow-line-prefix(n): exactly n spaces, then optional inline white
        for(size_t i = 0; i < m_n; ++i)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: s-double-escaped ran out of input in the line prefix");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::s_space(e.At(0)))
            {
                throw Serious("yaml grammar: s-double-escaped continuation line is under-indented");
            }
            e.Commit(1);
        }
        for(;;)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                break;
            }
            if(!charclass::s_white(e.At(0)))
            {
                break;
            }
            e.Commit(1);
        }
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-double-break(n) ----

s_double_break::s_double_break(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), m_env(env), m_n(n), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

s_double_break::~s_double_break() noexcept = default;

void s_double_break::Run()
{
    if(m_phase == 0)
    {
        const int b = PeekDoubleBreak(*m_env, m_n, m_blanks);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            throw Serious("yaml grammar: s-double-break expected a line break");
        }
        m_branch = b;
        if(b == 1)
        {
            m_child = new_ref<s_double_escaped>(GetParser(), m_env, m_n);
        }
        else
        {
            m_child = new_ref<s_flow_folded>(GetParser(), m_env, m_n);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The escaped branch contributes nothing; a single plain break folds to
    //one space, and each additional blank line folds to one line feed.
    if(m_branch == 2)
    {
        if(m_blanks == 0)
        {
            m_text->push_back(' ');
        }
        else
        {
            for(size_t i = 0; i < m_blanks; ++i)
            {
                m_text->push_back('\n');
            }
        }
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-double-next-line(n) ----

s_double_next_line::s_double_next_line(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), m_env(env), m_n(n), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

s_double_next_line::~s_double_next_line() noexcept = default;

void s_double_next_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<s_double_break>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        const int s = StartsDoubleChar(e, 0, false);
        if(s < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(s == 0)
        {
            //the optional group is absent: the break ended the text
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        const int r = TryDoubleChar(e, *m_text, m_state, m_hexNeed, m_hexGot, m_hex, false);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0)
        {
            throw Serious("yaml grammar: s-double-next-line expected a double-quoted character");
        }
        m_child = new_ref<nb_ns_double_in_line>(GetParser(), m_env, m_text);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the in-line run completed
    size_t blanks = 0;
    const int b = PeekDoubleBreak(e, m_n, blanks);
    if(b < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(b == 0)
    {
        //the | s-white* alternative: trailing inline white is preserved
        CommitWhiteRunVerbatim(e, *m_text);
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    //the right-recursive s-double-next-line alternative: same parameters and
    //accumulator, taken by looping instead of pushing another frame
    m_child = new_ref<s_double_break>(GetParser(), m_env, m_n, m_text);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

//---- nb-double-multi-line(n) ----

nb_double_multi_line::nb_double_multi_line(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), m_env(env), m_n(n), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_double_multi_line::~nb_double_multi_line() noexcept = default;

void nb_double_multi_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        if(DoubleRun(e, *m_text, m_state, m_hexNeed, m_hexGot, m_hex, false) < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t blanks = 0;
        const int b = PeekDoubleBreak(e, m_n, blanks);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            //the | s-white* alternative: the text ends on this line
            CommitWhiteRunVerbatim(e, *m_text);
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<s_double_next_line>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- single-quoted scalar chains ----

namespace
{
    //1 = a foldable plain line break starts here, 0 = it does not, -1 = more
    //data is needed. blanks counts the complete blank lines after the first
    //break, which become the line-feed count of the fold text.
    int PeekPlainFold(YamlEnv& e, size_t n, size_t& blanks)
    {
        blanks = 0;
        size_t scan = 0;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(charclass::s_white(e.At(scan)))
            {
                ++scan;
                continue;
            }
            break;
        }
        const int brk = BreakLenAt(e, scan);
        if(brk < 0)
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(brk == 0)
        {
            return 0;
        }
        size_t off = scan + static_cast<size_t>(brk);
        for(;;)
        {
            const int bl = BlankLineAt(e, n, off);
            if(bl < 0)
            {
                return -1;
            }
            if(bl == 0)
            {
                break;
            }
            ++blanks;
            off += static_cast<size_t>(bl);
        }
        return 1;
    }

    //A single plain break folds to one space; each additional blank line
    //folds to one line feed.
    void AppendFoldText(std::string& out, size_t blanks)
    {
        if(blanks == 0)
        {
            out.push_back(' ');
            return;
        }
        for(size_t i = 0; i < blanks; ++i)
        {
            out.push_back('\n');
        }
    }

    //1 = the item at view offset off starts an (nb|ns)-single-char token,
    //0 = it starts none, -1 = more data needed. A lone quote is not a
    //character token: it is either a doubled quote, the closing quote, or
    //EOS. Mirrors the decisions of TrySingleChar without consuming.
    int StartsSingleChar(YamlEnv& e, size_t off, bool allowWhite)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(off);
        if(c == 0x27)   //'\''
        {
            e.Ensure(off + 2);
            if(e.ViewSize() < off + 2)
            {
                return e.AtEnd() ? 0 : -1;
            }
            return e.At(off + 1) == 0x27 ? 1 : 0;
        }
        if(!charclass::nb_json(c))
        {
            return 0;
        }
        if(!allowWhite && charclass::s_white(c))
        {
            return 0;
        }
        return 1;
    }

    //Consumes one nb-single-char at the view front, appending its decoded
    //text. 1 = one character consumed, 0 = the front item starts no
    //nb-single-char (nothing consumed), -1 = more data is needed. The
    //doubled quote is the only escape: it appends one quote character.
    int TrySingleChar(YamlEnv& e, std::string& out, bool allowWhite)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(0);
        if(c == 0x27)   //'\''
        {
            e.Ensure(2);
            if(e.ViewSize() < 2)
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(e.At(1) != 0x27)
            {
                return 0;
            }
            e.Commit(2);
            out.push_back('\'');
            return 1;
        }
        if(!charclass::nb_json(c))
        {
            return 0;
        }
        if(!allowWhite && charclass::s_white(c))
        {
            return 0;
        }
        e.Commit(1);
        YamlEnv::AppendUTF8(out, c);
        return 1;
    }

    //Greedy single-quoted character run for the repetition productions
    //((nb-single-char* and (s-white* ns-single-char)*)). Returns 0 when the
    //run is complete, -1 when more data is needed. Inline white is appended
    //verbatim only when a further character follows on the same line; a
    //white run that ends the run is left for the fold or end-of-text
    //productions.
    int SingleRun(YamlEnv& e, std::string& out, bool allowWhite)
    {
        for(;;)
        {
            const int r = TrySingleChar(e, out, allowWhite);
            if(r == 1)
            {
                continue;
            }
            if(r < 0)
            {
                return -1;
            }
            size_t scan = 0;
            for(;;)
            {
                e.Ensure(scan + 1);
                if(e.ViewSize() < scan + 1)
                {
                    return e.AtEnd() ? 0 : -1;
                }
                if(!charclass::s_white(e.At(scan)))
                {
                    break;
                }
                ++scan;
            }
            if(scan == 0)
            {
                return 0;
            }
            const int s = StartsSingleChar(e, scan, allowWhite);
            if(s < 0)
            {
                return -1;
            }
            if(s == 0)
            {
                return 0;
            }
            for(size_t i = 0; i < scan; ++i)
            {
                YamlEnv::AppendUTF8(out, e.At(i));
            }
            e.Commit(scan);
        }
    }
}//anonymous namespace

//---- nb-single-char ----

nb_single_char::nb_single_char(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_single_char::~nb_single_char() noexcept = default;

void nb_single_char::Run()
{
    const int r = TrySingleChar(*m_env, *m_text, true);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: nb-single-char expected a single-quoted character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-single-char ----

ns_single_char::ns_single_char(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_single_char::~ns_single_char() noexcept = default;

void ns_single_char::Run()
{
    const int r = TrySingleChar(*m_env, *m_text, false);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: ns-single-char expected a non-space single-quoted character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- nb-single-one-line ----

nb_single_one_line::nb_single_one_line(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_single_one_line::~nb_single_one_line() noexcept = default;

void nb_single_one_line::Run()
{
    if(SingleRun(*m_env, *m_text, true) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- nb-ns-single-in-line ----

nb_ns_single_in_line::nb_ns_single_in_line(Parser* parser, YamlEnv* env, std::string* text) :
    ParserState(parser), m_env(env), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_ns_single_in_line::~nb_ns_single_in_line() noexcept = default;

void nb_ns_single_in_line::Run()
{
    if(SingleRun(*m_env, *m_text, false) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- nb-single-text(n,c) ----

nb_single_text::nb_single_text(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_single_text::~nb_single_text() noexcept = default;

void nb_single_text::Run()
{
    if(m_phase == 0)
    {
        if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<nb_single_one_line>(GetParser(), m_env, m_text);
        }
        else
        {
            m_child = new_ref<nb_single_multi_line>(GetParser(), m_env, m_n, m_text);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-single-quoted(n,c) ----

c_single_quoted::c_single_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

c_single_quoted::~c_single_quoted() noexcept = default;

void c_single_quoted::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: c-single-quoted ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(e.At(0) != 0x27)
        {
            throw Serious("yaml grammar: c-single-quoted expected an opening single quote");
        }
        e.Commit(1);
        m_text.clear();
        if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<nb_single_one_line>(GetParser(), m_env, &m_text);
        }
        else
        {
            m_child = new_ref<nb_single_multi_line>(GetParser(), m_env, m_n, &m_text);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: unclosed single-quoted scalar at end of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x27)
    {
        throw Serious("yaml grammar: c-single-quoted expected a closing single quote");
    }
    e.Commit(1);
    //String node, applied through the env's pending property (anchor/tag,
    //D8) onto the slot the parent pushed; the slot is not popped (D4).
    m_env->AttachCompleted(m_env->MakeString(m_text));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-single-next-line(n) ----

s_single_next_line::s_single_next_line(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), m_env(env), m_n(n), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

s_single_next_line::~s_single_next_line() noexcept = default;

void s_single_next_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        const int b = PeekPlainFold(e, m_n, m_blanks);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            throw Serious("yaml grammar: s-single-next-line expected a line break");
        }
        m_child = new_ref<s_flow_folded>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The s-flow-folded production consumed the break and line prefix; the
    //fold text is contributed here.
    AppendFoldText(*m_text, m_blanks);
    m_blanks = 0;
    if(m_phase == 1)
    {
        const int s = StartsSingleChar(e, 0, false);
        if(s < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(s == 0)
        {
            //the optional group is absent: the break ended the text
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        const int r = TrySingleChar(e, *m_text, false);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0)
        {
            throw Serious("yaml grammar: s-single-next-line expected a single-quoted character");
        }
        m_child = new_ref<nb_ns_single_in_line>(GetParser(), m_env, m_text);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the in-line run completed
    size_t blanks = 0;
    const int b = PeekPlainFold(e, m_n, blanks);
    if(b < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(b == 0)
    {
        //the | s-white* alternative: trailing inline white is preserved
        CommitWhiteRunVerbatim(e, *m_text);
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    //the right-recursive s-single-next-line alternative: same parameters and
    //accumulator, taken by looping instead of pushing another frame
    m_blanks = blanks;
    m_child = new_ref<s_flow_folded>(GetParser(), m_env, m_n);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

//---- nb-single-multi-line(n) ----

nb_single_multi_line::nb_single_multi_line(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
    ParserState(parser), m_env(env), m_n(n), m_text(text)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_single_multi_line::~nb_single_multi_line() noexcept = default;

void nb_single_multi_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        if(SingleRun(e, *m_text, false) < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        size_t blanks = 0;
        const int b = PeekPlainFold(e, m_n, blanks);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            //the | s-white* alternative: the text ends on this line
            CommitWhiteRunVerbatim(e, *m_text);
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<s_single_next_line>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- e-scalar ----

e_scalar::e_scalar(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

e_scalar::~e_scalar() noexcept = default;

void e_scalar::Run()
{
    m_env->AttachCompleted(m_env->MakeNull());
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- e-node ----

e_node::e_node(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

e_node::~e_node() noexcept = default;

void e_node::Run()
{
    if(m_phase == 0)
    {
        m_child = new_ref<e_scalar>(GetParser(), m_env);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- plain scalar chains ----

namespace
{
    //1 = the item at view offset off is an ns-plain-safe code point for ctx
    //(ns-char, and not a flow indicator in the FLOW-IN / FLOW-KEY contexts);
    //0 = it is not; -1 = more data needed. Peek-only.
    int PlainSafeAt(YamlEnv& e, size_t off, EContext ctx)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(off);
        if(!charclass::ns_char(c))
        {
            return 0;
        }
        if((ctx == EContext::FLOW_IN || ctx == EContext::FLOW_KEY) && charclass::c_flow_indicator(c))
        {
            return 0;
        }
        return 1;
    }

    //1 = the code point at view offset off starts an ns-plain-char for ctx
    //given the lookbehind prevNs (the immediately preceding committed code
    //point was an ns-char); 0 = it starts none; -1 = more data needed.
    //Mirrors TryPlainChar without consuming.
    int StartsPlainChar(YamlEnv& e, size_t off, EContext ctx, bool prevNs)
    {
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        const uint32_t c = e.At(off);
        if(charclass::c_comment(c))
        {
            return prevNs ? 1 : 0;   //'#' only folds after an ns-char
        }
        if(charclass::c_mapping_value(c))   //':'
        {
            return PlainSafeAt(e, off + 1, ctx);
        }
        return PlainSafeAt(e, off, ctx);    //':' and '#' handled above
    }

    //Consumes one ns-plain-char at the view front, appending its code point
    //and updating prevNs to whether the consumed code point is an ns-char.
    //1 = consumed, 0 = none (nothing consumed), -1 = more data needed.
    int TryPlainChar(YamlEnv& e, std::string& out, EContext ctx, bool& prevNs)
    {
        const int s = StartsPlainChar(e, 0, ctx, prevNs);
        if(s != 1)
        {
            return s;
        }
        const uint32_t c = e.At(0);
        e.Commit(1);
        YamlEnv::AppendUTF8(out, c);
        prevNs = charclass::ns_char(c);
        return 1;
    }

    //Greedy in-line plain run ((s-white* ns-plain-char)*). Returns 0 when the
    //run is complete, -1 when more data is needed. An inline s-white run is
    //appended verbatim only when another ns-plain-char follows on the same
    //line; the lookbehind for that following char is then false (a space
    //precedes it), so a ' #' run that ends the line is left for the parent's
    //separator. A white run that ends the run is never consumed.
    int PlainInLineRun(YamlEnv& e, std::string& out, EContext ctx, bool& prevNs)
    {
        for(;;)
        {
            const int r = TryPlainChar(e, out, ctx, prevNs);
            if(r == 1)
            {
                continue;
            }
            if(r < 0)
            {
                return -1;
            }
            size_t scan = 0;
            for(;;)
            {
                e.Ensure(scan + 1);
                if(e.ViewSize() < scan + 1)
                {
                    return e.AtEnd() ? 0 : -1;
                }
                if(!charclass::s_white(e.At(scan)))
                {
                    break;
                }
                ++scan;
            }
            if(scan == 0)
            {
                return 0;
            }
            const int s = StartsPlainChar(e, scan, ctx, false);
            if(s < 0)
            {
                return -1;
            }
            if(s == 0)
            {
                return 0;   //white that ends the run: leave it for the parent
            }
            for(size_t i = 0; i < scan; ++i)
            {
                YamlEnv::AppendUTF8(out, e.At(i));
            }
            e.Commit(scan);
            prevNs = false;   //the last committed code point is now a space
        }
    }

    //1 = a provable plain continuation line follows (a fold then an
    //ns-plain-char after the n-space flow line prefix), 0 = the scalar ends
    //here, -1 = more data needed to decide. The fold and prefix are NOT
    //committed; this only tells the multi-line production whether to take a
    //s-ns-plain-next-line frame.
    int PlainContinuesNextLine(YamlEnv& e, size_t n, EContext ctx)
    {
        size_t scan = 0;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(charclass::s_white(e.At(scan)))
            {
                ++scan;
                continue;
            }
            break;
        }
        const int brk = BreakLenAt(e, scan);
        if(brk < 0)
        {
            return e.AtEnd() ? 0 : -1;
        }
        if(brk == 0)
        {
            return 0;
        }
        size_t off = scan + static_cast<size_t>(brk);
        for(;;)
        {
            const int bl = BlankLineAt(e, n, off);
            if(bl < 0)
            {
                return -1;
            }
            if(bl == 0)
            {
                break;
            }
            off += static_cast<size_t>(bl);
        }
        //c-forbidden: a line whose first three code points are a document
        //marker followed by s-white, b-char or EOS cannot be plain content
        //(section 9); the plain scalar ends before it. A short line at EOS
        //is not a complete marker and falls through.
        e.Ensure(off + 3);
        if(e.ViewSize() > off + 2)
        {
            const bool marker =
                (e.At(off) == 0x2D /*'-'*/ && e.At(off + 1) == 0x2D && e.At(off + 2) == 0x2D) ||
                (e.At(off) == 0x2E /*'.'*/ && e.At(off + 1) == 0x2E && e.At(off + 2) == 0x2E);
            if(marker)
            {
                e.Ensure(off + 4);
                if(e.ViewSize() < off + 4)
                {
                    return e.AtEnd() ? 0 : -1;   //marker then EOS: forbidden
                }
                const uint32_t nx = e.At(off + 3);
                if(charclass::s_white(nx) || charclass::b_line_feed(nx) || charclass::b_carriage_return(nx))
                {
                    return 0;
                }
            }
        }
        else if(!e.AtEnd())
        {
            return -1;
        }
        size_t sp = 0;
        for(; sp < n; ++sp)
        {
            e.Ensure(off + sp + 1);
            if(e.ViewSize() < off + sp + 1)
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(!charclass::s_space(e.At(off + sp)))
            {
                break;
            }
        }
        if(sp < n)
        {
            return 0;   //prefix shorter than n: not part of this scalar
        }
        off += sp;
        for(;;)
        {
            e.Ensure(off + 1);
            if(e.ViewSize() < off + 1)
            {
                return e.AtEnd() ? 0 : -1;
            }
            if(charclass::s_white(e.At(off)))
            {
                ++off;
                continue;
            }
            break;
        }
        return StartsPlainChar(e, off, ctx, false);
    }
}//anonymous namespace

//---- ns-plain-first ----

ns_plain_first::ns_plain_first(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), m_env(env), m_ctx(ctx), m_text(text), m_prevNs(prevNs)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain_first::~ns_plain_first() noexcept = default;

void ns_plain_first::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-plain-first ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t c = e.At(0);
    if(charclass::ns_char(c) && !charclass::c_indicator(c))
    {
        e.Commit(1);
        YamlEnv::AppendUTF8(*m_text, c);
        *m_prevNs = true;
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    if(charclass::c_mapping_key(c) || charclass::c_mapping_value(c) || charclass::c_sequence_entry(c))
    {
        const int s = PlainSafeAt(e, 1, m_ctx);
        if(s < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(s == 1)
        {
            e.Commit(1);
            YamlEnv::AppendUTF8(*m_text, c);
            *m_prevNs = false;   //an indicator start is not an ns-char
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
    }
    throw Serious("yaml grammar: ns-plain-first expected a plain scalar start");
}

//---- ns-plain-safe-out ----

ns_plain_safe_out::ns_plain_safe_out(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain_safe_out::~ns_plain_safe_out() noexcept = default;

void ns_plain_safe_out::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-plain-safe-out ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(!charclass::ns_char(e.At(0)))
    {
        throw Serious("yaml grammar: ns-plain-safe-out expected an ns-char");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();   //lookahead guard: never commits
}

//---- ns-plain-safe-in ----

ns_plain_safe_in::ns_plain_safe_in(Parser* parser, YamlEnv* env) :
    ParserState(parser), m_env(env)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain_safe_in::~ns_plain_safe_in() noexcept = default;

void ns_plain_safe_in::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: ns-plain-safe-in ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t c = e.At(0);
    if(!charclass::ns_char(c) || charclass::c_flow_indicator(c))
    {
        throw Serious("yaml grammar: ns-plain-safe-in expected a non-flow-indicator ns-char");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();   //lookahead guard: never commits
}

//---- ns-plain-safe ----

ns_plain_safe::ns_plain_safe(Parser* parser, YamlEnv* env, EContext ctx) :
    ParserState(parser), m_env(env), m_ctx(ctx)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain_safe::~ns_plain_safe() noexcept = default;

void ns_plain_safe::Run()
{
    if(m_phase == 0)
    {
        if(m_ctx == EContext::FLOW_IN || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<ns_plain_safe_in>(GetParser(), m_env);
        }
        else
        {
            m_child = new_ref<ns_plain_safe_out>(GetParser(), m_env);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-plain-char ----

ns_plain_char::ns_plain_char(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), m_env(env), m_ctx(ctx), m_text(text), m_prevNs(prevNs)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain_char::~ns_plain_char() noexcept = default;

void ns_plain_char::Run()
{
    const int r = TryPlainChar(*m_env, *m_text, m_ctx, *m_prevNs);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: ns-plain-char expected a plain character");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- nb-ns-plain-in-line ----

nb_ns_plain_in_line::nb_ns_plain_in_line(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), m_env(env), m_ctx(ctx), m_text(text), m_prevNs(prevNs)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

nb_ns_plain_in_line::~nb_ns_plain_in_line() noexcept = default;

void nb_ns_plain_in_line::Run()
{
    if(PlainInLineRun(*m_env, *m_text, m_ctx, *m_prevNs) < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-plain-one-line ----

ns_plain_one_line::ns_plain_one_line(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), m_env(env), m_ctx(ctx), m_text(text), m_prevNs(prevNs)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain_one_line::~ns_plain_one_line() noexcept = default;

void ns_plain_one_line::Run()
{
    if(m_phase == 0)
    {
        m_child = new_ref<ns_plain_first>(GetParser(), m_env, m_ctx, m_text, m_prevNs);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_child = new_ref<nb_ns_plain_in_line>(GetParser(), m_env, m_ctx, m_text, m_prevNs);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-ns-plain-next-line ----

s_ns_plain_next_line::s_ns_plain_next_line(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_text(text), m_prevNs(prevNs)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

s_ns_plain_next_line::~s_ns_plain_next_line() noexcept = default;

void s_ns_plain_next_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        const int b = PeekPlainFold(e, m_n, m_blanks);
        if(b < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(b == 0)
        {
            throw Serious("yaml grammar: s-ns-plain-next-line expected a line break");
        }
        m_child = new_ref<s_flow_folded>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The s-flow-folded production consumed the break and the line prefix;
    //the fold text is contributed here. The break is not an ns-char, so the
    //continuation character cannot fold a leading '#'.
    AppendFoldText(*m_text, m_blanks);
    m_blanks = 0;
    *m_prevNs = false;
    if(m_phase == 1)
    {
        const int r = TryPlainChar(e, *m_text, m_ctx, *m_prevNs);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0)
        {
            throw Serious("yaml grammar: s-ns-plain-next-line expected a plain continuation character");
        }
        m_child = new_ref<nb_ns_plain_in_line>(GetParser(), m_env, m_ctx, m_text, m_prevNs);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //phase 2: the continuation line's in-line run completed
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- ns-plain-multi-line ----

ns_plain_multi_line::ns_plain_multi_line(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text, bool* prevNs) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx), m_text(text), m_prevNs(prevNs)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain_multi_line::~ns_plain_multi_line() noexcept = default;

void ns_plain_multi_line::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<ns_plain_one_line>(GetParser(), m_env, m_ctx, m_text, m_prevNs);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //the first line (or a prior continuation line) is complete: take another
    //s-ns-plain-next-line frame only while a fold is provably followed by a
    //continuation character; otherwise the fold belongs to the parent.
    const int c = PlainContinuesNextLine(e, m_n, m_ctx);
    if(c < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(c == 0)
    {
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    m_child = new_ref<s_ns_plain_next_line>(GetParser(), m_env, m_n, m_ctx, m_text, m_prevNs);
    m_phase = 1;   //stay: re-loop after each continuation line
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

//---- ns-plain ----

ns_plain::ns_plain(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
    ParserState(parser), m_env(env), m_n(n), m_ctx(ctx)
{
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

ns_plain::~ns_plain() noexcept = default;

void ns_plain::Run()
{
    if(m_phase == 0)
    {
        m_prevNs = false;
        m_text.clear();
        if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
        {
            m_child = new_ref<ns_plain_one_line>(GetParser(), m_env, m_ctx, &m_text, &m_prevNs);
        }
        else
        {
            m_child = new_ref<ns_plain_multi_line>(GetParser(), m_env, m_n, m_ctx, &m_text, &m_prevNs);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //The body is complete: resolve the text as a core-schema scalar
    //(null/true/false/int/float, else string) and attach it through the
    //slot the parent pushed, applying the env's pending anchor/tag (D8);
    //the slot is not popped (D4).
    m_env->AttachCompleted(m_env->ResolveScalar(m_text, m_env->m_tag));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
