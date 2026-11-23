// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_QUOTED_CHAR_RUN_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_QUOTED_CHAR_RUN_BASE

#include "../../env.h"
#include "char_run_probe_base.h"
#include "text_accumulator_base.h"

namespace qor { namespace protocols { namespace yaml {

    //Base owning the greedy quoted char-run driver duplicated by the double-
    //and single-quoted repetition productions (SplitFlowScalarStates).
    class qor_pp_module_interface(QOR_YAML) QuotedCharRunBase : public CharRunProbeBase, public TextAccumulatorBase
    {
    protected:
        explicit QuotedCharRunBase(std::string* text) : CharRunProbeBase(), TextAccumulatorBase(text) {}
        ~QuotedCharRunBase() = default;

        //Greedy repetition driver; 0 = run complete, -1 = more data needed.
        int QuotedRun(YamlEnv& e, bool allowWhite);

        //Consume one character token at the view front appending its text.
        virtual int CharStep(YamlEnv& e, bool allowWhite) = 0;

        //1 = a character token starts at off, 0 = none, -1 = more data needed.
        virtual int StartsCharAt(YamlEnv& e, size_t off, bool allowWhite) = 0;

        //Commits the first count view items verbatim into the text.
        void CommitInlineWhite(YamlEnv& e, size_t count);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_QUOTED_CHAR_RUN_BASE
