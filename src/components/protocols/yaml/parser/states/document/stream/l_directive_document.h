// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_DIRECTIVE_DOCUMENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_DIRECTIVE_DOCUMENT

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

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

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_DIRECTIVE_DOCUMENT
