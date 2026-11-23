// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_DOCUMENT_END
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_DOCUMENT_END

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/document_marker_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-document-end ::= "..." (not followed by a non-ws char)
    //Consumer: the three '.' at the view front with the ws/EOS lookahead;
    //latches otherwise.
    class qor_pp_module_interface(QOR_YAML) c_document_end : public ParserState, public DocumentMarkerProbeBase
    {
    public:
        c_document_end(Parser* parser, YamlEnv* env);
        virtual ~c_document_end() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_DOCUMENT_END
