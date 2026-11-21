// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED

#include <string>

#include "foundational.h"

namespace qor { namespace protocols { namespace yaml {

    //Double-quoted scalar chains, grammar section 7 (yaml_grammar.md lines
    //685-1164). The text accumulator pointer is owned by c-double-quoted and
    //threaded through the chain so every leaf appends its decoded text in
    //place; the chain never resolves or attaches anything itself except
    //c-double-quoted, which at finish writes the string value through the
    //env's pending-property application (AttachCompleted applies the pending
    //anchor/tag, D8) and never pops the parent-pushed slot (D4).
    //
    //The '\' + line-break continuation is NOT an nb-double-char here: the
    //section-7 c-ns-esc-char production excludes it, and s-double-escaped
    //owns it, so the character predicates decline it and the callers route
    //to the break branch. Escape tables are strict (D7): an unknown escape
    //character or a truncated hex escape latches a grammar error.

    //nb-double-char ::= c-ns-esc-char
    //                 | (nb-json - c-escape - c-double-quote)
    //Consumer: exactly one double-quoted character; the decoded code point
    //is appended to the accumulator. Multi-code-point escapes (\xNN,
    //\uNNNN, \UNNNNNNNN) are consumed across re-entries. No match when the
    //front item starts no nb-double-char (including an escaped break).
    class qor_pp_module_interface(QOR_YAML) nb_double_char final : public ParserState
    {
    public:
        nb_double_char(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_double_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
        int m_state{0};
        int m_hexNeed{0};
        int m_hexGot{0};
        uint32_t m_hex{0};
    };

    //ns-double-char ::= nb-double-char - s-white
    //Consumer: exactly one non-whitespace double-quoted character.
    class qor_pp_module_interface(QOR_YAML) ns_double_char final : public ParserState
    {
    public:
        ns_double_char(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~ns_double_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
        int m_state{0};
        int m_hexNeed{0};
        int m_hexGot{0};
        uint32_t m_hex{0};
    };

    //c-double-quoted(n,c) ::= c-double-quote nb-double-text(n,c) c-double-quote
    //Consumer: the open quote, the body (one-line for the key contexts,
    //multi-line otherwise), the closing quote. At finish the accumulated
    //text becomes a string model value applied through the env (pending
    //anchor/tag) onto the parent-pushed slot; the slot is not popped (D4).
    //An unclosed scalar at EOS latches a grammar error (D7).
    class qor_pp_module_interface(QOR_YAML) c_double_quoted final : public ParserState
    {
    public:
        c_double_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_double_quoted() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //nb-double-text(n,FLOW-OUT|FLOW-IN)  ::= nb-double-multi-line(n)
    //nb-double-text(n,BLOCK-KEY|FLOW-KEY) ::= nb-double-one-line
    //(D1 collapse of the four parameterized instances.) Dispatcher: pushes
    //the context's body class; pops when it completes.
    class qor_pp_module_interface(QOR_YAML) nb_double_text final : public ParserState
    {
    public:
        nb_double_text(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text);
        virtual ~nb_double_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //nb-double-one-line ::= nb-double-char*
    //Consumer: one greedy double-quoted character run (whitespace included,
    //no line breaks: nb-json excludes them, so a break ends the run and the
    //caller's closing-quote check errors for key contexts).
    class qor_pp_module_interface(QOR_YAML) nb_double_one_line final : public ParserState
    {
    public:
        nb_double_one_line(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_double_one_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
        int m_state{0};
        int m_hexNeed{0};
        int m_hexGot{0};
        uint32_t m_hex{0};
    };

    //s-double-escaped(n) ::= s-white* c-escape b-non-content
    //                        l-empty(n,FLOW-IN)* s-flow-line-prefix(n)
    //Consumer: the escaped line break (line continuation): trailing inline
    //white, the backslash, one break, every following blank line, then the
    //n-space flow line prefix. Appends nothing to the text.
    class qor_pp_module_interface(QOR_YAML) s_double_escaped final : public ParserState
    {
    public:
        s_double_escaped(Parser* parser, YamlEnv* env, size_t n);
        virtual ~s_double_escaped() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
    };

    //s-double-break(n) ::= s-double-escaped(n) | s-flow-folded(n)
    //Consumer: one of the two break productions, chosen by lookahead. The
    //escaped branch contributes no text; the folded branch folds to one
    //space, or to one line feed per blank line past the first break.
    class qor_pp_module_interface(QOR_YAML) s_double_break final : public ParserState
    {
    public:
        s_double_break(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~s_double_break() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        int m_branch{0};
        size_t m_blanks{0};
        ref_of<ParserState>::type m_child;
    };

