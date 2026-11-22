// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_BLOCK_COLLECTIONS
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_BLOCK_COLLECTIONS

#include "block_scalars.h"
#include "flow_collections.h"
#include "flow_quoted.h"

namespace qor { namespace protocols { namespace yaml {

    //Block collection entry productions, grammar section 8
    //(yaml_grammar.md lines 1331-1490): block sequences, block mappings, the
    //explicit ?/: entries and the compact (same-line) forms. Dead-linked
    //until the document layer wires them (compile-gated).
    //
    //Frame semantics: every entry class owns one frame position (the column
    //n handed down by its parent). A block sequence frame pins its entries
    //to the first entry's column c1 and takes siblings while following
    //content lines sit at exactly c1; a following line at a lower column
    //closes the frame unconsumed for the parent to decide (this is what
    //makes a sequence at the parent key's own column legal in BLOCK-OUT
    //positions), and a deeper line after a completed entry latches (strict,
    //D7). l+block-sequence(n) and the seq-space(n,c) instances are absorbed
    //into seq-space/compact-sequence frame loops with the context threshold
    //D1-collapse (seq-space(n,BLOCK-OUT) accepts the first entry at column
    //n, BLOCK-IN only at n+1); l+block-mapping(n) is absorbed into the
    //compact-mapping frame loop (first entry on the current line, siblings
    //pinned to its column). The s-l+block-indented/s-l+block-node
    //dispatchers and the c-l+literal/c-l+folded entry chains (section 8's
    //non-collection productions) are absorbed inline into the entry/value
    //classes that use them, dispatching by bounded lookahead only (D2) and
    //reusing the landed section-6/7/9-prefix classes:
    //s_separate, s_l_comments, ns_flow_node, c_ns_properties,
    //c_b_block_header, l_literal_content, l_folded_content,
    //ns_s_implicit_yaml_key and c_s_implicit_json_key.
    //
    //Attachment model (D4, as in flow_collections): the sequence frames
    //create their Sequence at open and push ONE reused SeqItem slot for the
    //sibling entries; the finish pops that slot and attaches Wrap(seq)
    //through the slot the parent pushed. The mapping frames create the
    //Mapping at open, pass it to the entry chain, and attach Wrap(map) at
    //finish without pushing any slot of their own. Pair entries use the
    //same capture-slot plumbing as the flow-mapping entries (D8 key
    //properties). A frame never pops the slot its parent pushed.

    //c-l-block-seq-entry(n) ::= c-sequence-entry [lookahead != ns-char]
    //   s-l+block-indented(n,BLOCK-IN)
    //Consumer: '-' at column n (the parent frame consumed the s-indent),
    //then the absorbed s-l+block-indented machine: a same-line compact
    //sequence/mapping behind optional inline s-indent (branch 1), a
    //same-line block scalar, a same-line or following flow/properties node
    //(s-l+flow-in-block), a following block scalar, a following block
    //collection at column > n (seq-space(n,BLOCK-IN) / l+block-mapping(n)),
    //or the empty node when the following line sits at column <= n or is
    //absent. The item value attaches through the frame's reused SeqItem
    //slot; this class pushes and pops no slot. Ends at the start of the
    //next content line (every branch runs s-l-comments or the block-scalar
    //chomped tail last) or at EOS.
    class qor_pp_module_interface(QOR_YAML) c_l_block_seq_entry final : public ParserState
    {
    public:
        c_l_block_seq_entry(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_l_block_seq_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        int m_kind{0};       //probe result carried across a commit boundary
        size_t m_sp{0};      //inline s-indent run before the branch content
        bool m_folded{false};//block scalar branch: folded vs literal
        ref_of<ParserState>::type m_child;
    };

