// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_EXPLICIT_DOCUMENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_EXPLICIT_DOCUMENT

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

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

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_STREAM_L_EXPLICIT_DOCUMENT
