// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#include "src/configuration/configuration.h"

#include "src/qor/flyers/error/error.h"

#include "block_scalars.h"
#include "../charclass.h"

//Block scalar header and chomping chain (grammar section 8, yaml_grammar.md
//lines 1165-1227), part 1. The header parses at most one indentation digit
//and at most one chomp indicator in either order; everything else on the
//line is rejected by s-b-comment (strict, D7). The literal and folded
//content productions are appended as part 2.

namespace qor { namespace protocols { namespace yaml {

namespace
{
    //b-break as one unit at view offset off: 2 for CRLF, 1 for a lone CR or
    //LF, 0 when the item at off is not a break, -1 when more data is needed
    //to decide (check AtEnd() to tell EOS from a starved ring).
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

    //Provable blank line of the l-strip-empty / l-keep-empty star shape at
    //the view front: a run of at most n spaces (spaces only: a tab is not
    //an s-indent space and ends the line prefix) then exactly one break.
    //Returns the total length, 0 when the line matches none (wrong indent,
    //a tab, a content character, or EOS without a break), -1 when more data
    //is needed to decide.
    int EmptyBlockLineAt(YamlEnv& e, size_t n)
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
            break;
        }
        if(scan > n)
        {
            return 0;
        }
        const int brk = BreakLenAt(e, scan);
        if(brk < 0)
        {
            return e.AtEnd() ? 0 : -1;
        }
        return brk == 0 ? 0 : static_cast<int>(scan + static_cast<size_t>(brk));
    }

