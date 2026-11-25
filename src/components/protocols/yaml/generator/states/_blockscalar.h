// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_blockscalar.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_BLOCKSCALAR
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_BLOCKSCALAR

#include <cstddef>
#include <string>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/string.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //c-l-block-scalar ::= ( '|' / '>' ) header-break content
    //
    //Reproduces a literal or folded scalar exactly (G8): the chomping
    //indicator is derived from the trailing line feeds the model stored
    //(none strip, one clip, more keep), a folded scalar turns each stored
    //line feed back into a blank line, and an explicit indentation indicator
    //is written when the content starts with a space.
    class qor_pp_module_interface(QOR_YAML) _blockscalar final : public qor::components::generator::GeneratorState
    {
    public:

        //indent is the column at which the content lines are written; it is
        //also the explicit indentation indicator when one is needed, so it
        //must be 1..9 for a top level scalar. The collection states pass the
        //indent carried down the state stack.
        _blockscalar(qor::components::generator::Generator* generator, qor::protocols::model::yaml::String* string, size_t indent = 2);
        virtual ~_blockscalar() noexcept;

    private:

        std::string m_text;
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_BLOCKSCALAR