    //nb-ns-double-in-line ::= (s-white* ns-double-char)*
    //Consumer: one greedy in-line run: inline white is preserved verbatim
    //only when followed by another non-space character on the same line;
    //white that ends the run belongs to the break or end-of-text
    //productions and is left unconsumed.
    class qor_pp_module_interface(QOR_YAML) nb_ns_double_in_line final : public ParserState
    {
    public:
        nb_ns_double_in_line(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_ns_double_in_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
        int m_state{0};
        int m_hexNeed{0};
        int m_hexGot{0};
        uint32_t m_hex{0};
    };

    //s-double-next-line(n) ::= s-double-break(n)
    //   ( ns-double-char nb-ns-double-in-line
    //     ( s-double-next-line(n) | s-white* ) )?
    //Consumer: one break production, then - when a non-space character
    //follows - the next line's content; the right-recursive alternative is
    //taken by looping (same parameters, same accumulator) instead of
    //pushing another frame. Trailing s-white* at the end of the content is
    //preserved verbatim.
    class qor_pp_module_interface(QOR_YAML) s_double_next_line final : public ParserState
    {
    public:
        s_double_next_line(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~s_double_next_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        int m_state{0};
        int m_hexNeed{0};
        int m_hexGot{0};
        uint32_t m_hex{0};
        ref_of<ParserState>::type m_child;
    };

    //nb-double-multi-line(n) ::= nb-ns-double-in-line
    //                            ( s-double-next-line(n) | s-white* )
    //Consumer: the first line's content run, then either the next-line
    //chain or the terminating inline white run (preserved verbatim).
    class qor_pp_module_interface(QOR_YAML) nb_double_multi_line final : public ParserState
    {
    public:
        nb_double_multi_line(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~nb_double_multi_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        int m_state{0};
        int m_hexNeed{0};
        int m_hexGot{0};
        uint32_t m_hex{0};
        ref_of<ParserState>::type m_child;
    };

    //c-quoted-quote ::= "''"
    //Consumer: the doubled single quote; appends one quote character to the
    //accumulator. (Grammar line 782; part of the single-quoted chains in
    //the next part, landed here with the shared quoted-text machinery.)
    class qor_pp_module_interface(QOR_YAML) c_quoted_quote final : public ParserState
    {
    public:
        c_quoted_quote(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~c_quoted_quote() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
    };

    //Single-quoted scalar chains, grammar section 7 (yaml_grammar.md lines
    //782-846). The doubled quote (c-quoted-quote, landed above) is the only
    //escape; line folding is the plain s-flow-folded branch only - there is
    //no escaped-break production for single-quoted text.

    //nb-single-char ::= c-quoted-quote | (nb-json - c-single-quote)
    //Consumer: exactly one single-quoted character; a doubled quote appends
    //one quote character. No match when the front item starts none.
    class qor_pp_module_interface(QOR_YAML) nb_single_char final : public ParserState
    {
    public:
        nb_single_char(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_single_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
    };

    //ns-single-char ::= nb-single-char - s-white
    //Consumer: exactly one non-whitespace single-quoted character.
    class qor_pp_module_interface(QOR_YAML) ns_single_char final : public ParserState
    {
    public:
        ns_single_char(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~ns_single_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
    };

