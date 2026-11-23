// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_EXACT_SPACE_RUN_BASE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_EXACT_SPACE_RUN_BASE

#include "../../env.h"

namespace qor { namespace protocols { namespace yaml {

    //Cross-folder base owning the exact n-space consume state duplicated by
    //the indent, linebreak, and separator classes (SplitStructureStates).
    class qor_pp_module_interface(QOR_YAML) ExactSpaceRunBase
    {
    protected:
        ExactSpaceRunBase(size_t n = 0) : m_n(n) { }
        ~ExactSpaceRunBase() = default;

        //The exact space count and the committed-so-far counter shared by
        //the s-indent-style consume loops.
        size_t m_n;
        size_t m_done{0};

        //Commits exactly m_n s-space items: 0 = ring starved (more data),
        //1 = count reached; label names the production in the throws.
        int ConsumeExactSpaces(YamlEnv& e, const char* label);
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_PARSER_STATES_BASE_EXACT_SPACE_RUN_BASE
