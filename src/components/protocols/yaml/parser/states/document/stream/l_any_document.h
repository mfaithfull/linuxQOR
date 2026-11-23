// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_ANY_DOCUMENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_ANY_DOCUMENT

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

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

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_ANY_DOCUMENT
