// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_BLOCK_SCALARS
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_BLOCK_SCALARS

#include <string>

#include "foundational.h"

namespace qor { namespace protocols { namespace yaml {

    //Block scalar header and chomping chain, grammar section 8
    //(yaml_grammar.md lines 1165-1227). Part 1 of block_scalars.{h,cpp}; the
    //literal and folded content productions are appended as part 2.
    //
    //The parameterized instances collapse (D1): c-chomping-indicator
    //(STRIP|KEEP|CLIP), b-chomped-last(STRIP|CLIP|KEEP) and
    //l-chomped-empty(n,STRIP|CLIP|KEEP) each become one class taking the
    //chomp mode as a constructor argument. The parsed header result is
    //carried on the YamlEnv (m_blockScalar.m_explicitDigit,
    //m_blockScalar.m_chomp, alongside the parent indentation
    //m_blockScalar.m_parentIndent recorded by the header constructor) for the
    //part 2 content classes: an explicit digit means the content indent is
    //parent + digit; a zero digit means auto-detect from the first content
    //line. Header strings never resolve or attach anything: they only
    //consume structure and record the result.

    enum class EChomp
    {
        Strip = -1,   //'-' : discard every trailing break (b-non-content)
        Clip = 0,     //absent : keep exactly one trailing break
        Keep = 1      //'+' : keep every trailing break
    };

    //c-indentation-indicator ::= [x31-x39]
    //Consumer: exactly one indentation digit '1'-'9'; records it in
    //m_blockScalar.m_explicitDigit. Any other front item latches (strict, D7).
    class qor_pp_module_interface(QOR_YAML) c_indentation_indicator final : public ParserState
    {
    public:
        c_indentation_indicator(Parser* parser, YamlEnv* env);
        virtual ~c_indentation_indicator() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-chomping-indicator(STRIP) ::= '-' ; c-chomping-indicator(KEEP) ::= '+'
    //c-chomping-indicator(CLIP) ::= "" (D1 collapse.) Consumer: the mode's
    //indicator character, recording the mode in m_blockScalar.m_chomp; the CLIP
    //instance matches empty and consumes nothing.
    class qor_pp_module_interface(QOR_YAML) c_chomping_indicator final : public ParserState
    {
    public:
        c_chomping_indicator(Parser* parser, YamlEnv* env, EChomp mode);
        virtual ~c_chomping_indicator() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EChomp m_mode;
    };

