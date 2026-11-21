// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "foundational.h"
#include "../charclass.h"

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //b-break as one unit: CRLF counts as a single break. 2 for CRLF, 1 for a
    //lone CR or LF, 0 when the view front is not a break, -1 when more data
    //is needed to decide (check AtEnd() to tell EOS from a starved ring).
    int BreakLen(YamlEnv& e)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            return -1;
        }
        const uint32_t c = e.At(0);
        if(c == 0x0A)
        {
            return 1;
        }
        if(c == 0x0D)
        {
            e.Ensure(2);
            if(e.ViewSize() < 2)
            {
                return e.AtEnd() ? 1 : -1;
            }
            return e.At(1) == 0x0A ? 2 : 1;
        }
        return 0;
    }

    //Greedy committed s-white run; stops at the first non-white item.
    void ConsumeWhiteRun(YamlEnv& e)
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
            e.Commit(1);
        }
    }
}//anonymous namespace

//---- s-indent(n) ----

s_indent::s_indent(Parser* parser, YamlEnv* env, size_t n) :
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

s_indent::~s_indent() noexcept = default;

void s_indent::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_done >= m_n)
        {
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-indent ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::s_space(e.At(0)))
        {
            throw Serious("yaml grammar: s-indent expected a space");
        }
        e.Commit(1);
        ++m_done;
    }
}

//---- s-indent-less-than(n) ----

s_indent_less_than::s_indent_less_than(Parser* parser, YamlEnv* env, size_t n) :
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

s_indent_less_than::~s_indent_less_than() noexcept = default;

void s_indent_less_than::Run()
{
    YamlEnv& e = *m_env;
    if(e.Column() < m_n)
    {
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    throw Serious("yaml grammar: s-indent-less-than condition failed");
}

//---- s-indent-less-or-equal(n) ----

s_indent_less_or_equal::s_indent_less_or_equal(Parser* parser, YamlEnv* env, size_t n) :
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

s_indent_less_or_equal::~s_indent_less_or_equal() noexcept = default;

void s_indent_less_or_equal::Run()
{
    YamlEnv& e = *m_env;
    if(e.Column() <= m_n)
    {
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    throw Serious("yaml grammar: s-indent-less-or-equal condition failed");
}

//---- s-line-prefix(n,c) ----

s_line_prefix::s_line_prefix(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

s_line_prefix::~s_line_prefix() noexcept = default;

void s_line_prefix::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_done >= m_n)
        {
            if(m_ctx == EContext::FLOW_OUT || m_ctx == EContext::FLOW_IN)
            {
                ConsumeWhiteRun(e);
            }
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-line-prefix ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::s_space(e.At(0)))
        {
            throw Serious("yaml grammar: s-line-prefix expected a space");
        }
        e.Commit(1);
        ++m_done;
    }
}

//---- s-block-line-prefix(n) ----

s_block_line_prefix::s_block_line_prefix(Parser* parser, YamlEnv* env, size_t n) :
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

s_block_line_prefix::~s_block_line_prefix() noexcept = default;

void s_block_line_prefix::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_done >= m_n)
        {
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-block-line-prefix ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::s_space(e.At(0)))
        {
            throw Serious("yaml grammar: s-block-line-prefix expected a space");
        }
        e.Commit(1);
        ++m_done;
    }
}

//---- s-flow-line-prefix(n) ----

s_flow_line_prefix::s_flow_line_prefix(Parser* parser, YamlEnv* env, size_t n) :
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

s_flow_line_prefix::~s_flow_line_prefix() noexcept = default;

void s_flow_line_prefix::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        if(m_done >= m_n)
        {
            ConsumeWhiteRun(e);
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-flow-line-prefix ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::s_space(e.At(0)))
        {
            throw Serious("yaml grammar: s-flow-line-prefix expected a space");
        }
        e.Commit(1);
        ++m_done;
    }
}

//---- b-as-space ----

b_as_space::b_as_space(Parser* parser, YamlEnv* env) :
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

b_as_space::~b_as_space() noexcept = default;

