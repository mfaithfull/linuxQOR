// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_TAGPROPS
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_TAGPROPS

#include "foundational.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-anchor-char ::= ns-char - c-flow-indicator
    //Consumer: exactly one anchor character.
    class qor_pp_module_interface(QOR_YAML) ns_anchor_char final : public ParserState
    {
    public:
        ns_anchor_char(Parser* parser, YamlEnv* env);
        virtual ~ns_anchor_char() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-anchor-name ::= ns-anchor-char+
    //Consumer: one greedy anchor-name run.
    class qor_pp_module_interface(QOR_YAML) ns_anchor_name final : public ParserState
    {
    public:
        ns_anchor_name(Parser* parser, YamlEnv* env);
        virtual ~ns_anchor_name() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-ns-anchor-property ::= c-anchor ns-anchor-name
    //Consumer: '&' plus the name run; the name lands in the env pending
    //property slot (m_props.m_anchor), applied later by node classes.
    class qor_pp_module_interface(QOR_YAML) c_ns_anchor_property final : public ParserState
    {
    public:
        c_ns_anchor_property(Parser* parser, YamlEnv* env);
        virtual ~c_ns_anchor_property() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-non-specific-tag ::= '!'
    //Consumer: a lone '!'; the env pending tag becomes "!".
    class qor_pp_module_interface(QOR_YAML) c_non_specific_tag final : public ParserState
    {
    public:
        c_non_specific_tag(Parser* parser, YamlEnv* env);
        virtual ~c_non_specific_tag() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-verbatim-tag ::= "!<" ns-uri-char+ '>'
    //Consumer: the whole verbatim tag; the env pending tag becomes the URI.
    class qor_pp_module_interface(QOR_YAML) c_verbatim_tag final : public ParserState
    {
    public:
        c_verbatim_tag(Parser* parser, YamlEnv* env);
        virtual ~c_verbatim_tag() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-ns-shorthand-tag ::= c-tag-handle ns-tag-char+
    //Consumer: handle plus suffix; the handle resolves through the env
    //tag-handle table ('!' local form, "!!" core schema tag:yaml.org,2002:,
    //named handles looked up; an unregistered named handle latches a grammar
    //error). The resolved tag lands in the env pending tag slot.
    class qor_pp_module_interface(QOR_YAML) c_ns_shorthand_tag final : public ParserState
    {
    public:
        c_ns_shorthand_tag(Parser* parser, YamlEnv* env);
        virtual ~c_ns_shorthand_tag() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-ns-tag-property ::= c-verbatim-tag | c-ns-shorthand-tag
    //c-non-specific-tag
    //Consumer: one tag property by dispatch; resolved tag lands in the env
    //pending tag slot.
    class qor_pp_module_interface(QOR_YAML) c_ns_tag_property final : public ParserState
    {
    public:
        c_ns_tag_property(Parser* parser, YamlEnv* env);
        virtual ~c_ns_tag_property() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-ns-properties(n,c) ::= (c-ns-tag-property
    //                           (s-separate(n,c) c-ns-anchor-property)?)
    //                        | (c-ns-anchor-property
    //                           (s-separate(n,c) c-ns-tag-property)?)
    //Consumer: one or both properties in either order; the optional second
    //property is taken only when a s-separate to a property start exists
    //(the separator and both properties commit as one unit). Results land
    //in the env pending properties (m_props.m_tag / m_props.m_anchor);
    //nothing is attached here.
    class qor_pp_module_interface(QOR_YAML) c_ns_properties final : public ParserState
    {
    public:
        c_ns_properties(Parser* parser, YamlEnv* env, size_t n, EContext ctx);
        virtual ~c_ns_properties() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_TAGPROPS
