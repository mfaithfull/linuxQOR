// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_mapping.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_MAPPING
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_MAPPING

#include <cstddef>
#include <vector>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/mapping.h"
#include "_value.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //c-flow-mapping ::= "{" ( ns-flow-map-entry ( "," ns-flow-map-entry )* )? "}"
    //ns-block-mapping ::= ( ns-block-map-entry )+
    //
    //Re-emits the mapping in the form the model recorded (G3): flow form
    //inline between the braces, block form one entry per line at the carried
    //indent, and the "? key" / ": value" explicit form for entries the parser
    //saw with the mapping-key indicator. Keys and values route back through
    //the value state.
    class qor_pp_module_interface(QOR_YAML) _mapping final : public qor::components::generator::GeneratorState
    {
    public:

        //indent is the column at which the block entries are written; flow
        //form ignores it except as the base for the indent passed down to
        //any child that needs it. emitted is the per-document set of
        //anchored nodes already written, threaded to the child value states.
        _mapping(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Mapping* mapping, size_t indent = 0, EmittedNodes* emitted = nullptr);
        virtual ~_mapping() noexcept;

    private:

        //One generated step: a single octet when value is null, otherwise a
        //key or value node routed through the value state.
        struct Step
        {
            byte ch;
            qor::protocols::model::yaml::Value* value;
        };

        std::vector<Step> m_steps;
        EmittedNodes* m_emitted;
        size_t m_childIndent;
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_MAPPING