void b_as_space::Run()
{
    YamlEnv& e = *m_env;
    const int len = BreakLen(e);
    if(len < 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: b-as-space ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: b-as-space expected a line break");
    }
    e.Commit(static_cast<size_t>(len));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-empty(n,c) ----

l_empty::l_empty(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

l_empty::~l_empty() noexcept = default;

void l_empty::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        for(;;)
        {
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: l-empty ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(charclass::s_space(e.At(0)))
            {
                e.Commit(1);
                ++m_spaces;
                continue;
            }
            m_phase = 1;
            break;
        }
    }
    if(m_phase == 1)
    {
        const bool flow = m_ctx == EContext::FLOW_OUT || m_ctx == EContext::FLOW_IN;
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-empty ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(charclass::s_tab(e.At(0)))
        {
            //Only the s-line-prefix branch reaches a blank line through white:
            //s-indent(n) then s-separate-in-line, so n spaces must precede.
            if(!flow || m_spaces < m_n)
            {
                throw Serious("yaml grammar: l-empty tab outside line prefix");
            }
            e.Commit(1);
            ConsumeWhiteRun(e);
            m_phase = 2;
        }
        else if(m_spaces > m_n && !flow)
        {
            throw Serious("yaml grammar: l-empty over-indented blank line");
        }
        else
        {
            m_phase = 2;
        }
    }
    if(m_phase == 2)
    {
        const int len = BreakLen(e);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-empty ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: l-empty expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

//---- b-l-trimmed(n,c) ----

namespace
{
    //Peeks forward over whole l-empty lines (space run, flow-context white,
    //one break) and commits each complete one, greedily. Stops without
    //committing at the first incomplete or non-blank line. 1 = a blank line
    //was committed, 0 = stopped (peek discarded), -1 = more data needed.
    int ConsumeBlankLines(YamlEnv& e, size_t n, EContext ctx, size_t& blanks)
    {
        size_t scan = 0;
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
            if(charclass::s_tab(c))
            {
                if((ctx == EContext::FLOW_OUT || ctx == EContext::FLOW_IN) && scan >= n)
                {
                    ++scan;
                    continue;
                }
                return 0;
            }
            int brk = 0;
            if(charclass::b_line_feed(c))
            {
                brk = 1;
            }
            else if(charclass::b_carriage_return(c))
            {
                e.Ensure(scan + 2);
                if(e.ViewSize() < scan + 2)
                {
                    if(!e.AtEnd())
                    {
                        return -1;
                    }
                    brk = 1;
                }
                else
                {
                    brk = e.At(scan + 1) == 0x0A ? 2 : 1;
                }
            }
            else
            {
                return 0;
            }
            e.Commit(scan + static_cast<size_t>(brk));
            ++blanks;
            return 1;
        }
    }
}//anonymous namespace

b_l_trimmed::b_l_trimmed(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

b_l_trimmed::~b_l_trimmed() noexcept = default;

void b_l_trimmed::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        const int len = BreakLen(e);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: b-l-trimmed ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: b-l-trimmed expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        for(;;)
        {
            const int r = ConsumeBlankLines(e, m_n, m_ctx, m_blanks);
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
        if(m_blanks == 0)
        {
            throw Serious("yaml grammar: b-l-trimmed requires a blank line");
        }
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

//---- b-l-folded(n,c) ----

b_l_folded::b_l_folded(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

b_l_folded::~b_l_folded() noexcept = default;

void b_l_folded::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        const int len = BreakLen(e);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: b-l-folded ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: b-l-folded expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_phase = 1;
    }
    if(m_phase == 1)
    {
        //The trimmed branch extends greedily while complete blank lines
        //follow; stopping with none consumed past the break is b-as-space.
        for(;;)
        {
            const int r = ConsumeBlankLines(e, m_n, m_ctx, m_blanks);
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
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
    }
}

//---- s-flow-folded(n) ----

s_flow_folded::s_flow_folded(Parser* parser, YamlEnv* env, size_t n) :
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

s_flow_folded::~s_flow_folded() noexcept = default;

void s_flow_folded::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //s-separate-in-line? is consumed only when it ends at a break; the
        //b-l-folded that follows demands a break at the end of the run.
        size_t scan = 0;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: s-flow-folded ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            const uint32_t c = e.At(scan);
            if(charclass::s_white(c))
            {
                ++scan;
                continue;
            }
            int brk = 0;
            if(charclass::b_line_feed(c))
            {
                brk = 1;
            }
            else if(charclass::b_carriage_return(c))
            {
                e.Ensure(scan + 2);
                if(e.ViewSize() < scan + 2)
                {
                    if(!e.AtEnd())
                    {
                        m_result.code = Result::MORE_DATA;
                        return;
                    }
                    brk = 1;
                }
                else
                {
                    brk = e.At(scan + 1) == 0x0A ? 2 : 1;
                }
            }
            else
            {
                throw Serious("yaml grammar: s-flow-folded expected a line break");
            }
            e.Commit(scan + static_cast<size_t>(brk));
            m_phase = 1;
            break;
        }
    }
    if(m_phase == 1)
    {
        for(;;)
        {
            const int r = ConsumeBlankLines(e, m_n, EContext::FLOW_IN, m_blanks);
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
        m_phase = 2;
    }
    if(m_phase == 2)
    {
        //s-flow-line-prefix(n): exactly n spaces then optional inline white.
        for(;;)
        {
            if(m_done >= m_n)
            {
                ConsumeWhiteRun(e);
                m_result.code = Result::SUCCESS;
                Workflow()->PopStep();
                return;
            }
            e.Ensure(1);
            if(e.ViewSize() == 0)
            {
                if(e.AtEnd())
                {
                    throw Serious("yaml grammar: s-flow-folded ran out of input");
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(!charclass::s_space(e.At(0)))
            {
                throw Serious("yaml grammar: s-flow-folded expected a space");
            }
            e.Commit(1);
            ++m_done;
        }
    }
}

//---- separator and comment machinery helpers ----

namespace
{
    //Greedy s-white run length peeked at the current position. SIZE_MAX =
    //starved ring (more data); EOS terminates the run.
    size_t WsRunLen(YamlEnv& e)
    {
        size_t k = 0;
        for(;;)
        {
            e.Ensure(k + 1);
            if(e.ViewSize() < k + 1)
            {
                return e.AtEnd() ? k : SIZE_MAX;
            }
            if(!charclass::s_white(e.At(k)))
            {
                return k;
            }
            ++k;
        }
    }

    //b-break length starting at view offset off. -1 more data, 0 not a
    //break, 1 or 2 for a break (CRLF as one).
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

    //Matches one (s-separate-in-line? c-nb-comment-text?) b-comment unit at
    //the current position without committing. 1 = matched (total peeked
    //length in len, inline white length in ws), 0 = no match, -1 = more data.
    int CommentLineUnit(YamlEnv& e, size_t& len, size_t& ws)
    {
        ws = 0;
        for(;;)
        {
            e.Ensure(ws + 1);
            if(e.ViewSize() < ws + 1)
            {
                if(!e.AtEnd())
                {
                    return -1;
                }
                break;
            }
            if(!charclass::s_white(e.At(ws)))
            {
                break;
            }
            ++ws;
        }
        size_t off = ws;
        e.Ensure(off + 1);
        if(e.ViewSize() < off + 1)
        {
            if(!e.AtEnd())
            {
                return -1;
            }
            len = off;      //end-of-input: b-comment empty match
            return 1;
        }
        if(e.At(off) == 0x23)
        {
            size_t k = off + 1;
            for(;;)
            {
                e.Ensure(k + 1);
                if(e.ViewSize() < k + 1)
                {
                    if(!e.AtEnd())
                    {
                        return -1;
                    }
                    break;
                }
                if(!charclass::nb_char(e.At(k)))
                {
                    break;
                }
                ++k;
            }
            off = k;
            e.Ensure(off + 1);
            if(e.ViewSize() < off + 1)
            {
                if(!e.AtEnd())
                {
                    return -1;
                }
                len = off;
                return 1;
            }
        }
        const int brk = BreakLenAt(e, off);
        if(brk < 0)
        {
            return -1;
        }
        if(brk == 0)
        {
            return 0;
        }
        len = off + static_cast<size_t>(brk);
        return 1;
    }

    //s-separate-lines(n) phase machine. 0 = more data needed, 1 = matched.
    //phase/done carry the machine across resume calls.
    int SeparateLinesPhase(YamlEnv& e, int& phase, size_t& done, size_t n)
    {
        for(;;)
        {
            if(phase == 0)
            {
                size_t len = 0, ws = 0;
                const int r = CommentLineUnit(e, len, ws);
                if(r < 0)
                {
                    return 0;
                }
                if(r == 1)
                {
                    e.Commit(len);      //s-b-comment first unit
                    phase = 1;
                    continue;
                }
                //no comment or blank line here: choose by position
                if(ws >= 1)
                {
                    e.Commit(ws);       //s-separate-in-line branch
                    return 1;
                }
                if(e.Column() == 0)
                {
                    phase = 2;          //start-of-line, then line prefix
                    continue;
                }
                throw Serious("yaml grammar: s-separate-lines matched neither branch");
            }
            if(phase == 1)
            {
                //l-comment* greedy continuation, stopping before content
                for(;;)
                {
                    size_t len = 0, ws = 0;
                    const int r = CommentLineUnit(e, len, ws);
                    if(r < 0)
                    {
                        return 0;
                    }
                    if(r == 0 || len == 0)
                    {
                        break;
                    }
                    e.Commit(len);
                }
                phase = 2;
            }
            if(phase == 2)
            {
                //s-flow-line-prefix(n): exactly n spaces then optional white
                for(;;)
                {
                    if(done >= n)
                    {
                        ConsumeWhiteRun(e);
                        return 1;
                    }
                    e.Ensure(1);
                    if(e.ViewSize() == 0)
                    {
                        if(e.AtEnd())
                        {
                            throw Serious("yaml grammar: s-separate-lines ran out of input");
                        }
                        return 0;
                    }
                    if(!charclass::s_space(e.At(0)))
                    {
                        throw Serious("yaml grammar: s-separate-lines expected a space");
                    }
                    e.Commit(1);
                    ++done;
                }
            }
        }
    }
}//anonymous namespace

//---- s-separate-in-line ----

s_separate_in_line::s_separate_in_line(Parser* parser, YamlEnv* env) :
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

s_separate_in_line::~s_separate_in_line() noexcept = default;

void s_separate_in_line::Run()
{
    YamlEnv& e = *m_env;
    const size_t k = WsRunLen(e);
    if(k == SIZE_MAX)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(k == 0 && e.Column() != 0)
    {
        throw Serious("yaml grammar: s-separate-in-line expected inline white");
    }
    e.Commit(k);    //k == 0 at line start is the <start-of-line> alternative
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-nb-comment-text ----

c_nb_comment_text::c_nb_comment_text(Parser* parser, YamlEnv* env) :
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

c_nb_comment_text::~c_nb_comment_text() noexcept = default;

void c_nb_comment_text::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-nb-comment-text ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(e.At(0) != 0x23)
    {
        throw Serious("yaml grammar: c-nb-comment-text expected '#'");
    }
    size_t k = 1;
    for(;;)
    {
        e.Ensure(k + 1);
        if(e.ViewSize() < k + 1)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;
        }
        if(!charclass::nb_char(e.At(k)))
        {
            break;
        }
        ++k;
    }
    e.Commit(k);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- b-comment ----

b_comment::b_comment(Parser* parser, YamlEnv* env) :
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

b_comment::~b_comment() noexcept = default;

void b_comment::Run()
{
    YamlEnv& e = *m_env;
    const int brk = BreakLen(e);
    if(brk < 0)
    {
        if(e.AtEnd())
        {
            //<end-of-input> alternative: zero-width match
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(brk == 0)
    {
        throw Serious("yaml grammar: b-comment expected a line break");
    }
    e.Commit(static_cast<size_t>(brk));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-b-comment ----

s_b_comment::s_b_comment(Parser* parser, YamlEnv* env) :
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

s_b_comment::~s_b_comment() noexcept = default;

void s_b_comment::Run()
{
    YamlEnv& e = *m_env;
    size_t len = 0, ws = 0;
    const int r = CommentLineUnit(e, len, ws);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: s-b-comment expected a comment or blank line");
    }
    e.Commit(len);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-comment ----

l_comment::l_comment(Parser* parser, YamlEnv* env) :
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

l_comment::~l_comment() noexcept = default;

void l_comment::Run()
{
    YamlEnv& e = *m_env;
    size_t len = 0, ws = 0;
    const int r = CommentLineUnit(e, len, ws);
    if(r < 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(r == 0)
    {
        throw Serious("yaml grammar: l-comment expected a comment or blank line");
    }
    if(ws == 0 && e.Column() != 0)
    {
        //s-separate-in-line demanded: neither s-white+ nor start-of-line
        throw Serious("yaml grammar: l-comment expected inline white at line start");
    }
    e.Commit(len);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-l-comments ----

s_l_comments::s_l_comments(Parser* parser, YamlEnv* env) :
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

s_l_comments::~s_l_comments() noexcept = default;

void s_l_comments::Run()
{
    YamlEnv& e = *m_env;
    for(;;)
    {
        size_t len = 0, ws = 0;
        const int r = CommentLineUnit(e, len, ws);
        if(r < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(r == 0 || len == 0)
        {
            break;      //first content line, or EOS, ends the greedy run
        }
        e.Commit(len);
        ++m_phase;      //count of units committed
    }
    if(m_phase == 0 && e.Column() != 0)
    {
        //no unit matched and not at line start: the <start-of-line> first
        //alternative fails too, so the production has no match here.
        throw Serious("yaml grammar: s-l-comments matched neither branch");
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-separate(n,c) ----

s_separate::s_separate(Parser* parser, YamlEnv* env, size_t n, EContext ctx) :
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

s_separate::~s_separate() noexcept = default;

void s_separate::Run()
{
    YamlEnv& e = *m_env;
    if(m_ctx == EContext::BLOCK_KEY || m_ctx == EContext::FLOW_KEY)
    {
        //s-separate(n,BLOCK-KEY|FLOW-KEY) ::= s-separate-in-line
        const size_t k = WsRunLen(e);
        if(k == SIZE_MAX)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(k == 0 && e.Column() != 0)
        {
            throw Serious("yaml grammar: s-separate key context expected inline white");
        }
        e.Commit(k);
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    const int r = SeparateLinesPhase(e, m_phase, m_done, m_n);
    if(r == 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-separate-lines(n) ----

s_separate_lines::s_separate_lines(Parser* parser, YamlEnv* env, size_t n) :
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

s_separate_lines::~s_separate_lines() noexcept = default;

void s_separate_lines::Run()
{
    YamlEnv& e = *m_env;
    const int r = SeparateLinesPhase(e, m_phase, m_done, m_n);
    if(r == 0)
    {
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}}//qor::protocols::yaml
