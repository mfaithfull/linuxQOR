// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DOUBLE_ESCAPE_FRAME_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DOUBLE_ESCAPE_FRAME_BASE

#include "../../env.h"
#include "quoted_char_run_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Base for the six double-quoted escape holders owning the incremental
    //escape-decoder state (LiftSharedStateBases: flow_quoted).
    class qor_pp_module_interface(QOR_YAML) DoubleEscapeFrameBase : public QuotedCharRunBase
    {
    protected:
        explicit DoubleEscapeFrameBase(std::string* text) : QuotedCharRunBase(text) {}
        ~DoubleEscapeFrameBase() = default;

        //Consume one nb-double-char at the view front, appending the decoded text.
        int DecodeStep(YamlEnv& e, bool allowWhite);

        //Escape machine: 0 token start, 1 backslash consumed, 2 hex digits
        //pending with hexNeed/hexGot/hex carrying the incremental escape.
        int m_state{0};
        int m_hexNeed{0};
        int m_hexGot{0};
        uint32_t m_hex{0};

        //1 = the item at view offset off starts an (nb|ns)-double-char token,
        //0 = none, -1 = more data needed (peek-only, mirrors DecodeStep state 0).
        static int StartsDoubleChar(YamlEnv& e, size_t off, bool allowWhite);

        int CharStep(YamlEnv& e, bool allowWhite) override { return DecodeStep(e, allowWhite); }
        int StartsCharAt(YamlEnv& e, size_t off, bool allowWhite) override { return StartsDoubleChar(e, off, allowWhite); }
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_DOUBLE_ESCAPE_FRAME_BASE
