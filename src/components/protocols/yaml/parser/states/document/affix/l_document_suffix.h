// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_L_DOCUMENT_SUFFIX
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_L_DOCUMENT_SUFFIX

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/document_marker_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //l-document-suffix ::= c-document-end s-l-comments
    //Consumer: the '...' marker then the trailing comment/break loop.
    class qor_pp_module_interface(QOR_YAML) l_document_suffix : public ParserState, public DocumentMarkerProbeBase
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

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_L_DOCUMENT_SUFFIX