    //1 when the line at the view front starts a trailing comment of the
    //l-trail-comments shape: a run of strictly fewer than n spaces then
    //'#'. 0 when it does not, -1 when more data is needed.
    int TrailCommentStartAt(YamlEnv& e, size_t n)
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
            return (c == 0x23 && scan < n) ? 1 : 0;
        }
    }

    //1 when the line at the view front is a complete l-comment line (blank
    //or comment: an s-white run, then a break, '#', or EOS). 0 when the
    //line carries content, -1 when more data is needed.
    int CommentLineAt(YamlEnv& e)
    {
        size_t scan = 0;
        for(;;)
        {
            e.Ensure(scan + 1);
            if(e.ViewSize() < scan + 1)
            {
                return e.AtEnd() ? 1 : -1;
            }
            const uint32_t c = e.At(scan);
            if(charclass::s_white(c))
            {
                ++scan;
                continue;
            }
            if(c == 0x23)   //'#'
            {
                return 1;
            }
            const int brk = BreakLenAt(e, scan);
            if(brk < 0)
            {
                return e.AtEnd() ? 1 : -1;
            }
            return brk > 0 ? 1 : 0;
        }
    }

    //---- part 2 (literal and folded content) lookahead helpers ----

    //1 when the line starting at view offset off is a provable literal
    //text line of the l-nb-literal-text shape: at least n leading spaces
    //with an nb-char at column n (extra spaces are content). 0 when it is
    //not, -1 when more data is needed to decide.
    int LiteralLineAt(YamlEnv& e, size_t n, size_t off)
    {
        e.Ensure(off + n + 1);
        if(e.ViewSize() < off + n + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        for(size_t i = 0; i < n; ++i)
        {
            if(!charclass::s_space(e.At(off + i)))
            {
                return 0;
            }
        }
        return charclass::nb_char(e.At(off + n)) ? 1 : 0;
    }

    //1 when the line starting at off is a provable folded text line of the
    //s-nb-folded-text shape: n leading spaces then an ns-char at column n.
    //0 when it is not, -1 when more data is needed to decide.
    int FoldedLineAt(YamlEnv& e, size_t n, size_t off)
    {
        e.Ensure(off + n + 1);
        if(e.ViewSize() < off + n + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        for(size_t i = 0; i < n; ++i)
        {
            if(!charclass::s_space(e.At(off + i)))
            {
                return 0;
            }
        }
        return charclass::ns_char(e.At(off + n)) ? 1 : 0;
    }

    //1 when the line starting at off is a provable spaced text line of the
    //s-nb-spaced-text shape: n leading spaces then an s-white char at
    //column n. 0 when it is not, -1 when more data is needed to decide.
    int SpacedLineAt(YamlEnv& e, size_t n, size_t off)
    {
        e.Ensure(off + n + 1);
        if(e.ViewSize() < off + n + 1)
        {
            return e.AtEnd() ? 0 : -1;
        }
        for(size_t i = 0; i < n; ++i)
        {
            if(!charclass::s_space(e.At(off + i)))
            {
                return 0;
            }
        }
        return charclass::s_white(e.At(off + n)) ? 1 : 0;
    }

    //EmptyBlockLineAt generalized to view offset off: the length of a
    //complete blank line of at most n spaces starting at off, 0 when the
    //line is not one, -1 when more data is needed to decide.
    int EmptyBlockLineOffAt(YamlEnv& e, size_t n, size_t off)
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
            break;
        }
        if(scan - off > n)
        {
            return 0;
        }
        const int brk = BreakLenAt(e, scan);
        if(brk < 0)
        {
            return e.AtEnd() ? 0 : -1;
        }
        return brk == 0 ? 0 : static_cast<int>(scan - off + static_cast<size_t>(brk));
    }

    //Advance off past every provable complete blank line of at most n
    //spaces; returns the offset of the first following line, or -1 when
    //more data is needed to know whether it is blank too.
    int ScanBlankLinesAt(YamlEnv& e, size_t n, size_t off)
    {
        for(;;)
        {
            e.Ensure(off + 1);
            if(e.ViewSize() < off + 1)
            {
                return e.AtEnd() ? static_cast<int>(off) : -1;
            }
            const int len = EmptyBlockLineOffAt(e, n, off);
            if(len < 0)
            {
                return -1;
            }
            if(len == 0)
            {
                return static_cast<int>(off);
            }
            off += static_cast<size_t>(len);
        }
    }

    //Auto-indentation detection: the offset of the first line at or past
    //off that holds a non-white code point (its space run is the detected
    //content indent); -1 when more data is needed to decide, -2 when the
    //view ends with only white lines (no detectable content line).
    int DetectLineAt(YamlEnv& e, size_t off)
    {
        size_t line = off;
        for(;;)
        {
            size_t scan = line;
            for(;;)
            {
                e.Ensure(scan + 1);
                if(e.ViewSize() < scan + 1)
                {
                    return e.AtEnd() ? -2 : -1;
                }
                if(charclass::s_white(e.At(scan)))
                {
                    ++scan;
                    continue;
                }
                const int brk = BreakLenAt(e, scan);
                if(brk < 0)
                {
                    return e.AtEnd() ? -2 : -1;
                }
                if(brk > 0)
                {
                    line = scan + static_cast<size_t>(brk);
                    break;   //white-only line: keep looking
                }
                return static_cast<int>(line);
            }
        }
    }

    //The number of s-space code points starting at off; -1 when more data
    //is needed to complete the run.
    int SpaceRunAt(YamlEnv& e, size_t off)
    {
        size_t run = 0;
        for(;;)
        {
            e.Ensure(off + run + 1);
            if(e.ViewSize() < off + run + 1)
            {
                return e.AtEnd() ? static_cast<int>(run) : -1;
            }
            if(!charclass::s_space(e.At(off + run)))
            {
                return static_cast<int>(run);
            }
            ++run;
        }
    }
}//anonymous namespace

//---- c-indentation-indicator ----

c_indentation_indicator::c_indentation_indicator(Parser* parser, YamlEnv* env) :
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

c_indentation_indicator::~c_indentation_indicator() noexcept = default;

