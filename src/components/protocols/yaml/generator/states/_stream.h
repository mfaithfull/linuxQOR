// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/generator/states/_stream.md

#ifndef QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_STREAM
#define QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_STREAM

#include <cstddef>
#include <vector>
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/state.h"
#include "src/components/protocols/yaml/model/stream.h"

namespace qor { namespace protocols { namespace generator { namespace yaml {

    //stream ::= ( document )*
    //
    //Writes every document of the stream in order through the document state,
    //inserting a "---" separator before a document that did not itself record
    //an explicit start marker.
    class qor_pp_module_interface(QOR_YAML) _stream final : public qor::components::generator::GeneratorState
    {
    public:

        _stream(qor::components::generator::Generator* generator, qor::protocols::model::yaml::Stream* stream);
        virtual ~_stream() noexcept;

    private:

        //One generated step: a single octet when document is null, otherwise
        //a document routed through the document state.
        struct Step
        {
            byte ch;
            qor::protocols::model::yaml::Document* document;
        };

        std::vector<Step> m_steps;
        size_t m_position;
    };

}}}}//qor::protocols::generator::yaml

#endif//QOR_PP_H_SRC_COMPONENTS_PROTOCOLS_YAML_GENERATOR_STATES_STREAM