    //ns-l-compact-sequence(n) ::= c-l-block-seq-entry(n)
    //   (s-indent(n) c-l-block-seq-entry(n))*
    //Sequence frame: creates the Sequence and its one reused SeqItem slot
    //at open, then loops the entries pinned to column n; the frame ends on
    //EOS, a document marker, or a content line at column below n (closed
    //unconsumed for the parent), and latches on a deeper line (D7). The
    //finish pops its own slot and attaches Wrap(seq) through the parent's
    //slot (never popping it).
    class qor_pp_module_interface(QOR_YAML) ns_l_compact_sequence final : public ParserState
    {
    public:
        ns_l_compact_sequence(Parser* parser, YamlEnv* env, size_t n);
        virtual ~ns_l_compact_sequence() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        ref_of<model::yaml::Sequence>::type m_seq;
        //Properties landed in front of the frame (if any): captured at open
        //so the entries cannot consume them through AttachCompleted,
        //restored on the env at finish so the wrap's attach applies them to
        //the collection node (D8).
        std::string m_pendingTag;
        std::string m_pendingAnchor;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //seq-space(n,BLOCK-OUT) ::= l+block-sequence(n-1)
    //seq-space(n,BLOCK-IN)  ::= l+block-sequence(n) (D1 collapse)
    //Dispatcher/verifier: probes the content line at the current position,
    //requires the sequence-entry shape at a column at or above n (BLOCK-OUT)
    //or n+1 (BLOCK-IN), commits the line's s-indent run and pushes the
    //ns-l-compact-sequence frame pinned to that column; latches when the
    //probe contradicts the caller's dispatch (D7). Pops when the frame
    //completes.
    class qor_pp_module_interface(QOR_YAML) seq_space final : public ParserState
    {
    public:
        seq_space(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~seq_space() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-l-block-map-entry(n) ::= c-l-block-map-explicit-entry(n)
    //   | ns-l-block-map-implicit-entry(n)
    //Dispatcher: '?' followed by white/EOL selects the explicit entry,
    //everything else the implicit entry (D2). Pops when its child
    //completes. The mapping the entry's pair appends to is the frame
    //ref the compact-mapping loop passes in.
    class qor_pp_module_interface(QOR_YAML) ns_l_block_map_entry final : public ParserState
    {
    public:
        ns_l_block_map_entry(Parser* parser, YamlEnv* env, size_t n,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_l_block_map_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-l-block-map-explicit-entry(n) ::= c-l-block-map-explicit-key(n)
    //   (l-block-map-explicit-value(n) | e-node)
    //Pair owner: the flow-mapping entry plumbing on the frame's mapping:
    //create the Pair, capture the key node through a throwaway MapPair
    //slot (D8 key properties), push the entry's own MapPair slot, then the
    //explicit value production when a ':' at column n starts the following
    //line, otherwise the empty node. Ends at the start of the next content
    //line or EOS.
    class qor_pp_module_interface(QOR_YAML) c_l_block_map_explicit_entry final : public ParserState
    {
    public:
        c_l_block_map_explicit_entry(Parser* parser, YamlEnv* env, size_t n,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~c_l_block_map_explicit_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        ref_of<model::yaml::Mapping>::type m_map;
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-l-block-map-explicit-key(n) ::= c-mapping-key
    //   [lookahead != ns-char] s-l+block-indented(n,BLOCK-OUT)
    //Consumer: '?' at column n then the absorbed s-l+block-indented machine
    //in the BLOCK-OUT context (following collections at column >= n for
    //sequences, >= n+1 for mappings). The key node attaches through the
    //capture slot the entry pushed; no slot is owned or popped here.
    class qor_pp_module_interface(QOR_YAML) c_l_block_map_explicit_key final : public ParserState
    {
    public:
        c_l_block_map_explicit_key(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_l_block_map_explicit_key() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        int m_kind{0};
        size_t m_sp{0};
        bool m_folded{false};
        ref_of<ParserState>::type m_child;
    };

    //l-block-map-explicit-value(n) ::= s-indent(n) c-mapping-value
    //   s-l+block-indented(n,BLOCK-OUT)
    //Consumer: the ':' at column n (the entry consumed that line's
    //s-indent after proving the shape), then the absorbed BLOCK-OUT
    //s-l+block-indented machine. The value node attaches through the
    //entry's MapPair slot; no slot owned here.
    class qor_pp_module_interface(QOR_YAML) l_block_map_explicit_value final : public ParserState
    {
    public:
        l_block_map_explicit_value(Parser* parser, YamlEnv* env, size_t n);
        virtual ~l_block_map_explicit_value() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        int m_kind{0};
        size_t m_sp{0};
        bool m_folded{false};
        ref_of<ParserState>::type m_child;
    };

    //ns-l-block-map-implicit-entry(n) ::=
    //   (ns-s-block-map-implicit-key | e-node) c-l-block-map-implicit-value(n)
    //Pair owner: same capture-slot plumbing as the explicit entry; the
    //leading ':' + white/EOL selects the e-node key form, everything else
    //pushes the implicit-key dispatcher.
    class qor_pp_module_interface(QOR_YAML) ns_l_block_map_implicit_entry final : public ParserState
    {
    public:
        ns_l_block_map_implicit_entry(Parser* parser, YamlEnv* env, size_t n,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_l_block_map_implicit_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        ref_of<model::yaml::Mapping>::type m_map;
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-s-block-map-implicit-key ::= c-s-implicit-json-key(BLOCK-KEY)
    //   | ns-s-implicit-yaml-key(BLOCK-KEY)
    //Dispatcher: the bounded property-skipping JSON/YAML selector (as in
    //the flow implicit entries, D2); the key node attaches through the
    //capture slot the entry pushed.
    class qor_pp_module_interface(QOR_YAML) ns_s_block_map_implicit_key final : public ParserState
    {
    public:
        ns_s_block_map_implicit_key(Parser* parser, YamlEnv* env);
        virtual ~ns_s_block_map_implicit_key() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-l-block-map-implicit-value(n) ::= c-mapping-value
    //   [lookahead != ns-char] (s-l+block-node(n,BLOCK-OUT)
    //                           | (e-node s-l-comments))
    //Consumer: ':' at column n following the implicit key, then the
    //absorbed s-l+block-node machine (no same-line compact branch: the
    //grammar's compact forms belong to the sequence entry's
    //s-l+block-indented): same-line block scalar or flow/properties node,
    //following block scalar, following block collection at column >= n for
    //sequences (seq-space(n,BLOCK-OUT) - the legal same-column block
    //sequence) and >= n+1 for mappings, or the empty node. The value
    //attaches through the entry's MapPair slot.
    class qor_pp_module_interface(QOR_YAML) c_l_block_map_implicit_value final : public ParserState
    {
    public:
        c_l_block_map_implicit_value(Parser* parser, YamlEnv* env, size_t n);
        virtual ~c_l_block_map_implicit_value() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        int m_phase{0};
        int m_kind{0};
        size_t m_sp{0};
        bool m_folded{false};
        ref_of<ParserState>::type m_child;
    };

    //ns-l-compact-mapping(n) ::= ns-l-block-map-entry(n)
    //   (s-indent(n) ns-l-block-map-entry(n))*
    //Mapping frame: creates the Mapping at open and loops the entries
    //pinned to column n; the frame ends on EOS, a document marker, or a
    //content line at or below n that starts no map entry (closed
    //unconsumed), and latches on a deeper line (D7). The finish attaches
    //Wrap(map) through the slot the parent pushed (no slot owned).
    class qor_pp_module_interface(QOR_YAML) ns_l_compact_mapping final : public ParserState
    {
    public:
        ns_l_compact_mapping(Parser* parser, YamlEnv* env, size_t n);
        virtual ~ns_l_compact_mapping() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        ref_of<model::yaml::Mapping>::type m_map;
        //Properties landed in front of the frame (if any): captured at open
        //so the entries cannot consume them through AttachCompleted,
        //restored on the env at finish so the wrap's attach applies them to
        //the collection node (D8).
        std::string m_pendingTag;
        std::string m_pendingAnchor;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_BLOCK_COLLECTIONS
