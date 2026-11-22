// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES

#include "foundational.h"

namespace qor { namespace protocols { namespace yaml {

    //l-directive ::= c-directive (ns-yaml-directive | ns-tag-directive
    //ns-reserved-directive) s-l-comments
    //Consumer: '%' then the branch chosen by the directive name (YAML/TAG
    //names demand their branch, any other name is reserved), then the
    //trailing comment/blank lines of s-l-comments.
    class qor_pp_module_interface(QOR_YAML) l_directive final : public ParserState
    {
    public:
        l_directive(Parser* parser, YamlEnv* env);
        virtual ~l_directive() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_phase{0};
        int m_kind{-1};        //0 YAML, 1 TAG, 2 reserved
    };

    //ns-reserved-directive ::= ns-directive-name
    //(s-separate-in-line ns-directive-parameter)*
    //Consumer: the name run plus every following parameter chain on the
    //directive-content part of the line; '%' and comments belong to the
    //caller.
    class qor_pp_module_interface(QOR_YAML) ns_reserved_directive final : public ParserState
    {
    public:
        ns_reserved_directive(Parser* parser, YamlEnv* env);
        virtual ~ns_reserved_directive() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-directive-name ::= ns-char+
    //Consumer: one greedy ns-char run.
    class qor_pp_module_interface(QOR_YAML) ns_directive_name final : public ParserState
    {
    public:
        ns_directive_name(Parser* parser, YamlEnv* env);
        virtual ~ns_directive_name() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-directive-parameter ::= ns-char+
    //Consumer: one greedy ns-char run.
    class qor_pp_module_interface(QOR_YAML) ns_directive_parameter final : public ParserState
    {
    public:
        ns_directive_parameter(Parser* parser, YamlEnv* env);
        virtual ~ns_directive_parameter() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-yaml-directive ::= "YAML" s-separate-in-line ns-yaml-version
    //Consumer: the whole version directive; 1.x-with-warning acceptance per
    //the tolerance note in directives.cpp, storing major/minor in YamlEnv.
    class qor_pp_module_interface(QOR_YAML) ns_yaml_directive final : public ParserState
    {
    public:
        ns_yaml_directive(Parser* parser, YamlEnv* env);
        virtual ~ns_yaml_directive() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-yaml-version ::= ns-dec-digit+ '.' ns-dec-digit+
    //Consumer: the dotted version run; parses into the members, no
    //validity judgement (the owning directive decides).
    class qor_pp_module_interface(QOR_YAML) ns_yaml_version final : public ParserState
    {
    public:
        ns_yaml_version(Parser* parser, YamlEnv* env);
        virtual ~ns_yaml_version() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        size_t m_major{0};
        size_t m_minor{0};
    };

    //ns-tag-directive ::= "TAG" s-separate-in-line c-tag-handle
    //s-separate-in-line ns-tag-prefix
    //Consumer: the whole tag directive; the handle and prefix are stored
    //through YamlEnv::AddTagHandle (storage consulted by shorthand
    //resolution, D8). Named-handle scans stop at '!' per the tag-handle
    //restriction on ns-uri-char.
    class qor_pp_module_interface(QOR_YAML) ns_tag_directive final : public ParserState
    {
    public:
        ns_tag_directive(Parser* parser, YamlEnv* env);
        virtual ~ns_tag_directive() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-tag-handle ::= c-named-tag-handle | c-secondary-tag-handle
    //c-primary-tag-handle
    //Consumer: one tag handle; alternatives tried in grammar order.
    class qor_pp_module_interface(QOR_YAML) c_tag_handle final : public ParserState
    {
    public:
        c_tag_handle(Parser* parser, YamlEnv* env);
        virtual ~c_tag_handle() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        int m_kind{-1};        //0 named, 1 secondary, 2 primary
    };

    //c-primary-tag-handle ::= '!'
    //Consumer: a lone '!'.
    class qor_pp_module_interface(QOR_YAML) c_primary_tag_handle final : public ParserState
    {
    public:
        c_primary_tag_handle(Parser* parser, YamlEnv* env);
        virtual ~c_primary_tag_handle() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-secondary-tag-handle ::= "!!"
    //Consumer: the '!!' pair.
    class qor_pp_module_interface(QOR_YAML) c_secondary_tag_handle final : public ParserState
    {
    public:
        c_secondary_tag_handle(Parser* parser, YamlEnv* env);
        virtual ~c_secondary_tag_handle() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-named-tag-handle ::= c-tag ns-word-char+ c-tag
    //Consumer: '!' name '!' (name is ns-word-char+, not uri chars).
    class qor_pp_module_interface(QOR_YAML) c_named_tag_handle final : public ParserState
    {
    public:
        c_named_tag_handle(Parser* parser, YamlEnv* env);
        virtual ~c_named_tag_handle() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-tag-prefix ::= c-ns-local-tag-prefix | ns-global-tag-prefix
    //Consumer: '!'-led local form, else ns-tag-char-led global form.
    class qor_pp_module_interface(QOR_YAML) ns_tag_prefix final : public ParserState
    {
    public:
        ns_tag_prefix(Parser* parser, YamlEnv* env);
        virtual ~ns_tag_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //c-ns-local-tag-prefix ::= c-tag ns-uri-char*
    //Consumer: '!' then a greedy (possibly empty) ns-uri-char run.
    class qor_pp_module_interface(QOR_YAML) c_ns_local_tag_prefix final : public ParserState
    {
    public:
        c_ns_local_tag_prefix(Parser* parser, YamlEnv* env);
        virtual ~c_ns_local_tag_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

    //ns-global-tag-prefix ::= ns-tag-char ns-uri-char*
    //Consumer: one ns-tag-char then a greedy (possibly empty) ns-uri-char
    //run.
    class qor_pp_module_interface(QOR_YAML) ns_global_tag_prefix final : public ParserState
    {
    public:
        ns_global_tag_prefix(Parser* parser, YamlEnv* env);
        virtual ~ns_global_tag_prefix() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_STATES_DIRECTIVES
