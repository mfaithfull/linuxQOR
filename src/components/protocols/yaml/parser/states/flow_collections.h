// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FLOW_COLLECTIONS
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FLOW_COLLECTIONS

#include <string>

#include "flow_quoted.h"
#include "tagprops.h"

namespace qor { namespace protocols { namespace yaml {

    //Flow alias, flow sequence, flow-mapping and content/node dispatcher
    //productions, grammar section 7 (yaml_grammar.md lines 689-1164). Part 1
    //of flow_collections.{h,cpp} carries the flow-pair productions (grammar
    //1064-1104) with the ns-flow-seq-entry ns-flow-pair branch; the
    //flow-mapping productions (grammar 964-1061) are part 2 below.
    //
    //Attachment model (D4): c-flow-sequence creates its Sequence model at
    //open and pushes ONE SeqItem slot holding it, reused across sibling
    //entries; each entry node attaches through that slot without popping.
    //The finish pops the slot it pushed, then attaches its own wrap to the
    //slot its parent pushed (never popping that one). The null-container
    //guard at finish creates the container if it was never opened, so the
    //empty collection wraps correctly.
    //
    //Pair plumbing (part 2): the pair-creating entry classes create the
    //model Pair and append it to the mapping at entry, capture the
    //completed key node through a throwaway MapPair slot (the capture
    //attach applies the key node's own pending anchor/tag, D8), then push
    //their own MapPair slot so the value node attaches into the stored pair
    //in place. ':' separation is strict: the grammar's ':' lookaheads are
    //enforced and a rejected indicator latches (D7).
    //
    //Alias nodes resolve through the env anchor table and attach the SAME
    //model node object (D8); an unknown anchor latches a grammar error
    //(D7). Dispatchers choose children by lookahead only (D2); the model
    //plumbing lives on the env (MakeValue/Wrap/anchor table/pending
    //property application).

