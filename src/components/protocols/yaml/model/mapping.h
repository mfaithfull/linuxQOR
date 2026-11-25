// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/mapping.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_MAPPING
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_MAPPING

#include <vector>
#include "container.h"
#include "pair.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    class Mapping : public Container
    {
    public:

        Mapping(){ }
        virtual ~Mapping() = default;

        virtual ValueType GetType() override
        {
            return ValueType::mapping;
        }

        //Start a new entry: the entry's pair is appended here at entry time,
        //then its key and value land through Append.
        void AddPair(const ref_of<Pair>::type& pair)
        {
            m_pairs.push_back(pair);
        }

        //The current entry (the last pair) takes the key first, then the
        //value: a child appended while the mapping is the open container
        //fills the current Pair's empty key then its value.
        virtual void Append(const ref_of<Value>::type& child) override
        {
            if(m_pairs.empty())
            {
                return;
            }
            Pair& pair = *m_pairs.back();
            if(pair.m_key.IsNull())
            {
                pair.m_key = child;
            }
            else
            {
                pair.m_value = child;
            }
        }

        std::vector<ref_of<Pair>::type> m_pairs;

        //true when written in flow form ({ ... }), false for a block
        //mapping; recorded for generator fidelity.
        bool m_flow{false};
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_MAPPING
