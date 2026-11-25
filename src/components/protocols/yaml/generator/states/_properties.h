// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_properties.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_PROPERTIES
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_PROPERTIES

#include <cstddef>
#include <string>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/value.h"
#include "_value.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //properties ::= [ anchor ] [ tag ] / alias
    //
    //The node-property prologue state: writes "&name" and/or the verbatim tag
    //"!<resolved-uri>" (G9) when the node carries them, and joins an anchored
    //node to the emitted set. A node already in the emitted set is an alias of
    //an earlier emission and writes "*name" instead, with no node to follow.
    //The value state pushes this before the node state and skips the node
    //state when the node turned out to be an alias.
    class qor_pp_module_interface(QOR_YAML) _properties final : public qor::components::generator::GeneratorState
    {
    public:

        _properties(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Value* value, EmittedNodes* emitted);
        virtual ~_properties() noexcept;

    private:

        std::string m_text;
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_PROPERTIES
