// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FOUNDATIONAL
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FOUNDATIONAL

#include "../tokens.h"
#include "../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Structural-context parameter for the section-6 productions the grammar
    //parameterizes by context (D1 collapse). Line prefixes and empties use
    //the four block/flow instances; s-separate (part 2) adds the two key
    //instances.
    enum class EContext
    {
        BLOCK_OUT,
        BLOCK_IN,
        FLOW_OUT,
        FLOW_IN,
        BLOCK_KEY,
        FLOW_KEY
    };

    //s-indent(0) ::= <empty> ; s-indent(n+1) ::= s-space s-indent(n)
    //Consumer: commits exactly n spaces, nothing more. Failure to match the
    //count is a grammar violation (D7).
    class qor_pp_module_interface(QOR_YAML) s_indent final : public ParserState
    {
    public:
        s_indent(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_indent() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        size_t m_done{0};
    };

    //s-indent-less-than(1) ::= <empty> ; s-indent-less-than(n+1) ::=
    //s-space s-indent-less-than(n) | <empty>. Condition: the current column
    //is strictly less than n. No commit; pops on success, latches on failure.
    class qor_pp_module_interface(QOR_YAML) s_indent_less_than final : public ParserState
    {
    public:
        s_indent_less_than(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_indent_less_than() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
    };

    //s-indent-less-or-equal(0) ::= <empty> ; (n+1) ::= s-space
    //s-indent-less-or-equal(n) | <empty>. Condition: current column <= n.
    class qor_pp_module_interface(QOR_YAML) s_indent_less_or_equal final : public ParserState
    {
    public:
        s_indent_less_or_equal(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_indent_less_or_equal() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
    };

    //s-line-prefix(n,BLOCK-OUT|BLOCK-IN) ::= s-block-line-prefix(n)
    //s-line-prefix(n,FLOW-OUT|FLOW-IN) ::= s-flow-line-prefix(n)
    //Consumer: n spaces; in flow contexts then an optional inline white run.
    class qor_pp_module_interface(QOR_YAML) s_line_prefix final : public ParserState
    {
    public:
        s_line_prefix(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~s_line_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        size_t m_done{0};
    };

    //s-block-line-prefix(n) ::= s-indent(n). Consumer: exactly n spaces.
    class qor_pp_module_interface(QOR_YAML) s_block_line_prefix final : public ParserState
    {
    public:
        s_block_line_prefix(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_block_line_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        size_t m_done{0};
    };

    //s-flow-line-prefix(n) ::= s-indent(n) s-separate-in-line?
    //Consumer: exactly n spaces then an optional greedy s-white run.
    class qor_pp_module_interface(QOR_YAML) s_flow_line_prefix final : public ParserState
    {
    public:
        s_flow_line_prefix(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_flow_line_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        size_t m_done{0};
    };

    //l-empty(n,c) ::= (s-line-prefix(n,c) | s-indent-less-than(n))
    //b-as-line-feed. Consumer: a blank line: s-indent run then one line
    //break (CRLF as one). The run must be < n spaces, or exactly n spaces
    //with (flow contexts only) further s-white, per the branch chosen.
    class qor_pp_module_interface(QOR_YAML) l_empty final : public ParserState
    {
    public:
        l_empty(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~l_empty() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        size_t m_spaces{0};
    };

    //b-l-trimmed(n,c) ::= b-non-content l-empty(n,c)+
    //Consumer: one line break then one or more blank lines, greedily.
    class qor_pp_module_interface(QOR_YAML) b_l_trimmed final : public ParserState
    {
    public:
        b_l_trimmed(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~b_l_trimmed() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        size_t m_blanks{0};
    };

    //b-as-space ::= b-break. Consumer: exactly one line break (CRLF as one).
    class qor_pp_module_interface(QOR_YAML) b_as_space final : public ParserState
    {
    public:
        b_as_space(Parser* parser, YamlEnv* env);
        virtual ~b_as_space() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //b-l-folded(n,c) ::= b-l-trimmed(n,c) | b-as-space
    //Consumer: one line break; greedily extends to the trimmed branch while
    //complete blank lines follow. At most one break plus blank lines is
    //committed, so the caller sees either fold shape; nothing past the last
    //break or first content line is touched.
    class qor_pp_module_interface(QOR_YAML) b_l_folded final : public ParserState
    {
    public:
        b_l_folded(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~b_l_folded() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        size_t m_blanks{0};
    };

    //s-flow-folded(n) ::= s-separate-in-line? b-l-folded(n,FLOW-IN)
    //s-flow-line-prefix(n)
    //Consumer: trailing inline white (only when it ends at a break), the
    //line-break fold, then n spaces plus optional inline white.
    class qor_pp_module_interface(QOR_YAML) s_flow_folded final : public ParserState
    {
    public:
        s_flow_folded(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_flow_folded() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        size_t m_done{0};
        size_t m_blanks{0};
    };

    //s-separate-in-line ::= s-white+ | <start-of-line>
    //Consumer: a nonempty greedy s-white run; at line start matches empty.
    class qor_pp_module_interface(QOR_YAML) s_separate_in_line final : public ParserState
    {
    public:
        s_separate_in_line(Parser* parser, YamlEnv* env);
        virtual ~s_separate_in_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //s-separate(n,BLOCK-OUT|BLOCK-IN|FLOW-OUT|FLOW-IN) ::= s-separate-lines(n)
    //s-separate(n,BLOCK-KEY|FLOW-KEY) ::= s-separate-in-line (D1 collapse).
    //Consumer: the line-crossing separator (comment/blank lines then the
    //n-indent flow line prefix) or, for key contexts, an inline white run.
    class qor_pp_module_interface(QOR_YAML) s_separate final : public ParserState
    {
    public:
        s_separate(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~s_separate() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        size_t m_done{0};
    };

    //s-separate-lines(n) ::= (s-l-comments s-flow-line-prefix(n))
    //                      | s-separate-in-line
    //Consumer: cross-line separator with n-indent prefix on the next line.
    class qor_pp_module_interface(QOR_YAML) s_separate_lines final : public ParserState
    {
    public:
        s_separate_lines(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_separate_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        size_t m_done{0};
    };

    //c-nb-comment-text ::= c-comment nb-char*
    //Consumer: '#' then every nb-char up to (not including) the line break.
    class qor_pp_module_interface(QOR_YAML) c_nb_comment_text final : public ParserState
    {
    public:
        c_nb_comment_text(Parser* parser, YamlEnv* env);
        virtual ~c_nb_comment_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //b-comment ::= b-non-content | <end-of-input>
    //Consumer: one line break; at EOS consumes nothing.
    class qor_pp_module_interface(QOR_YAML) b_comment final : public ParserState
    {
    public:
        b_comment(Parser* parser, YamlEnv* env);
        virtual ~b_comment() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //s-b-comment ::= (s-separate-in-line c-nb-comment-text?)? b-comment
    //Consumer: inline white, an optional comment, then the line break/EOS.
    class qor_pp_module_interface(QOR_YAML) s_b_comment final : public ParserState
    {
    public:
        s_b_comment(Parser* parser, YamlEnv* env);
        virtual ~s_b_comment() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //l-comment ::= s-separate-in-line c-nb-comment-text? b-comment
    //Consumer: one full comment or blank line, from line start to the
    //break/EOS inclusive.
    class qor_pp_module_interface(QOR_YAML) l_comment final : public ParserState
    {
    public:
        l_comment(Parser* parser, YamlEnv* env);
        virtual ~l_comment() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //s-l-comments ::= (s-b-comment | <start-of-line>) l-comment*
    //Consumer: one s-b-comment (or line start) then every following comment
    //and blank line, greedily; stops before the first content line.
    class qor_pp_module_interface(QOR_YAML) s_l_comments final : public ParserState
    {
    public:
        s_l_comments(Parser* parser, YamlEnv* env);
        virtual ~s_l_comments() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FOUNDATIONAL
