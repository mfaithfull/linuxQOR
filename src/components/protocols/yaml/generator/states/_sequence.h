// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_sequence.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_SEQUENCE
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_SEQUENCE

#include <cstddef>
#include <vector>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/sequence.h"
#include "_value.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //c-flow-sequence ::= "[" ( ns-flow-seq-entry ( "," ns-flow-seq-entry )* )? "]"
    //ns-block-sequence ::= ( "-" ns-seq-content )+
    //
    //Re-emits the sequence in the form the model recorded (G3): flow form
    //inline between the brackets, block form one "- " entry per line at the
    //carried indent with nested content two columns deeper. Each entry is
    //routed back through the value state.
    class qor_pp_module_interface(QOR_YAML) _sequence final : public qor::components::generator::GeneratorState
    {
    public:

        //indent is the column at which the block entries are written; flow
        //form ignores it except as the base for the indent passed down to
        //any child that needs it. emitted is the per-document set of
        //anchored nodes already written, threaded to the child value states.
        _sequence(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Sequence* sequence, size_t indent = 0, EmittedNodes* emitted = nullptr);
        virtual ~_sequence() noexcept;

    private:

        //One generated step: a single octet when value is null, otherwise a
        //child value routed through the value state.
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

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_SEQUENCE
