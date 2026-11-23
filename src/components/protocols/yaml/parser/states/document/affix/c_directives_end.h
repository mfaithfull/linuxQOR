// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_DIRECTIVES_END
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_DIRECTIVES_END

#include "../../../tokens.h"
#include "../../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //c-directives-end ::= "---" (exactly three: a fourth char is not part
    //of the marker; with the grammar's ws/b-char/EOS lookahead the marker
    //shape is strict, D7)
    //Consumer: the three '-' at the view front, their lookahead enforced;
    //latches when the front is not a directives-end marker.
    class qor_pp_module_interface(QOR_YAML) c_directives_end final : public ParserState
    {
    public:
        c_directives_end(Parser* parser, YamlEnv* env);
        virtual ~c_directives_end() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_DOCUMENT_AFFIX_C_DIRECTIVES_END