    //c-ns-alias-node ::= c-alias ns-anchor-name
    //Consumer: '*' and the anchor name (the env's incremental alias reader);
    //the resolved model node - the SAME object the anchor registered (D8) -
    //attaches through the parent-pushed slot, which is not popped (D4). An
    //unknown anchor latches a grammar error (D7).
    class qor_pp_module_interface(QOR_YAML) c_ns_alias_node final : public ParserState
    {
    public:
        c_ns_alias_node(Parser* parser, YamlEnv* env);
        virtual ~c_ns_alias_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //in-flow(n,FLOW-OUT)  ::= ns-s-flow-seq-entries(n,FLOW-IN)
    //in-flow(n,FLOW-IN)   ::= ns-s-flow-seq-entries(n,FLOW-IN)
    //in-flow(n,BLOCK-KEY) ::= ns-s-flow-seq-entries(n,FLOW-KEY)
    //in-flow(n,FLOW-KEY)  ::= ns-s-flow-seq-entries(n,FLOW-KEY)
    //(D1 collapse of the four instances.) Dispatcher: pushes the context's
    //entries production with the grammar's inner context; pops when it
    //completes.
    class qor_pp_module_interface(QOR_YAML) in_flow final : public ParserState
    {
    public:
        in_flow(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~in_flow() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-flow-sequence(n,c) ::= c-sequence-start s-separate(n,c)? in-flow(n,c)?
    //                       c-sequence-end
    //Consumer: '[', the optional line-crossing separator, the optional
    //entries (taken unless the close or EOS follows), then ']'. The
    //Sequence model and its one reused SeqItem slot are pushed at open; the
    //finish pops that slot and attaches Wrap(seq) through the slot the
    //parent pushed, creating the container first when it was never opened
    //(null-container guard). Unclosed flow at EOS latches a grammar error
    //(D7).
    class qor_pp_module_interface(QOR_YAML) c_flow_sequence final : public ParserState
    {
    public:
        c_flow_sequence(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_flow_sequence() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Sequence>::type m_seq;
        //Properties c-ns-properties landed in front of the '[': captured at
        //open so the entries cannot consume them through AttachCompleted,
        //restored on the env at finish so the wrap's attach applies them to
        //the collection node (D8).
        std::string m_pendingTag;
        std::string m_pendingAnchor;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-s-flow-seq-entries(n,c) ::= ns-flow-seq-entry(n,c) s-separate(n,c)?
    //   ( c-collect-entry s-separate(n,c)? ns-s-flow-seq-entries(n,c)? )?
    //Consumer: the entry chain: one entry, the optional separator, then
    //after each ',' the optional separator and - unless the sequence close
    //follows (trailing comma) - another entry, the right-recursive star
    //taken by looping. Pops at the close; anything else latches (D7).
    class qor_pp_module_interface(QOR_YAML) ns_s_flow_seq_entries final : public ParserState
    {
    public:
        ns_s_flow_seq_entries(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_s_flow_seq_entries() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-seq-entry(n,c) ::= ns-flow-pair(n,c) | ns-flow-node(n,c)
    //Dispatcher: pushes the entry production; pops when it completes. The
    //ns-flow-pair branch (grammar 1064, landed in part 3 of this file) is
    //chosen by the bounded lookahead scan; otherwise ns-flow-node (D2).
    class qor_pp_module_interface(QOR_YAML) ns_flow_seq_entry final : public ParserState
    {
    public:
        ns_flow_seq_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_seq_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-yaml-content(n,c) ::= ns-plain(n,c)
    //Consumer: pushes the plain scalar, which resolves and attaches its own
    //value (D8); pops when it completes.
    class qor_pp_module_interface(QOR_YAML) ns_flow_yaml_content final : public ParserState
    {
    public:
        ns_flow_yaml_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_yaml_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-flow-json-content(n,c) ::= c-flow-sequence(n,c) | c-flow-mapping(n,c)
    //                         | c-single-quoted(n,c) | c-double-quoted(n,c)
    //Dispatcher: one code-point lookahead selects the branch; anything else
    //latches (D7). The '{' branch takes c-flow-mapping (part 2 below).
    class qor_pp_module_interface(QOR_YAML) c_flow_json_content final : public ParserState
    {
    public:
        c_flow_json_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_flow_json_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-content(n,c) ::= ns-flow-yaml-content(n,c) | c-flow-json-content(n,c)
    //Dispatcher: a flow-start lookahead (sequence/mapping open, quote)
    //takes the JSON content; everything else takes the YAML (plain)
    //content, whose first-character predicate latches when that is the
    //wrong production (D7). EOS matches neither and latches.
    class qor_pp_module_interface(QOR_YAML) ns_flow_content final : public ParserState
    {
    public:
        ns_flow_content(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_content() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-yaml-node(n,c) ::= c-ns-alias-node | ns-flow-yaml-content(n,c)
    //   | ( c-ns-properties(n,c)
    //       ( (s-separate(n,c) ns-flow-yaml-content(n,c)) | e-scalar ) )
    //Dispatcher: '*' takes the alias, '!'/'&' take the properties (then the
    //separator plus content when a separator starts, otherwise the empty
    //scalar, which applies the pending property through the env, D8);
    //anything else takes the YAML content.
    class qor_pp_module_interface(QOR_YAML) ns_flow_yaml_node final : public ParserState
    {
    public:
        ns_flow_yaml_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_yaml_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-flow-json-node(n,c) ::= ( c-ns-properties(n,c) s-separate(n,c) )?
    //                        c-flow-json-content(n,c)
    //Dispatcher: '!'/'&' take the properties then the mandatory separator
    //(latching when none starts, D7); a flow-start takes the content
    //directly; anything else latches.
    class qor_pp_module_interface(QOR_YAML) c_flow_json_node final : public ParserState
    {
    public:
        c_flow_json_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_flow_json_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-node(n,c) ::= c-ns-alias-node | ns-flow-content(n,c)
    //   | ( c-ns-properties(n,c)
    //       ( (s-separate(n,c) ns-flow-content(n,c)) | e-scalar ) )
    //Dispatcher: '*' takes the alias, '!'/'&' take the properties (then
    //separator plus content, or the empty scalar), anything else takes the
    //content dispatcher, whose own lookahead routes flow-starts to the
    //JSON content (D2).
    class qor_pp_module_interface(QOR_YAML) ns_flow_node final : public ParserState
    {
    public:
        ns_flow_node(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_node() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //---- flow-mapping productions (grammar 964-1061), part 2 of this pair ----

    //c-flow-mapping(n,c) ::= c-mapping-start s-separate(n,c)?
    //   ns-s-flow-map-entries(n,in-flow(c))? c-mapping-end
    //Consumer: '{', the optional line-crossing separator, the optional
    //entries (taken unless the close or EOS follows, with the grammar's
    //in-flow(c) inner context), then '}'. The Mapping model exists from
    //open and the finish's wrap also covers the empty collection
    //(null-container guard); unlike the sequence this production pushes no
    //slot of its own: each entry pushes and pops its own MapPair slot.
    //Unclosed flow at EOS latches (D7).
    class qor_pp_module_interface(QOR_YAML) c_flow_mapping final : public ParserState
    {
    public:
        c_flow_mapping(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_flow_mapping() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        //Properties c-ns-properties landed in front of the '{': captured at
        //open so the entries cannot consume them through AttachCompleted,
        //restored on the env at finish so the wrap's attach applies them to
        //the collection node (D8).
        std::string m_pendingTag;
        std::string m_pendingAnchor;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-s-flow-map-entries(n,c) ::= ns-flow-map-entry(n,c) s-separate(n,c)?
    //   ( c-collect-entry s-separate(n,c)? ns-s-flow-map-entries(n,c)? )?
    //Consumer: the entry chain: one entry, the optional separator, then
    //after each ',' the optional separator and - unless the mapping close
    //follows (trailing comma) - another entry, the right-recursive star
    //taken by looping. Pops at the close; anything else latches (D7).
    class qor_pp_module_interface(QOR_YAML) ns_s_flow_map_entries final : public ParserState
    {
    public:
        ns_s_flow_map_entries(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_s_flow_map_entries() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-map-entry(n,c) ::= ( c-mapping-key s-separate(n,c)
    //   ns-flow-map-explicit-entry(n,c) ) | ns-flow-map-implicit-entry(n,c)
    //Dispatcher: '?' counts as a mapping key only when no non-white char
    //follows it; then the separator is mandatory and the explicit entry
    //follows. Otherwise the implicit entry handles it (a '?' glued to
    //content starts a plain scalar, whose own predicate latches when that
    //is the wrong production, D7).
    class qor_pp_module_interface(QOR_YAML) ns_flow_map_entry final : public ParserState
    {
    public:
        ns_flow_map_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_map_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-map-explicit-entry(n,c) ::= ns-flow-map-implicit-entry(n,c)
    //   | e-node e-node
    //Dispatcher: ',' or the mapping close ahead takes the e-node e-node
    //form (null key, null value); anything else takes the implicit entry.
    //The e-node pair creates its Pair through the entry chain's mapping.
    class qor_pp_module_interface(QOR_YAML) ns_flow_map_explicit_entry final : public ParserState
    {
    public:
        ns_flow_map_explicit_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_map_explicit_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-map-implicit-entry(n,c) ::= ns-flow-map-yaml-key-entry(n,c)
    //   | c-ns-flow-map-empty-key-entry(n,c) | c-ns-flow-map-json-key-entry(n,c)
    //Dispatcher: ':' ahead takes the empty-key entry; a flow-start takes
    //the JSON key entry; properties are scanned (bounded, no consumption)
    //past their tokens to see whether the content they prefix is a JSON
    //node or a YAML one (D2); anything else takes the YAML key entry.
    class qor_pp_module_interface(QOR_YAML) ns_flow_map_implicit_entry final : public ParserState
    {
    public:
        ns_flow_map_implicit_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_map_implicit_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-map-yaml-key-entry(n,c) ::= ns-flow-yaml-node(n,c)
    //   ( ( s-separate(n,c)? c-ns-flow-map-separate-value(n,c) ) | e-node )
    //Pair owner: creates the Pair (appended to the mapping), captures the
    //key node through a throwaway MapPair slot (D8 key properties), then
    //pushes its own MapPair slot and runs the value alternative - the
    //separate-value chain when ':' follows (after the optional separator),
    //otherwise the empty node.
    class qor_pp_module_interface(QOR_YAML) ns_flow_map_yaml_key_entry final : public ParserState
    {
    public:
        ns_flow_map_yaml_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_map_yaml_key_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-ns-flow-map-empty-key-entry(n,c) ::= e-node
    //   c-ns-flow-map-separate-value(n,c)
    //Pair owner: null key captured through the throwaway MapPair slot, then
    //the mandatory separate-value chain supplies the value.
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_map_empty_key_entry final : public ParserState
    {
    public:
        c_ns_flow_map_empty_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~c_ns_flow_map_empty_key_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-ns-flow-map-separate-value(n,c) ::= c-mapping-value
    //   [ lookahead != ns-plain-safe(c) ]
    //   ( ( s-separate(n,c) ns-flow-node(n,c) ) | e-node )
    //Consumer: ':' - rejected outright when the next char is ns-plain-safe
    //for the context (that ':' belongs to a plain scalar, D7) - then the
    //mandatory separator plus value node, or the empty node. The value node
    //attaches through the entry's MapPair slot; this production owns no
    //slot and pops none.
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_map_separate_value final : public ParserState
    {
    public:
        c_ns_flow_map_separate_value(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_ns_flow_map_separate_value() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-ns-flow-map-json-key-entry(n,c) ::= c-flow-json-node(n,c)
    //   ( ( s-separate(n,c)? c-ns-flow-map-adjacent-value(n,c) ) | e-node )
    //Pair owner: same plumbing as the YAML key entry; the JSON key node
    //resolves through the JSON content dispatcher, and ':' follows the
    //optional separator for the adjacent-value chain (JSON-style ':v' with
    //no separator is valid here, unlike the separate-value chain).
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_map_json_key_entry final : public ParserState
    {
    public:
        c_ns_flow_map_json_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~c_ns_flow_map_json_key_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-ns-flow-map-adjacent-value(n,c) ::= c-mapping-value
    //   ( ( s-separate(n,c)? ns-flow-node(n,c) ) | e-node )
    //Consumer: ':' (the JSON key form, no plain-safe lookahead), then the
    //optional separator plus value node unless the close or a collect entry
    //follows, in which case the empty node. No slot of its own.
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_map_adjacent_value final : public ParserState
    {
    public:
        c_ns_flow_map_adjacent_value(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_ns_flow_map_adjacent_value() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //---- flow-pair productions (grammar 1064-1104), part 3 of this pair ----

    //ns-flow-pair(n,c) ::= ( c-mapping-key s-separate(n,c)
    //   ns-flow-map-explicit-entry(n,c) ) | ns-flow-pair-entry(n,c)
    //Consumer/dispatcher: the single-pair flow mapping a flow sequence entry
    //takes (grammar 960). '?' counts as the c-mapping-key indicator only
    //when no non-white char follows it; then the separator is mandatory
    //before the reused ns-flow-map-explicit-entry production. Everything
    //else routes through the pair entry. The Mapping is created at entry,
    //receives its one pair from the branch, and the finish attaches
    //Wrap(map) through the slot the parent pushed - the enclosing
    //sequence's reused SeqItem slot - popping nothing of its own (D4).
    class qor_pp_module_interface(QOR_YAML) ns_flow_pair final : public ParserState
    {
    public:
        ns_flow_pair(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~ns_flow_pair() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-pair-entry(n,c) ::= ns-flow-pair-yaml-key-entry(n,c)
    //   | c-ns-flow-map-empty-key-entry(n,c) | c-ns-flow-pair-json-key-entry(n,c)
    //Dispatcher: the same bounded property-skipping lookahead as the flow
    //mapping implicit entry: ':' at the front takes the reused empty-key
    //production (D1), a JSON content start the JSON key entry, everything
    //else the YAML key entry. Pops when its child completes.
    class qor_pp_module_interface(QOR_YAML) ns_flow_pair_entry final : public ParserState
    {
    public:
        ns_flow_pair_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_pair_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-flow-pair-yaml-key-entry(n,c) ::= ns-s-implicit-yaml-key(FLOW-KEY)
    //   c-ns-flow-map-separate-value(n,c)
    //Pair owner: the part-2 plumbing on the pair's mapping: create the
    //Pair, capture the key node through a throwaway MapPair slot (the
    //capture applies the key node's pending anchor/tag, D8), push the
    //entry's own MapPair slot, then the reused separate-value chain
    //supplies the value; the pair production wraps the mapping.
    class qor_pp_module_interface(QOR_YAML) ns_flow_pair_yaml_key_entry final : public ParserState
    {
    public:
        ns_flow_pair_yaml_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~ns_flow_pair_yaml_key_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //c-ns-flow-pair-json-key-entry(n,c) ::= c-s-implicit-json-key(FLOW-KEY)
    //   c-ns-flow-map-adjacent-value(n,c)
    //Pair owner: same plumbing as the YAML key entry; the JSON key node
    //resolves through c-flow-json-node and the reused adjacent-value chain
    //takes the ':' with no plain-safe lookahead.
    class qor_pp_module_interface(QOR_YAML) c_ns_flow_pair_json_key_entry final : public ParserState
    {
    public:
        c_ns_flow_pair_json_key_entry(Parser* parser, YamlEnv* env, size_t n, EContext ctx,
            const ref_of<model::yaml::Mapping>::type& map);
        virtual ~c_ns_flow_pair_json_key_entry() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        ref_of<model::yaml::Mapping>::type m_map;
        ref_of<model::yaml::Pair>::type m_pair;
        ref_of<model::yaml::Pair>::type m_capture;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

    //ns-s-implicit-yaml-key(c) ::= ns-flow-yaml-node(0,c) s-separate-in-line?
    //   /* at most 1024 characters altogether */
    //Consumer: the key-context node (n = 0: no line-crossing separator
    //inside an implicit key), then the optional inline white run; the
    //committed total from entry enforces the 1024-character ceiling.
    class qor_pp_module_interface(QOR_YAML) ns_s_implicit_yaml_key final : public ParserState
    {
    public:
        ns_s_implicit_yaml_key(Parser* parser, YamlEnv* env, EContext ctx);
        virtual ~ns_s_implicit_yaml_key() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        int m_phase{0};
        size_t m_start{0};
        ref_of<ParserState>::type m_child;
    };

    //c-s-implicit-json-key(c) ::= c-flow-json-node(0,c) s-separate-in-line?
    //   /* at most 1024 characters altogether */
    //Consumer: the JSON key node (flow collection or quoted scalar, possibly
    //behind properties and their mandatory separator, per c-flow-json-node),
    //then the optional inline white run; same 1024-character ceiling.
    class qor_pp_module_interface(QOR_YAML) c_s_implicit_json_key final : public ParserState
    {
    public:
        c_s_implicit_json_key(Parser* parser, YamlEnv* env, EContext ctx);
        virtual ~c_s_implicit_json_key() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        int m_phase{0};
        size_t m_start{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_FLOW_COLLECTIONS
