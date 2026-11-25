// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/model/pair.md

#ifndef QOR_PP_H_PROTOCOLS_YAML_MODEL_PAIR
#define QOR_PP_H_PROTOCOLS_YAML_MODEL_PAIR

#include "value.h"

namespace qor { namespace protocols { namespace model { namespace yaml {

    //One mapping entry. The key and value are node references, not flattened
    //text or a by-value copy: a collection key (a sequence or mapping) is
    //retained, and an alias used as a value keeps its identity so a
    //generator can re-emit it as an alias. m_explicitKey records that the
    //entry's key was introduced by the '?' mapping-key indicator, so a
    //round-trip can restore the explicit form.
    class Pair
    {
    public:

        Pair() = default;
        virtual ~Pair() = default;

        ref_of<Value>::type m_key;
        ref_of<Value>::type m_value;
        bool m_explicitKey{false};
    };

}}}}//qor::protocols::model::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_MODEL_PAIR