    //c-b-block-header(t) ::= (c-indentation-indicator c-chomping-indicator(t)
    //                        | c-chomping-indicator(t) c-indentation-indicator)
    //                        s-b-comment
    //Consumer: at most one indentation digit and at most one chomp
    //indicator, in either order, both optional (CLIP mode and auto indent
    //when neither is present); the constructor records the parent block
    //indentation n in m_blockScalar.m_parentIndent and resets the header
    //result, then the chain runs s-b-comment. A second indicator character
    //is left unconsumed for s-b-comment to reject (strict, D7).
    class qor_pp_module_interface(QOR_YAML) c_b_block_header final : public ParserState
    {
    public:
        c_b_block_header(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_b_block_header() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //b-chomped-last(STRIP) ::= b-non-content | <end-of-input>
    //b-chomped-last(CLIP)  ::= b-as-line-feed | <end-of-input>
    //b-chomped-last(KEEP)  ::= b-as-line-feed | <end-of-input> (D1 collapse)
    //Consumer: exactly one line break, or nothing at EOS; for CLIP/KEEP the
    //break is an b-as-line-feed and enters the accumulated text as one line
    //feed, for STRIP it is b-non-content and is discarded. Anything else
    //latches (the content chain ended mid-line).
    class qor_pp_module_interface(QOR_YAML) b_chomped_last final : public ParserState
    {
    public:
        b_chomped_last(Parser* parser, YamlEnv* env, EChomp mode, std::string* text);
        virtual ~b_chomped_last() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EChomp m_mode;
        std::string* m_text;
    };

    //l-chomped-empty(n,STRIP) ::= l-strip-empty(n)
    //l-chomped-empty(n,CLIP)  ::= l-strip-empty(n)
    //l-chomped-empty(n,KEEP)  ::= l-keep-empty(n) (D1 collapse)
    //Dispatcher: pushes the mode's empty-line tail; pops when it completes.
    class qor_pp_module_interface(QOR_YAML) l_chomped_empty final : public ParserState
    {
    public:
        l_chomped_empty(Parser* parser, YamlEnv* env, size_t n, EChomp mode, std::string* text);
        virtual ~l_chomped_empty() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EChomp m_mode;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-strip-empty(n) ::= (s-indent-less-or-equal(n) b-non-content)*
    //                     l-trail-comments(n)?
    //Consumer: every following blank line whose space run is at most n
    //spaces and which ends in one break (the s-indent-less-or-equal operand
    //is the consuming up-to-n space run; a tab or EOS after the spaces
    //ends the star); then optionally one trailing comment line at indent
    //less than n (l-trail-comments). Breaks contribute nothing to the text.
    class qor_pp_module_interface(QOR_YAML) l_strip_empty final : public ParserState
    {
    public:
        l_strip_empty(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_strip_empty() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-keep-empty(n) ::= l-empty(n,BLOCK-IN)* l-trail-comments(n)?
    //Consumer: every following blank line of the l-empty(n,BLOCK-IN) shape
    //up to n leading spaces then one break, each contributing one line feed
    //to the accumulated text (KEEP keeps every trailing break); then
    //optionally the same trailing-comment tail as l-strip-empty.
    class qor_pp_module_interface(QOR_YAML) l_keep_empty final : public ParserState
    {
    public:
        l_keep_empty(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_keep_empty() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-trail-comments(n) ::= s-indent-less-than(n) c-nb-comment-text
    //                        b-comment l-comment*
    //Consumer: one comment line whose space run is strictly less than n
    //spaces, then every following comment or blank line (l-comment*, any
    //indent) up to the first content line or EOS. Pushed only when the
    //comment line is provable; the condition operand then latches.
    class qor_pp_module_interface(QOR_YAML) l_trail_comments final : public ParserState
    {
    public:
        l_trail_comments(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_trail_comments() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-nb-literal-text(n) ::= l-empty(n,BLOCK-IN)* s-indent(n) nb-char+
    //Consumer: every leading blank line at at most n spaces then a break
    //before the first text line (each contributing one line feed to the
    //accumulated text), then one line of exactly n leading spaces followed
    //by one or more nb-chars (extra spaces are text). The class ends after
    //the last nb-char: the following break is consumed by b-nb-literal-next
    //or b-chomped-last.
    class qor_pp_module_interface(QOR_YAML) l_nb_literal_text final : public ParserState
    {
    public:
        l_nb_literal_text(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_literal_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
    };

    //b-nb-literal-next(n) ::= b-as-line-feed l-nb-literal-text(n)
    //Consumer: the one line feed ending the previous literal text line
    //(entering the text), then the next l-nb-literal-text(n). Pushed by
    //l-literal-content only when that whole production is provable;
    //otherwise the star ends and the chomped tail runs.
    class qor_pp_module_interface(QOR_YAML) b_nb_literal_next final : public ParserState
    {
    public:
        b_nb_literal_next(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~b_nb_literal_next() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-literal-content(n,t) ::= (l-nb-literal-text(n) b-nb-literal-next(n)*
    //                            b-chomped-last(t))? l-chomped-empty(n,t)
    //Content frame: chains the text group when provable, then the chomped
    //tail, accumulating into its own text; on completion attaches the
    //finished string node (block scalars are always strings).
    class qor_pp_module_interface(QOR_YAML) l_literal_content final : public ParserState
    {
    public:
        l_literal_content(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_literal_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //s-nb-folded-text(n) ::= s-indent(n) ns-char nb-char*
    //Consumer: one folded text line: exactly n leading spaces, one ns-char,
    //then the rest of the line (spaces included) up to but not including
    //the break.
    class qor_pp_module_interface(QOR_YAML) s_nb_folded_text final : public ParserState
    {
    public:
        s_nb_folded_text(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~s_nb_folded_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
    };

    //l-nb-folded-lines(n) ::= s-nb-folded-text(n)
    //                         (b-l-folded(n,BLOCK-IN) s-nb-folded-text(n))*
    //Consumer: the first folded line, then every following fold provably
    //joined to another folded line (a break plus complete blank lines
    //followed by an n-indented ns-char line). The pusher computes the fold:
    //no blanks contributes one space, k blanks contribute k line feeds.
    class qor_pp_module_interface(QOR_YAML) l_nb_folded_lines final : public ParserState
    {
    public:
        l_nb_folded_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_folded_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        size_t m_blanks{0};
        ref_of<ParserState>::type m_child;
    };

    //s-nb-spaced-text(n) ::= s-indent(n) s-white nb-char*
    //Consumer: one spaced text line: exactly n leading spaces, one more
    //white space, then the rest of the line up to the break.
    class qor_pp_module_interface(QOR_YAML) s_nb_spaced_text final : public ParserState
    {
    public:
        s_nb_spaced_text(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~s_nb_spaced_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
    };

    //b-l-spaced(n) ::= b-as-line-feed l-empty(n,BLOCK-IN)*
    //Consumer: the one break ending a spaced line plus every following
    //complete blank line; pushed only when another spaced line follows
    //provably. The break and each blank line contribute one line feed each
    //to the text (computed by the pusher).
    class qor_pp_module_interface(QOR_YAML) b_l_spaced final : public ParserState
    {
    public:
        b_l_spaced(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~b_l_spaced() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-nb-spaced-lines(n) ::= s-nb-spaced-text(n)
    //                         (b-l-spaced(n) s-nb-spaced-text(n))*
    //Consumer: the first spaced line, then every following break provably
    //joined to another spaced line; each such join contributes line feeds
    //as in b-l-spaced.
    class qor_pp_module_interface(QOR_YAML) l_nb_spaced_lines final : public ParserState
    {
    public:
        l_nb_spaced_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_spaced_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        size_t m_blanks{0};
        ref_of<ParserState>::type m_child;
    };

    //l-nb-same-lines(n) ::= l-empty(n,BLOCK-IN)*
    //                       (l-nb-folded-lines | l-nb-spaced-lines)
    //Frame: consumes each leading blank line (one line feed each), then
    //the run type chosen by the first following text line: s-white at
    //column n selects the spaced run, otherwise the folded run.
    class qor_pp_module_interface(QOR_YAML) l_nb_same_lines final : public ParserState
    {
    public:
        l_nb_same_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_same_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-nb-diff-lines(n) ::= l-nb-same-lines(n)
    //                       (b-as-line-feed l-nb-same-lines(n))*
    //Frame: one same-lines group, then every following join provably
    //reaching another group (the same-lines groups must differ in their
    //first line's shape or the star cannot re-enter); each join break
    //contributes one line feed.
    class qor_pp_module_interface(QOR_YAML) l_nb_diff_lines final : public ParserState
    {
    public:
        l_nb_diff_lines(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~l_nb_diff_lines() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-folded-content(n,t) ::= (l-nb-diff-lines(n) b-chomped-last(t))?
    //                         l-chomped-empty(n,t)
    //Content frame: chains the diff-lines group when provable, then the
    //chomped tail, accumulating into its own text; on completion attaches
    //the finished string node.
    class qor_pp_module_interface(QOR_YAML) l_folded_content final : public ParserState
    {
    public:
        l_folded_content(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_folded_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_BLOCK_SCALARS
