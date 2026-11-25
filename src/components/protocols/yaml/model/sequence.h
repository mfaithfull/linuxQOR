// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/sequence.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_SEQUENCE
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_SEQUENCE

#include <vector>
#include "container.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    class Sequence : public Container
    {
    public:

        Sequence(){}
        virtual ~Sequence() = default;

        virtual ValueType GetType() override
        {
            return ValueType::sequence;
        }

        virtual void Append(const ref_of<Value>::type& child) override
        {
            m_values.push_back(child);
        }

        std::vector<ref_of<Value>::type> m_values;

        //true when written in flow form ([ ... ]), false for a block
        //sequence; recorded for generator fidelity.
        bool m_flow{false};
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_SEQUENCE
