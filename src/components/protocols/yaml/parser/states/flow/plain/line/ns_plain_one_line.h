// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN_ONE_LINE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN_ONE_LINE

#include <string>

#include "../../../../tokens.h"
#include "../../../../env.h"
#include "../../../structure/context.h"
#include "../../../base/text_accumulator_base.h"

namespace qor { namespace protocols { namespace yaml {

    //ns-plain-one-line(c) ::= ns-plain-first(c) nb-ns-plain-in-line(c)
    //Consumer: the first character then one in-line run; pops when both are
    //complete. The key contexts use this form (no continuation lines).
    class qor_pp_module_interface(QOR_YAML) ns_plain_one_line final : public ParserState, public TextAccumulatorBase
    {
    public:
        ns_plain_one_line(Parser* parser, YamlEnv* env, EContext ctx, std::string* text, bool* prevNs);
        virtual ~ns_plain_one_line() noexcept;

    private:
        void Run();
        YamlEnv* m_env;
        EContext m_ctx;
        bool* m_prevNs;
        int m_phase{0};
        ref_of<ParserState>::type m_child;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_PLAIN_LINE_NS_PLAIN_ONE_LINE
