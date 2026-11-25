// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/parser/states/flow/quoted/quoted_scalar_base.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_QUOTED_SCALAR_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_QUOTED_SCALAR_BASE

#include <string>

#include "../../../tokens.h"
#include "../../../env.h"
#include "../../structure/context.h"

namespace qor { namespace protocols { namespace yaml {

    //Folder base owning the quoted-scalar wrapper (open quote, body child,
    //close probe, attach) shared by c-single-quoted and c-double-quoted.
    class qor_pp_module_interface(QOR_YAML) QuotedScalarBase
    {
    protected:
        //quote is the open/close character; label names the production and
        //kind ("single"/"double") the quote words in the throws; style is
        //the scalar representation recorded on the finished string node.
        QuotedScalarBase(YamlEnv* env, size_t n, EContext ctx, uint32_t quote, const char* label, const char* kind, model::yaml::ScalarStyle style);
        ~QuotedScalarBase() = default;

        YamlEnv* m_env;
        size_t m_n;
        EContext m_ctx;
        std::string m_text;
        int m_phase{0};
        ref_of<ParserState>::type m_child;

        //Advance the wrapper. true = resume later (a child was pushed or
        //the view is short); false = closed and attached (caller pops).
        bool RunQuotedScalar(Parser* parser, Fastflow* wf);

    private:
        const uint32_t m_quote;
        const char* m_label;
        const char* m_kind;
        const model::yaml::ScalarStyle m_style;

        //Construct the one-line (key contexts) or multi-line body child.
        virtual void BuildBodyChild(Parser* parser) = 0;
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_QUOTED_SCALAR_BASE
