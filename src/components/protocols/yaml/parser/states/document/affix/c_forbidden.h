// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_FORBIDDEN
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_FORBIDDEN

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../base/document_marker_probe_base.h"

namespace qor { namespace protocols { namespace yaml {

    //c-forbidden ::= <start-of-line> (c-directives-end | c-document-end)
    //   (b-char | s-white | <end-of-input>)
    //Guard: called at a content-line start inside node content; latches
    //(D7) when a complete document marker sits there - content may never
    //run across a marker line. The stream/document classes themselves
    //END at markers instead (the boundary is legal between documents).
    class qor_pp_module_interface(QOR_YAML) c_forbidden : public ParserState, public DocumentMarkerProbeBase
    {
    public:
        c_forbidden(Parser* parser, YamlEnv* env);
        virtual ~c_forbidden() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_FORBIDDEN
