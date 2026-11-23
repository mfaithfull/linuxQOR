// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_SINGLE_QUOTED_FRAME_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_SINGLE_QUOTED_FRAME_BASE

#include "../../../../env.h"
#include "../../../base/quoted_char_run_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Single-folder base owning the single-quoted character token step; the
    //doubled quote is the only escape (SplitFlowScalarStates).
    class qor_pp_module_interface(QOR_YAML) SingleQuotedFrameBase : public QuotedCharRunBase
    {
    protected:
        explicit SingleQuotedFrameBase(std::string* text) : QuotedCharRunBase(text) {}
        ~SingleQuotedFrameBase() = default;

        //1 = the item at view offset off starts an (nb|ns)-single-char token,
        //0 = none, -1 = more data needed (peek-only, mirrors the step below).
        static int StartsSingleChar(YamlEnv& e, size_t off, bool allowWhite);

        //Consume one nb-single-char at the view front, appending its text.
        static int TrySingleChar(YamlEnv& e, std::string& out, bool allowWhite);

        int CharStep(YamlEnv& e, bool allowWhite) override { return TrySingleChar(e, *m_text, allowWhite); }
        int StartsCharAt(YamlEnv& e, size_t off, bool allowWhite) override { return StartsSingleChar(e, off, allowWhite); }
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_FLOW_QUOTED_SINGLE_SINGLE_QUOTED_FRAME_BASE
