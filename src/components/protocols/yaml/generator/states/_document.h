// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_document.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_DOCUMENT
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_DOCUMENT

#include <cstddef>
#include <vector>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/document.h"
#include "_value.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //document ::= [ directives ] [ "---" node ] [ "..." ]
    //
    //Writes one document: the %YAML directive when the model recorded a
    //version, the "---" start marker when the model recorded an explicit
    //start, the root through the value state, and the "..." end marker when
    //the model recorded an explicit end. The document owns the per-document
    //set of anchored nodes, so alias detection resets between documents.
    class qor_pp_module_interface(QOR_YAML) _document final : public qor::components::generator::GeneratorState
    {
    public:

        _document(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Document* document);
        virtual ~_document() noexcept;

    private:

        //One generated step: a single octet when value is null, otherwise the
        //document root routed through the value state.
        struct Step
        {
            byte ch;
            qor::protocols::model::yaml::Value* value;
        };

        std::vector<Step> m_steps;
        EmittedNodes m_emitted;
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_DOCUMENT
