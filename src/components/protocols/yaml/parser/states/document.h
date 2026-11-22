// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT

#include "block_collections.h"

namespace qor { namespace protocols { namespace yaml {

    //Document stream productions, grammar section 9
    //(yaml_grammar.md lines 1491-1574): the multi-document stream, its
    //prefix/suffix chrome, the directive/bare/explicit document forms and
    //the c-forbidden marker guard. Driven by the root value state.
    //
    //Stream shape: the root state pushes this cluster; l_yaml_stream itself
    //pushes one RootDoc slot per document and pops it when the document
    //child completes, so the completed document's node lands in
    //YamlEnv::m_lastDoc and the stream emits it as a DocumentNode on the
    //parser's node stack: one node per document, every document reaching
    //the reader. Node children attach through that slot exactly as the
    //block-collection frames attach through theirs (D4).
    //
    //The s-l+block-node(-1,BLOCK-IN) dispatcher inside l-bare-document is
    //absorbed inline (as in section 8): the dispatch probes reuse the
    //landed section-6/7/8 classes - s_l_comments, s_separate,
    //c_b_block_header, l_literal_content, l_folded_content, ns_flow_node,
    //e_node, ns_l_compact_sequence, ns_l_compact_mapping - and a document
    //marker line at the front always ENDS the document (returning the
    //marker to the stream loop) rather than being consumed as content.

    //l-document-prefix ::= c-byte-order-mark? l-comment*
    //Consumer: one optional BOM then the blank/comment-line loop (the env's
    //SkipBlankLines covers l-comment* including trailing s-white); stops at
    //a content column or EOS, consuming nothing there. Ends in one pass.
    class qor_pp_module_interface(QOR_YAML) l_document_prefix final : public ParserState
    {
    public:
        l_document_prefix(Parser* parser, YamlEnv* env);
        virtual ~l_document_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
    };

    //c-directives-end ::= "---" (exactly three: a fourth char is not part
    //of the marker; with the grammar's ws/b-char/EOS lookahead the marker
    //shape is strict, D7)
    //Consumer: the three '-' at the view front, their lookahead enforced;
    //latches when the front is not a directives-end marker.
    class qor_pp_module_interface(QOR_YAML) c_directives_end final : public ParserState
    {
    public:
        c_directives_end(Parser* parser, YamlEnv* env);
        virtual ~c_directives_end() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-document-end ::= "..." (not followed by a non-ws char)
    //Consumer: the three '.' at the view front with the ws/EOS lookahead;
    //latches otherwise.
    class qor_pp_module_interface(QOR_YAML) c_document_end final : public ParserState
    {
    public:
        c_document_end(Parser* parser, YamlEnv* env);
        virtual ~c_document_end() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //l-document-suffix ::= c-document-end s-l-comments
    //Consumer: the '...' marker then the trailing comment/break loop.
    class qor_pp_module_interface(QOR_YAML) l_document_suffix final : public ParserState
    {
    public:
        l_document_suffix(Parser* parser, YamlEnv* env);
        virtual ~l_document_suffix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-forbidden ::= <start-of-line> (c-directives-end | c-document-end)
    //   (b-char | s-white | <end-of-input>)
    //Guard: called at a content-line start inside node content; latches
    //(D7) when a complete document marker sits there - content may never
    //run across a marker line. The stream/document classes themselves
    //END at markers instead (the boundary is legal between documents).
    class qor_pp_module_interface(QOR_YAML) c_forbidden final : public ParserState
    {
    public:
        c_forbidden(Parser* parser, YamlEnv* env);
        virtual ~c_forbidden() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //l-bare-document ::= s-l+block-node(-1,BLOCK-IN) excluding
    //c-forbidden content
    //Document node: called at a content-line start (after l-document-
    //prefix or the explicit document's s-separate). The absorbed
    //s-l+block-node machine dispatches by bounded lookahead (D2): a
    //marker line or EOS gives the empty node; '-' starts a block sequence
    //frame pinned to its column; the map-entry shape starts a block
    //mapping frame; '|'/ '>' start the block-scalar chain at the line's
    //column; anything else is the flow/properties/plain node. The node
    //attaches through the RootDoc slot the stream pushed; the class owns
    //no slot.
    class qor_pp_module_interface(QOR_YAML) l_bare_document final : public ParserState
    {
    public:
        l_bare_document(Parser* parser, YamlEnv* env);
        virtual ~l_bare_document() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        bool m_folded{false};
        size_t m_n{0};
        ref_of<ParserState>::type m_child;
    };

    //l-explicit-document ::= c-directives-end
    //   ( l-bare-document | (e-node s-l-comments) )
    //Consumer: the '---' marker, then s-separate(0,BLOCK-IN) as the
    //absorbed s-l+block-node's leading separator: the rest of the line
    //or the following content lines carry the document node, and a
    //marker/EOS right after the separator gives the empty node.
    class qor_pp_module_interface(QOR_YAML) l_explicit_document final : public ParserState
    {
    public:
        l_explicit_document(Parser* parser, YamlEnv* env);
        virtual ~l_explicit_document() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-directive-document ::= l-directive+ l-explicit-document
    //Loop: pushes l_directive while the front is '%'; then requires the
    //'---' marker (a document with directives but no explicit start
    //latches, D7) and continues as l-explicit-document.
    class qor_pp_module_interface(QOR_YAML) l_directive_document final : public ParserState
    {
    public:
        l_directive_document(Parser* parser, YamlEnv* env);
        virtual ~l_directive_document() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-any-document ::= l-directive-document | l-explicit-document
    //   | l-bare-document
    //Dispatcher: '%' plus a directive-name start selects the directive
    //document, a directives-end marker the explicit document, everything
    //else the bare document (D2). Pops when its child completes.
    class qor_pp_module_interface(QOR_YAML) l_any_document final : public ParserState
    {
    public:
        l_any_document(Parser* parser, YamlEnv* env);
        virtual ~l_any_document() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //l-yaml-stream ::= l-document-prefix* l-any-document?
    //   ( ( l-document-suffix+ l-document-prefix* l-any-document? )
    //   | c-byte-order-mark | l-comment | l-explicit-document )*
    //Stream frame (the root's own production): prefix, document (pushing
    //one RootDoc slot per document, popping it and emitting its
    //DocumentNode when the document completes), then the suffix/prefix/
    //document tail loop. A content line that starts no legal tail
    //production latches (D7: no second bare document without '...').
    //Ends at EOS having emitted one DocumentNode per document (the root
    //value state adds the null-document node when the stream is empty).
    class qor_pp_module_interface(QOR_YAML) l_yaml_stream final : public ParserState
    {
    public:
        l_yaml_stream(Parser* parser, YamlEnv* env);
        virtual ~l_yaml_stream() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        bool m_suffixed{false};
        //True while a document child pushed by this frame is running: only
        //the completion of that child pops its RootDoc slot and emits its
        //DocumentNode (phase 2 also resumes after the suffix loop, which
        //must not pop or emit).
        bool m_docPending{false};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT
