// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_VALUE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_VALUE

#include "../tokens.h"
#include "document.h"

namespace qor { namespace protocols { namespace yaml {

    //Streaming document-aware root state (grammar section 9, D6): drives one
    //l-yaml-stream over the shared YamlEnv, so comments, directives, document
    //markers, anchors/aliases/tags, plain/quoted/block scalars and flow or
    //block collections all parse through the grammar state cluster. The
    //stream ends the whole input and emits one DocumentNode per completed
    //document onto the parser's node stack; this state only adds a null
    //document node when the stream produced none. Malformed input latches a
    //parser error (D7) rather than being skipped.
    class qor_pp_module_interface(QOR_YAML) value final : public ParserState
    {
    public:
        value(Parser* parser);
        virtual ~value() noexcept;

        virtual void Prepare();
        virtual void Emit();
        virtual void Fail();

    private:
        void Run();
        void Finish();

        YamlEnv m_env;
        ref_of<ParserState>::type m_child;
        bool m_started{false};
        bool m_childPending{false};
        bool m_finished{false};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_VALUE