    //c-single-quoted(n,c) ::= c-single-quote nb-single-text(n,c) c-single-quote
    //Consumer: the open quote, the body (one-line for the key contexts,
    //multi-line otherwise), the closing quote; the accumulated text becomes
    //a string value applied through the env (D8) onto the parent-pushed
    //slot, which is not popped (D4). Unclosed at EOS latches an error (D7).
    class qor_pp_module_interface(QOR_YAML) c_single_quoted final : public ParserState
    {
    public:
        c_single_quoted(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_single_quoted() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //nb-single-text(FLOW-OUT|FLOW-IN) ::= nb-single-multi-line(n)
    //nb-single-text(BLOCK-KEY|FLOW-KEY) ::= nb-single-one-line (D1 collapse)
    //Dispatcher: pushes the context's body class; pops when it completes.
    class qor_pp_module_interface(QOR_YAML) nb_single_text final : public ParserState
    {
    public:
        nb_single_text(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text);
        virtual ~nb_single_text() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //nb-single-one-line ::= nb-single-char*
    //Consumer: one greedy single-quoted character run (no line breaks).
    class qor_pp_module_interface(QOR_YAML) nb_single_one_line final : public ParserState
    {
    public:
        nb_single_one_line(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_single_one_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
    };

    //nb-ns-single-in-line ::= (s-white* ns-single-char)*
    //Consumer: one greedy in-line run; white that ends the run is left for
    //the fold or end-of-text productions.
    class qor_pp_module_interface(QOR_YAML) nb_ns_single_in_line final : public ParserState
    {
    public:
        nb_ns_single_in_line(Parser* parser, YamlEnv* env, std::string* text);
        virtual ~nb_ns_single_in_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        std::string* m_text;
    };

    //s-single-next-line(n) ::= s-flow-folded(n)
    //   ( ns-single-char nb-ns-single-in-line
    //     ( s-single-next-line(n) | s-white* ) )?
    //Consumer: one fold (one space, or one line feed per blank line past
    //the first break), then - when a non-space character follows - the
    //next line's content; the right-recursive alternative is taken by
    //looping. Trailing s-white* is preserved verbatim.
    class qor_pp_module_interface(QOR_YAML) s_single_next_line final : public ParserState
    {
    public:
        s_single_next_line(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~s_single_next_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        size_t m_blanks{0};
        ref_of<ParserState>::type m_child;
    };

    //nb-single-multi-line(n) ::= nb-ns-single-in-line
    //                            ( s-single-next-line(n) | s-white* )
    //Consumer: the first line's content run, then either the next-line
    //chain or the terminating inline white run (preserved verbatim).
    class qor_pp_module_interface(QOR_YAML) nb_single_multi_line final : public ParserState
    {
    public:
        nb_single_multi_line(Parser* parser, YamlEnv* env, size_t n, std::string* text);
        virtual ~nb_single_multi_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        std::string* m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //e-scalar ::= ""
    //The empty scalar: attaches a null model value through the
    //parent-pushed slot (applying any pending property, D8).
    class qor_pp_module_interface(QOR_YAML) e_scalar final : public ParserState
    {
    public:
        e_scalar(Parser* parser, YamlEnv* env);
        virtual ~e_scalar() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //e-node ::= e-scalar
    //Consumer: pushes the empty scalar; pops when it completes.
    class qor_pp_module_interface(QOR_YAML) e_node final : public ParserState
    {
    public:
        e_node(Parser* parser, YamlEnv* env);
        virtual ~e_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //Plain scalar chains, grammar section 7 (yaml_grammar.md lines 849-930).
    //A plain scalar has no terminator token: it ends where the next item
    //stops being an ns-plain-char under the context flag (flow indicators
    //are forbidden in FLOW-IN/FLOW-KEY; ':' + space and a space-then-'#' end
    //it in every context). Beside the shared text-accumulator pointer the
    //chain threads a prev-was-ns-char flag: it is the lookbehind that lets
    //the ns-plain-char production fold a '#' into the text (only when the
    //immediately preceding committed code point was an ns-char) and keeps a
    //bare '#' a comment. At finish ns-plain resolves the text through the
    //env's core-schema scalar resolution (null/true/false/int/float, else
    //string) before attaching it through the parent-pushed slot (D4/D8); the
    //slot is not popped. Unlike the quoted chains the multi-line form never
    //commits a fold it cannot prove is followed by a continuation
    //ns-plain-char: a trailing break or blank-line run that is not part of
    //the scalar belongs to the parent's s-separate production, not here.

    //ns-plain-first(c) ::= (ns-char - c-indicator)
    //                    | ((c-mapping-key | c-mapping-value | c-sequence-entry)
    //                       [lookahead = ns-plain-safe(c)])
    //Consumer: exactly one first plain character, appended to the text;
    //sets *prevNs true only for the ns-char branch (an indicator start is
    //not an ns-char). Pops on match; latches when the front item starts no
    //ns-plain-first.
    class qor_pp_module_interface(QOR_YAML) ns_plain_first final : public ParserState
    {
    public:
        ns_plain_first(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs);
        virtual ~ns_plain_first() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        std::string* m_text;
        bool* m_prevNs;
    };

    //ns-plain-safe-out ::= ns-char
    //One-item lookahead guard: verifies the front item is an ns-char and
    //pops without committing; latches when it is not.
    class qor_pp_module_interface(QOR_YAML) ns_plain_safe_out final : public ParserState
    {
    public:
        ns_plain_safe_out(Parser* parser, YamlEnv* env);
        virtual ~ns_plain_safe_out() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-plain-safe-in ::= ns-char - c-flow-indicator
    //One-item lookahead guard as above, flow indicators excluded.
    class qor_pp_module_interface(QOR_YAML) ns_plain_safe_in final : public ParserState
    {
    public:
        ns_plain_safe_in(Parser* parser, YamlEnv* env);
        virtual ~ns_plain_safe_in() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-plain-safe(FLOW-OUT|BLOCK-KEY) ::= ns-plain-safe-out
    //ns-plain-safe(FLOW-IN|FLOW-KEY)  ::= ns-plain-safe-in (D1 collapse)
    //Dispatcher: pushes the context's safe predicate; pops when it pops.
    class qor_pp_module_interface(QOR_YAML) ns_plain_safe final : public ParserState
    {
    public:
        ns_plain_safe(Parser* parser, YamlEnv* env, EContext ctx);
        virtual ~ns_plain_safe() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-plain-char(c) ::= (ns-plain-safe(c) - c-mapping-value - c-comment)
    //                   | ([lookbehind = ns-char] c-comment)
    //                   | (c-mapping-value [lookahead = ns-plain-safe(c)])
    //Consumer: one plain character. ':' is consumed only when a safe
    //character follows (a mapping-value colon otherwise ends the scalar);
    //'#' is consumed only when the previous committed character was an
    //ns-char (*prevNs). Updates *prevNs to whether the consumed code point
    //is an ns-char. Pops on match; latches when the front item starts none.
    class qor_pp_module_interface(QOR_YAML) ns_plain_char final : public ParserState
    {
    public:
        ns_plain_char(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs);
        virtual ~ns_plain_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        std::string* m_text;
        bool* m_prevNs;
    };

    //nb-ns-plain-in-line(c) ::= (s-white* ns-plain-char(c))*
    //Consumer: one greedy in-line plain run; an s-white run is consumed
    //verbatim only when another ns-plain-char follows on the same line,
    //otherwise it is left for the fold or the parent's separator. Pops when
    //the run is complete.
    class qor_pp_module_interface(QOR_YAML) nb_ns_plain_in_line final : public ParserState
    {
    public:
        nb_ns_plain_in_line(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs);
        virtual ~nb_ns_plain_in_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        std::string* m_text;
        bool* m_prevNs;
    };

    //ns-plain-one-line(c) ::= ns-plain-first(c) nb-ns-plain-in-line(c)
    //Consumer: the first character then one in-line run; pops when both are
    //complete. The key contexts use this form (no continuation lines).
    class qor_pp_module_interface(QOR_YAML) ns_plain_one_line final : public ParserState
    {
    public:
        ns_plain_one_line(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs);
        virtual ~ns_plain_one_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        std::string* m_text;
        bool* m_prevNs;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //s-ns-plain-next-line(n,c) ::= s-flow-folded(n) ns-plain-char(c)
    //                              nb-ns-plain-in-line(c)
    //Consumer: one line fold (one space, or one line feed per blank line
    //past the first break), then the continuation line's mandatory first
    //plain character and its in-line run. Pushed by the multi-line
    //production only when a continuation character is provably present.
    class qor_pp_module_interface(QOR_YAML) s_ns_plain_next_line final : public ParserState
    {
    public:
        s_ns_plain_next_line(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text, bool* prevNs);
        virtual ~s_ns_plain_next_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string* m_text;
        bool* m_prevNs;
        int m_phase{0};
        size_t m_blanks{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-plain-multi-line(n,c) ::= ns-plain-one-line(c)
    //                             s-ns-plain-next-line(n,c)*
    //Consumer: the first line then every provably-continued following line;
    //the right-recursive star is taken by looping. Stops without consuming a
    //fold that has no continuation character.
    class qor_pp_module_interface(QOR_YAML) ns_plain_multi_line final : public ParserState
    {
    public:
        ns_plain_multi_line(Parser* parser, YamlEnv* env, size_t n, EContext ctx, std::string* text, bool* prevNs);
        virtual ~ns_plain_multi_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string* m_text;
        bool* m_prevNs;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-plain(n,FLOW-OUT|FLOW-IN)  ::= ns-plain-multi-line(n,c)
    //ns-plain(n,BLOCK-KEY|FLOW-KEY) ::= ns-plain-one-line(c) (D1 collapse)
    //Consumer: the body for the context, then the core-schema scalar
    //resolution and attach through the parent-pushed slot (D4), applying the
    //env's pending property (anchor/tag, D8); the slot is not popped.
    class qor_pp_module_interface(QOR_YAML) ns_plain final : public ParserState
    {
    public:
        ns_plain(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_plain() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string m_text;
        bool m_prevNs{false};
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED
