// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_L_DOCUMENT_PREFIX
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_L_DOCUMENT_PREFIX

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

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

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_L_DOCUMENT_PREFIX