void c_indentation_indicator::Run()
{
    YamlEnv& e = *m_env;
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-indentation-indicator ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t c = e.At(0);
    if(c < 0x31 || c > 0x39)   //[x31-x39]
    {
        throw Serious("yaml grammar: c-indentation-indicator expected an indentation digit");
    }
    e.m_blockScalarExplicitDigit = static_cast<size_t>(c - 0x30);
    e.Commit(1);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-chomping-indicator(STRIP|KEEP|CLIP) ----

c_chomping_indicator::c_chomping_indicator(Parser* parser, YamlEnv* env, EChomp mode) :
    ParserState(parser), m_env(env), m_mode(mode)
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

c_chomping_indicator::~c_chomping_indicator() noexcept = default;

void c_chomping_indicator::Run()
{
    YamlEnv& e = *m_env;
    if(m_mode == EChomp::Clip)
    {
        //c-chomping-indicator(CLIP) ::= "": matches empty, consumes nothing.
        m_result.code = Result::SUCCESS;
        Workflow()->PopStep();
        return;
    }
    e.Ensure(1);
    if(e.ViewSize() == 0)
    {
        if(e.AtEnd())
        {
            throw Serious("yaml grammar: c-chomping-indicator ran out of input");
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    const uint32_t want = m_mode == EChomp::Strip ? 0x2D /*-*/ : 0x2B /*+*/;
    if(e.At(0) != want)
    {
        throw Serious("yaml grammar: c-chomping-indicator expected the mode's indicator");
    }
    e.m_blockScalarChomp = static_cast<int>(m_mode);
    e.Commit(1);
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- c-b-block-header(t) ----

c_b_block_header::c_b_block_header(Parser* parser, YamlEnv* env, size_t n) :
    ParserState(parser), m_env(env)
{
    env->m_blockScalarParentIndent = n;
    env->m_blockScalarExplicitDigit = 0;
    env->m_blockScalarChomp = 0;
    Enter = [this]()
    {
        Run();
    };
    Resume = [this]()
    {
        Run();
    };
}

c_b_block_header::~c_b_block_header() noexcept = default;

void c_b_block_header::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 5;    //no header items at all: CLIP and auto indent
        }
        else
        {
            const uint32_t c = e.At(0);
            if(c >= 0x31 && c <= 0x39)
            {
                m_child = new_ref<c_indentation_indicator>(GetParser(), m_env);
                m_phase = 1;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(c == 0x2D || c == 0x2B)   //'-' or '+'
            {
                m_child = new_ref<c_chomping_indicator>(GetParser(), m_env,
                    c == 0x2D ? EChomp::Strip : EChomp::Keep);
                m_phase = 3;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_phase = 5;    //neither indicator: both operands absent
        }
    }
    if(m_phase == 1)
    {
        //Indentation digit consumed: an optional chomp indicator may follow.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        else
        {
            const uint32_t c = e.At(0);
            if(c == 0x2D || c == 0x2B)
            {
                m_child = new_ref<c_chomping_indicator>(GetParser(), m_env,
                    c == 0x2D ? EChomp::Strip : EChomp::Keep);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_phase = 5;
    }
    if(m_phase == 3)
    {
        //Chomp indicator consumed: an optional indentation digit may follow.
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        else
        {
            const uint32_t c = e.At(0);
            if(c >= 0x31 && c <= 0x39)
            {
                m_child = new_ref<c_indentation_indicator>(GetParser(), m_env);
                m_phase = 4;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_phase = 5;
    }
    if(m_phase == 5)
    {
        m_child = new_ref<s_b_comment>(GetParser(), m_env);
        m_phase = 6;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- b-chomped-last(STRIP|CLIP|KEEP) ----

b_chomped_last::b_chomped_last(Parser* parser, YamlEnv* env, EChomp mode, std::string* text) :
    ParserState(parser), m_env(env), m_mode(mode), m_text(text)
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

b_chomped_last::~b_chomped_last() noexcept = default;

void b_chomped_last::Run()
{
    YamlEnv& e = *m_env;
    const int len = BreakLenAt(e, 0);
    if(len < 0)
    {
        if(e.AtEnd())
        {
            //The <end-of-input> alternative of every mode: consumes nothing.
            m_result.code = Result::SUCCESS;
            Workflow()->PopStep();
            return;
        }
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(len == 0)
    {
        throw Serious("yaml grammar: b-chomped-last expected a line break or end of input");
    }
    e.Commit(static_cast<size_t>(len));
    if(m_mode != EChomp::Strip)
    {
        //b-as-line-feed (CLIP/KEEP): the break enters the text as one line
        //feed; STRIP's b-non-content break is discarded.
        m_text->push_back('\n');
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-chomped-empty(n,STRIP|CLIP|KEEP) ----

l_chomped_empty::l_chomped_empty(Parser* parser, YamlEnv* env, size_t n, EChomp mode, std::string* text) :
    ParserState(parser), m_env(env), m_n(n), m_mode(mode), m_text(text)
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

l_chomped_empty::~l_chomped_empty() noexcept = default;

void l_chomped_empty::Run()
{
    if(m_phase == 0)
    {
        if(m_mode == EChomp::Keep)
        {
            m_child = new_ref<l_keep_empty>(GetParser(), m_env, m_n, m_text);
        }
        else
        {
            m_child = new_ref<l_strip_empty>(GetParser(), m_env, m_n);
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-strip-empty(n) ----

l_strip_empty::l_strip_empty(Parser* parser, YamlEnv* env, size_t n) :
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

l_strip_empty::~l_strip_empty() noexcept = default;

void l_strip_empty::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        for(;;)
        {
            //No AtEnd() guard: view lookahead may still hold a break at EOS,
            //and EmptyBlockLineAt resolves the starved/EOS case itself.
            const int len = EmptyBlockLineAt(e, m_n);
            if(len < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(len == 0)
            {
                m_phase = 1;
                break;
            }
            //s-indent-less-or-equal(n) b-non-content as one unit: the up-to-n
            //space run plus the break; the break never enters the text.
            e.Commit(static_cast<size_t>(len));
        }
    }
    if(m_phase == 1)
    {
        if(!e.AtEnd())
        {
            const int tc = TrailCommentStartAt(e, m_n);
            if(tc < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(tc > 0)
            {
                m_child = new_ref<l_trail_comments>(GetParser(), m_env, m_n);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_phase = 2;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-keep-empty(n) ----

l_keep_empty::l_keep_empty(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_keep_empty::~l_keep_empty() noexcept = default;

void l_keep_empty::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        for(;;)
        {
            //No AtEnd() guard: view lookahead may still hold a break at EOS,
            //and EmptyBlockLineAt resolves the starved/EOS case itself.
            const int len = EmptyBlockLineAt(e, m_n);
            if(len < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(len == 0)
            {
                m_phase = 1;
                break;
            }
            //l-empty(n,BLOCK-IN)*: every kept blank line contributes one
            //line feed to the text.
            e.Commit(static_cast<size_t>(len));
            m_text->push_back('\n');
        }
    }
    if(m_phase == 1)
    {
        if(!e.AtEnd())
        {
            const int tc = TrailCommentStartAt(e, m_n);
            if(tc < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(tc > 0)
            {
                m_child = new_ref<l_trail_comments>(GetParser(), m_env, m_n);
                m_phase = 2;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
        m_phase = 2;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-trail-comments(n) ----

l_trail_comments::l_trail_comments(Parser* parser, YamlEnv* env, size_t n) :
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

l_trail_comments::~l_trail_comments() noexcept = default;

void l_trail_comments::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<s_indent_less_than>(GetParser(), m_env, m_n);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        m_child = new_ref<c_nb_comment_text>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        m_child = new_ref<b_comment>(GetParser(), m_env);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //l-comment*: every following comment or blank line, greedily, stopping
    //at the first content line or EOS without consuming it.
    for(;;)
    {
        if(e.AtEnd())
        {
            break;
        }
        const int ok = CommentLineAt(e);
        if(ok < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(ok == 0)
        {
            break;
        }
        m_child = new_ref<l_comment>(GetParser(), m_env);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-nb-literal-text(n) ----

l_nb_literal_text::l_nb_literal_text(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_nb_literal_text::~l_nb_literal_text() noexcept = default;

void l_nb_literal_text::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //l-empty(n,BLOCK-IN)*: every complete blank line of at most n
        //spaces contributes one line feed to the text.
        for(;;)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-nb-literal-text ran out of input");
            }
            const int len = EmptyBlockLineAt(e, m_n);
            if(len < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(len == 0)
            {
                break;
            }
            e.Commit(static_cast<size_t>(len));
            m_text->push_back('\n');
        }
        //s-indent(n): provable as one unit (the pusher checked column n).
        e.Ensure(m_n + 1);
        if(e.ViewSize() < m_n + 1)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-nb-literal-text ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::nb_char(e.At(m_n)))
        {
            throw Serious("yaml grammar: l-nb-literal-text expected an nb-char at the content indent");
        }
        e.Commit(m_n);
        m_phase = 1;
    }
    //nb-char+: every following non-break code point enters the text
    //verbatim; the break that ends the line is not consumed.
    for(;;)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;
        }
        const uint32_t c = e.At(0);
        if(!charclass::nb_char(c))
        {
            break;
        }
        YamlEnv::AppendUTF8(*m_text, c);
        e.Commit(1);
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- b-nb-literal-next(n) ----

b_nb_literal_next::b_nb_literal_next(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

b_nb_literal_next::~b_nb_literal_next() noexcept = default;

void b_nb_literal_next::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //b-as-line-feed: the join break enters the text as one line feed.
        const int len = BreakLenAt(e, 0);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: b-nb-literal-next expected a line break");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: b-nb-literal-next expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_text->push_back('\n');
        m_child = new_ref<l_nb_literal_text>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-literal-content(n,t) ----

l_literal_content::l_literal_content(Parser* parser, YamlEnv* env, size_t n) :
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

l_literal_content::~l_literal_content() noexcept = default;

void l_literal_content::Run()
{
    YamlEnv& e = *m_env;
    const EChomp mode = static_cast<EChomp>(m_env->m_blockScalarChomp);
    if(m_phase == 0)
    {
        //The optional text group is present only when its first
        //l-nb-literal-text is provable past the leading blank lines.
        int off = ScanBlankLinesAt(e, m_n, 0);
        if(off < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_env->m_blockScalarExplicitDigit == 0)
        {
            //Auto-detect: the content indent is the space run of the first
            //line holding a non-white code point; it must be deeper than
            //the parent indent, otherwise the text group is absent and the
            //line is left for the parent frame (a tab-indented line is
            //then rejected there, never block scalar content).
            const int d = DetectLineAt(e, static_cast<size_t>(off));
            if(d == -1)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(d >= 0)
            {
                off = d;
                const int run = SpaceRunAt(e, static_cast<size_t>(d));
                if(run < 0)
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                if(static_cast<size_t>(run) <= m_env->m_blockScalarParentIndent)
                {
                    m_phase = 2;    //no line deeper than the parent: absent
                }
                m_n = static_cast<size_t>(run);
            }
            else
            {
                m_phase = 2;    //only blank/white lines to EOS: absent
            }
        }
        if(m_phase != 2)
        {
            const int lit = LiteralLineAt(e, m_n, static_cast<size_t>(off));
            if(lit < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(lit == 0)
            {
                m_phase = 2;    //the whole group is absent
            }
            else
            {
                m_child = new_ref<l_nb_literal_text>(GetParser(), m_env, m_n, &m_text);
                m_phase = 1;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
    }
    if(m_phase == 1)
    {
        //b-nb-literal-next(n)*: take the next join only when the break,
        //the blank lines and the following literal line are all provable;
        //otherwise the star ends and the chomped tail owns the break.
        for(;;)
        {
            const int brk = BreakLenAt(e, 0);
            if(brk < 0)
            {
                if(e.AtEnd())
                {
                    m_phase = 2;    //EOS: b-chomped-last takes <eos>
                    break;
                }
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(brk == 0)
            {
                throw Serious("yaml grammar: l-literal-content expected a line break after the text line");
            }
            const int off = ScanBlankLinesAt(e, m_n, static_cast<size_t>(brk));
            if(off < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            const int lit = LiteralLineAt(e, m_n, static_cast<size_t>(off));
            if(lit < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(lit == 0)
            {
                m_phase = 2;    //the star ends here
                break;
            }
            m_child = new_ref<b_nb_literal_next>(GetParser(), m_env, m_n, &m_text);
            Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
            m_result.code = Result::MORE_DATA;
            return;
        }
    }
    if(m_phase == 2)
    {
        m_child = new_ref<b_chomped_last>(GetParser(), m_env, mode, &m_text);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 3)
    {
        m_child = new_ref<l_chomped_empty>(GetParser(), m_env, m_n, mode, &m_text);
        m_phase = 4;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //String node, applied through the env's pending property (anchor/tag,
    //D8) onto the slot the parent pushed; the slot is not popped (D4).
    m_env->AttachCompleted(m_env->MakeString(m_text));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- s-nb-folded-text(n) ----

s_nb_folded_text::s_nb_folded_text(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

s_nb_folded_text::~s_nb_folded_text() noexcept = default;

void s_nb_folded_text::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //s-indent(n): provable as one unit (the pusher checked column n).
        e.Ensure(m_n + 1);
        if(e.ViewSize() < m_n + 1)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-nb-folded-text ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::ns_char(e.At(m_n)))
        {
            throw Serious("yaml grammar: s-nb-folded-text expected an ns-char at the content indent");
        }
        e.Commit(m_n);
        m_phase = 1;
    }
    //ns-char nb-char*: the rest of the line enters the text verbatim; the
    //break that ends the line is not consumed.
    for(;;)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;
        }
        const uint32_t c = e.At(0);
        if(!charclass::nb_char(c))
        {
            break;
        }
        YamlEnv::AppendUTF8(*m_text, c);
        e.Commit(1);
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-nb-folded-lines(n) ----

l_nb_folded_lines::l_nb_folded_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_nb_folded_lines::~l_nb_folded_lines() noexcept = default;

void l_nb_folded_lines::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<s_nb_folded_text>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //(b-l-folded(n,BLOCK-IN) s-nb-folded-text(n))*: take the next fold
        //only when the break, its blank lines and the following folded
        //line are all provable; the fold text is computed here (0 blanks
        //fold to one space, k blanks to k line feeds).
        const int brk = BreakLenAt(e, 0);
        if(brk < 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::SUCCESS;   //EOS: the star ends
            Workflow()->PopStep();
            return;
        }
        if(brk == 0)
        {
            m_result.code = Result::SUCCESS;   //no break: the star ends
            Workflow()->PopStep();
            return;
        }
        size_t off = static_cast<size_t>(brk);
        m_blanks = 0;
        for(;;)
        {
            const int len = EmptyBlockLineOffAt(e, m_n, off);
            if(len < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(len == 0)
            {
                break;
            }
            off += static_cast<size_t>(len);
            ++m_blanks;
        }
        const int f = FoldedLineAt(e, m_n, off);
        if(f < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(f == 0)
        {
            m_result.code = Result::SUCCESS;   //the star ends here
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<b_l_folded>(GetParser(), m_env, m_n, EContext::BLOCK_IN);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //b-l-folded consumed the break and the blank lines; the fold text is
    //contributed here, then the next folded line.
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
    m_child = new_ref<s_nb_folded_text>(GetParser(), m_env, m_n, m_text);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

//---- s-nb-spaced-text(n) ----

s_nb_spaced_text::s_nb_spaced_text(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

s_nb_spaced_text::~s_nb_spaced_text() noexcept = default;

void s_nb_spaced_text::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //s-indent(n): provable as one unit (the pusher checked column n).
        e.Ensure(m_n + 1);
        if(e.ViewSize() < m_n + 1)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: s-nb-spaced-text ran out of input");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(!charclass::s_white(e.At(m_n)))
        {
            throw Serious("yaml grammar: s-nb-spaced-text expected a white space at the content indent");
        }
        e.Commit(m_n);
        m_phase = 1;
    }
    //s-white nb-char*: the rest of the line enters the text verbatim; the
    //break that ends the line is not consumed.
    for(;;)
    {
        e.Ensure(1);
        if(e.ViewSize() == 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            break;
        }
        const uint32_t c = e.At(0);
        if(!charclass::nb_char(c))
        {
            break;
        }
        YamlEnv::AppendUTF8(*m_text, c);
        e.Commit(1);
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- b-l-spaced(n) ----

b_l_spaced::b_l_spaced(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

b_l_spaced::~b_l_spaced() noexcept = default;

void b_l_spaced::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //b-as-line-feed: the join break enters the text as one line feed.
        const int len = BreakLenAt(e, 0);
        if(len < 0)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: b-l-spaced expected a line break");
            }
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            throw Serious("yaml grammar: b-l-spaced expected a line break");
        }
        e.Commit(static_cast<size_t>(len));
        m_text->push_back('\n');
        m_phase = 1;
    }
    //l-empty(n,BLOCK-IN)*: every following complete blank line of at most
    //n spaces contributes one line feed.
    for(;;)
    {
        if(e.AtEnd())
        {
            break;
        }
        const int len = EmptyBlockLineAt(e, m_n);
        if(len < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(len == 0)
        {
            break;
        }
        e.Commit(static_cast<size_t>(len));
        m_text->push_back('\n');
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-nb-spaced-lines(n) ----

l_nb_spaced_lines::l_nb_spaced_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_nb_spaced_lines::~l_nb_spaced_lines() noexcept = default;

void l_nb_spaced_lines::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<s_nb_spaced_text>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //(b-l-spaced(n) s-nb-spaced-text(n))*: take the next join only when
        //the break, its blank lines and the following spaced line are all
        //provable.
        const int brk = BreakLenAt(e, 0);
        if(brk < 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::SUCCESS;   //EOS: the star ends
            Workflow()->PopStep();
            return;
        }
        if(brk == 0)
        {
            m_result.code = Result::SUCCESS;   //no break: the star ends
            Workflow()->PopStep();
            return;
        }
        const int off = ScanBlankLinesAt(e, m_n, static_cast<size_t>(brk));
        if(off < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        const int sp = SpacedLineAt(e, m_n, static_cast<size_t>(off));
        if(sp < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(sp == 0)
        {
            m_result.code = Result::SUCCESS;   //the star ends here
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<b_l_spaced>(GetParser(), m_env, m_n, m_text);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_child = new_ref<s_nb_spaced_text>(GetParser(), m_env, m_n, m_text);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

//---- l-nb-same-lines(n) ----

l_nb_same_lines::l_nb_same_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_nb_same_lines::~l_nb_same_lines() noexcept = default;

void l_nb_same_lines::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        //l-empty(n,BLOCK-IN)*: every leading blank line contributes one
        //line feed to the text.
        for(;;)
        {
            if(e.AtEnd())
            {
                throw Serious("yaml grammar: l-nb-same-lines ran out of input");
            }
            const int len = EmptyBlockLineAt(e, m_n);
            if(len < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(len == 0)
            {
                break;
            }
            e.Commit(static_cast<size_t>(len));
            m_text->push_back('\n');
        }
        //The run type is chosen by the first text line: s-white at column
        //n selects the spaced run, otherwise the folded run (the pusher
        //proved one of the two follows).
        const int f = FoldedLineAt(e, m_n, 0);
        const int sp = SpacedLineAt(e, m_n, 0);
        if(f < 0 || sp < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(sp > 0)
        {
            m_child = new_ref<l_nb_spaced_lines>(GetParser(), m_env, m_n, m_text);
        }
        else if(f > 0)
        {
            m_child = new_ref<l_nb_folded_lines>(GetParser(), m_env, m_n, m_text);
        }
        else
        {
            throw Serious("yaml grammar: l-nb-same-lines expected a folded or spaced text line");
        }
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

//---- l-nb-diff-lines(n) ----

l_nb_diff_lines::l_nb_diff_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text) :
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

l_nb_diff_lines::~l_nb_diff_lines() noexcept = default;

void l_nb_diff_lines::Run()
{
    YamlEnv& e = *m_env;
    if(m_phase == 0)
    {
        m_child = new_ref<l_nb_same_lines>(GetParser(), m_env, m_n, m_text);
        m_phase = 1;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 1)
    {
        //(b-as-line-feed l-nb-same-lines(n))*: the star ends unless the
        //break plus leading blank lines are provably followed by another
        //same-lines group (its first line must differ in run type, since
        //the finished group's own star would otherwise have taken it).
        const int brk = BreakLenAt(e, 0);
        if(brk < 0)
        {
            if(!e.AtEnd())
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            m_result.code = Result::SUCCESS;   //EOS: the star ends
            Workflow()->PopStep();
            return;
        }
        if(brk == 0)
        {
            m_result.code = Result::SUCCESS;   //no break: the star ends
            Workflow()->PopStep();
            return;
        }
        const int off = ScanBlankLinesAt(e, m_n, static_cast<size_t>(brk));
        if(off < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        const size_t o = static_cast<size_t>(off);
        const int f = FoldedLineAt(e, m_n, o);
        const int sp = SpacedLineAt(e, m_n, o);
        if(f < 0 || sp < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(f == 0 && sp == 0)
        {
            m_result.code = Result::SUCCESS;   //the star ends here
            Workflow()->PopStep();
            return;
        }
        m_child = new_ref<b_as_space>(GetParser(), m_env);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //b-as-space consumed the join break: b-as-line-feed enters the text as
    //one line feed, then the next group.
    m_text->push_back('\n');
    m_child = new_ref<l_nb_same_lines>(GetParser(), m_env, m_n, m_text);
    m_phase = 1;
    Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
    m_result.code = Result::MORE_DATA;
}

//---- l-folded-content(n,t) ----

l_folded_content::l_folded_content(Parser* parser, YamlEnv* env, size_t n) :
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

l_folded_content::~l_folded_content() noexcept = default;

void l_folded_content::Run()
{
    YamlEnv& e = *m_env;
    const EChomp mode = static_cast<EChomp>(m_env->m_blockScalarChomp);
    if(m_phase == 0)
    {
        //The optional text group is present only when a first
        //l-nb-same-lines group is provable past the leading blank lines.
        int off = ScanBlankLinesAt(e, m_n, 0);
        if(off < 0)
        {
            m_result.code = Result::MORE_DATA;
            return;
        }
        if(m_env->m_blockScalarExplicitDigit == 0)
        {
            //Auto-detect: the content indent is the space run of the first
            //line holding a non-white code point; it must be deeper than
            //the parent indent, otherwise the text group is absent and the
            //line is left for the parent frame (a tab-indented line is
            //then rejected there, never block scalar content).
            const int d = DetectLineAt(e, static_cast<size_t>(off));
            if(d == -1)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(d >= 0)
            {
                off = d;
                const int run = SpaceRunAt(e, static_cast<size_t>(d));
                if(run < 0)
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
                if(static_cast<size_t>(run) <= m_env->m_blockScalarParentIndent)
                {
                    m_phase = 2;    //no line deeper than the parent: absent
                }
                m_n = static_cast<size_t>(run);
            }
            else
            {
                m_phase = 2;    //only blank/white lines to EOS: absent
            }
        }
        if(m_phase != 2)
        {
            const size_t o = static_cast<size_t>(off);
            const int f = FoldedLineAt(e, m_n, o);
            const int sp = SpacedLineAt(e, m_n, o);
            if(f < 0 || sp < 0)
            {
                m_result.code = Result::MORE_DATA;
                return;
            }
            if(f == 0 && sp == 0)
            {
                m_phase = 2;    //the whole group is absent
            }
            else
            {
                m_child = new_ref<l_nb_diff_lines>(GetParser(), m_env, m_n, &m_text);
                m_phase = 1;
                Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
                m_result.code = Result::MORE_DATA;
                return;
            }
        }
    }
    if(m_phase == 1)
    {
        m_child = new_ref<b_chomped_last>(GetParser(), m_env, mode, &m_text);
        m_phase = 2;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    if(m_phase == 2)
    {
        m_child = new_ref<l_chomped_empty>(GetParser(), m_env, m_n, mode, &m_text);
        m_phase = 3;
        Workflow()->PushStep(m_child.AsRef<fastflow::Step>());
        m_result.code = Result::MORE_DATA;
        return;
    }
    //String node, applied through the env's pending property (anchor/tag,
    //D8) onto the slot the parent pushed; the slot is not popped (D4).
    m_env->AttachCompleted(m_env->MakeString(m_text));
    m_result.code = Result::SUCCESS;
    Workflow()->PopStep();
}

}}} //qor::protocols::yaml
