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

        virtual ValueType GetType() const override
        {
            return ValueType::sequence;
        }

        virtual void Append(const ref_of<Value>::type& child) override
        {
            m_values.push_back(child);
        }

        //Structural equality of two sequences: same flow flag and the same
        //children in the same order. Order-sensitive: the generator
        //preserves child order, so a reordered sequence is a real
        //difference.
        bool Equals(const Sequence& other) const
        {
            if(m_flow != other.m_flow || m_values.size() != other.m_values.size())
            {
                return false;
            }
            for(size_t index = 0; index < m_values.size(); ++index)
            {
                if(!ValuesEqual(m_values[index], other.m_values[index]))
                {
                    return false;
                }
            }
            return true;
        }

        //Virtual entry point for Value::Equals: the type check confirms the
        //concrete model before the cast.
        virtual bool Equals(const ValueModel& other) const override
        {
            return SameTypeAndStyle(other) && Equals(static_cast<const Sequence&>(other));
        }

        std::vector<ref_of<Value>::type> m_values;

        //true when written in flow form ([ ... ]), false for a block
        //sequence; recorded for generator fidelity.
        bool m_flow{false};
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_SEQUENCE
